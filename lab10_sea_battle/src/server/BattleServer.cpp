#include "BattleServer.h"
#include "FleetIO.h"
#include <algorithm>
#include <iostream>
#include <random>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <sstream>
#include <thread>
#include <utility>

namespace seabattle {

namespace {
std::unique_ptr<Player> makeSecondPlayer(bool isComputer) {
    if (isComputer) return std::make_unique<AIPlayer>();
    return std::make_unique<HumanPlayer>("Игрок 2");
}
}

struct BattleServer::Match {
    SOCKET sockets[2]{INVALID_SOCKET, INVALID_SOCKET};
    Game game;

    Match(SOCKET firstSocket, SOCKET secondSocket,
          Board firstBoard, Board secondBoard,
          bool secondIsComputer)
        : sockets{firstSocket, secondSocket},
          game(std::move(firstBoard), std::move(secondBoard),
               std::make_unique<HumanPlayer>("Игрок 1"),
               makeSecondPlayer(secondIsComputer)) {}
};

struct BattleServer::WaitingPlayer {
    SOCKET socket = INVALID_SOCKET;
    Board board;
    bool paired = false;
    std::shared_ptr<Match> match;
    std::condition_variable condition;
};

BattleServer::BattleServer(unsigned short port) : port_(port) {}

bool BattleServer::initializeWinsock() {
    WSADATA data{};
    const int result = WSAStartup(MAKEWORD(2, 2), &data);
    if (result != 0) {
        std::cerr << "WSAStartup завершился ошибкой: " << result << '\n';
        return false;
    }
    return true;
}

int BattleServer::run() {
    if (!initializeWinsock()) return 1;

    listenSocket_ = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket_ == INVALID_SOCKET) {
        std::cerr << "socket: " << WSAGetLastError() << '\n';
        WSACleanup();
        return 1;
    }

    BOOL reuseAddress = TRUE;
    setsockopt(listenSocket_, SOL_SOCKET, SO_REUSEADDR,
               reinterpret_cast<const char*>(&reuseAddress), sizeof(reuseAddress));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port_);
    address.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(listenSocket_, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR) {
        std::cerr << "bind: " << WSAGetLastError() << '\n';
        closeSocket(listenSocket_);
        WSACleanup();
        return 1;
    }

    if (listen(listenSocket_, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "listen: " << WSAGetLastError() << '\n';
        closeSocket(listenSocket_);
        WSACleanup();
        return 1;
    }

    std::cout << "=====================================\n"
              << "       SEA BATTLE SERVER\n"
              << " Порт: " << port_ << "\n"
              << " Режимы: игрок против игрока / игрок против ИИ\n"
              << " Сервер ожидает подключения.\n"
              << "=====================================\n";

    while (true) {
        sockaddr_in clientAddress{};
        int addressLength = sizeof(clientAddress);
        SOCKET clientSocket = accept(listenSocket_,
                                     reinterpret_cast<sockaddr*>(&clientAddress),
                                     &addressLength);
        if (clientSocket == INVALID_SOCKET) {
            std::cerr << "accept: " << WSAGetLastError() << '\n';
            continue;
        }

        std::cout << "Подключение с " << inet_ntoa(clientAddress.sin_addr) << '\n';
        std::thread([this, clientSocket]() { handleClient(clientSocket); }).detach();
    }

    closeSocket(listenSocket_);
    WSACleanup();
    return 0;
}

void BattleServer::handleClient(SOCKET clientSocket) {
    if (!sendLine(clientSocket, "WELCOME SEA_BATTLE 1")) {
        closeSocket(clientSocket);
        return;
    }

    std::string command;
    if (!receiveLine(clientSocket, command)) {
        closeSocket(clientSocket);
        return;
    }

    // Формат команды: JOIN HUMAN <fleet> или JOIN AI <fleet>.
    if (command.rfind("JOIN ", 0) != 0) {
        sendLine(clientSocket, "ERROR Ожидалась команда JOIN HUMAN или JOIN AI.");
        closeSocket(clientSocket);
        return;
    }

    std::istringstream parser(command);
    std::string joinWord;
    std::string mode;
    std::string encodedFleet;
    parser >> joinWord >> mode;
    std::getline(parser >> std::ws, encodedFleet);

    if ((mode != "HUMAN" && mode != "AI") || encodedFleet.empty()) {
        sendLine(clientSocket, "ERROR Неверный формат команды JOIN.");
        closeSocket(clientSocket);
        return;
    }

    std::vector<ShipPlacement> placements;
    std::string error;
    if (!FleetIO::parseEncoded(encodedFleet, placements, error)) {
        sendLine(clientSocket, "ERROR Расстановка не прошла проверку: " + error);
        closeSocket(clientSocket);
        return;
    }

    Board playerBoard;
    if (!playerBoard.placeFleet(placements, error)) {
        sendLine(clientSocket, "ERROR Расстановка не прошла проверку: " + error);
        closeSocket(clientSocket);
        return;
    }

    if (mode == "AI") {
        std::mt19937 engine(std::random_device{}());
        std::vector<ShipPlacement> aiPlacements;
        if (!FleetIO::generateRandom(aiPlacements, engine, error)) {
            sendLine(clientSocket, "ERROR Не удалось подготовить поле компьютера.");
            closeSocket(clientSocket);
            return;
        }
        Board aiBoard;
        if (!aiBoard.placeFleet(aiPlacements, error)) {
            sendLine(clientSocket, "ERROR Внутренняя ошибка расстановки ИИ.");
            closeSocket(clientSocket);
            return;
        }

        auto match = std::make_shared<Match>(clientSocket, INVALID_SOCKET,
                                             std::move(playerBoard), std::move(aiBoard), true);
        runMatch(match);
        return;
    }

    // Подбор соперника. Первый клиент ждёт второго, второй запускает отдельную партию.
    std::shared_ptr<WaitingPlayer> waiting;
    std::shared_ptr<Match> match;
    bool startMatch = false;
    {
        std::unique_lock<std::mutex> lock(matchmakingMutex_);
        if (waitingPlayers_.empty()) {
            waiting = std::make_shared<WaitingPlayer>();
            waiting->socket = clientSocket;
            waiting->board = std::move(playerBoard);
            waitingPlayers_.push_back(waiting);
            sendLine(clientSocket, "WAITING Ожидание второго игрока. Ваша расстановка сохранена.");
            waiting->condition.wait(lock, [&waiting]() { return waiting->paired; });
            // Сокет и состояние переданы объекту Match; закрывать их здесь нельзя.
            return;
        }

        waiting = waitingPlayers_.front();
        waitingPlayers_.pop_front();
        match = std::make_shared<Match>(waiting->socket, clientSocket,
                                        waiting->board, std::move(playerBoard), false);
        waiting->match = match;
        waiting->paired = true;
        waiting->condition.notify_one();
        startMatch = true;
    }

    if (startMatch) runMatch(match);
}

void BattleServer::sendState(const std::shared_ptr<Match>& match, int playerIndex) {
    const int enemyIndex = 1 - playerIndex;
    if (match->sockets[playerIndex] == INVALID_SOCKET) return;

    const std::string state = "STATE " + match->game.board(playerIndex).ownView() +
                              " " + match->game.board(enemyIndex).opponentView();
    sendLine(match->sockets[playerIndex], state);
}

void BattleServer::runMatch(const std::shared_ptr<Match>& match) {
    std::cout << "Началась новая партия. Режим: "
              << (match->game.player(1).isComputer() ? "игрок против ИИ" : "игрок против игрока")
              << '\n';

    for (int i = 0; i < 2; ++i) {
        if (match->sockets[i] != INVALID_SOCKET) {
            sendLine(match->sockets[i], "MATCH_FOUND " + std::to_string(i + 1));
            sendLine(match->sockets[i], "INFO Координаты: A1-J10. Попадание даёт дополнительный ход.");
            sendState(match, i);
        }
    }

    bool connectionFailed = false;
    while (!match->game.isFinished()) {
        const int active = match->game.currentTurn();
        const int passive = 1 - active;
        Coordinate shot{};
        ShotResult result = ShotResult::InvalidCoordinate;

        if (match->game.player(active).isComputer()) {
            if (match->sockets[passive] != INVALID_SOCKET) {
                sendLine(match->sockets[passive], "AI_TURN Компьютер выбирает координату...");
            }

            auto* ai = dynamic_cast<AIPlayer*>(&match->game.player(active));
            if (ai == nullptr) {
                connectionFailed = true;
                break;
            }

            shot = ai->chooseShot(match->game.board(passive));
            result = match->game.fire(active, shot);
            ai->observeShot(shot, result);
        } else {
            const SOCKET activeSocket = match->sockets[active];
            if (activeSocket == INVALID_SOCKET || !sendLine(activeSocket, "YOUR_TURN")) {
                connectionFailed = true;
                break;
            }
            if (match->sockets[passive] != INVALID_SOCKET) {
                sendLine(match->sockets[passive], "WAIT_TURN Ожидание хода соперника...");
            }

            bool acceptedShot = false;
            bool resigned = false;
            while (!acceptedShot) {
                std::string request;
                if (!receiveLine(activeSocket, request)) {
                    connectionFailed = true;
                    break;
                }

                if (request == "RESIGN") {
                    match->game.resign(active);
                    resigned = true;
                    acceptedShot = true;
                    break;
                }

                if (request.rfind("SHOT ", 0) != 0) {
                    sendLine(activeSocket, "ERROR Отправьте координату в формате SHOT A5 или RESIGN.");
                    continue;
                }

                const std::string coordinateText = request.substr(5);
                if (!parseCoordinate(coordinateText, shot)) {
                    sendLine(activeSocket, "ERROR Неверная координата. Используйте A1-J10.");
                    continue;
                }

                result = match->game.fire(active, shot);
                if (result == ShotResult::AlreadyShot) {
                    sendLine(activeSocket, "ERROR В эту клетку уже стреляли. Выберите другую.");
                    continue;
                }
                if (result == ShotResult::InvalidCoordinate) {
                    sendLine(activeSocket, "ERROR Некорректный ход. Повторите ввод.");
                    continue;
                }
                acceptedShot = true;
            }
            if (connectionFailed) break;
            if (resigned) {
                for (int i = 0; i < 2; ++i) {
                    if (match->sockets[i] != INVALID_SOCKET) {
                        sendLine(match->sockets[i], i == match->game.winner()
                            ? "GAME_OVER WIN Соперник сдался. Вы победили!"
                            : "GAME_OVER LOSE Вы сдались.");
                    }
                }
                break;
            }
        }

        const std::string coordText = coordinateToString(shot);
        const std::string resultText = toString(result);

        if (!match->game.player(active).isComputer() &&
            match->sockets[active] != INVALID_SOCKET) {
            sendLine(match->sockets[active], "RESULT " + coordText + " " + resultText);
        }
        if (match->sockets[passive] != INVALID_SOCKET) {
            sendLine(match->sockets[passive], "OPPONENT_SHOT " + coordText + " " + resultText);
        }

        for (int i = 0; i < 2; ++i) sendState(match, i);

        if (match->game.isFinished()) {
            const int winner = match->game.winner();
            for (int i = 0; i < 2; ++i) {
                if (match->sockets[i] != INVALID_SOCKET) {
                    sendLine(match->sockets[i], i == winner
                        ? "GAME_OVER WIN Вы победили!"
                        : "GAME_OVER LOSE Вы проиграли.");
                }
            }
            break;
        }
    }

    if (connectionFailed) {
        for (int i = 0; i < 2; ++i) {
            if (match->sockets[i] != INVALID_SOCKET) {
                sendLine(match->sockets[i], "GAME_OVER DISCONNECT Соединение с соперником потеряно.");
            }
        }
    }

    finishMatch(match);
    std::cout << "Партия завершена.\n";
}

void BattleServer::finishMatch(const std::shared_ptr<Match>& match) noexcept {
    closeSocket(match->sockets[0]);
    closeSocket(match->sockets[1]);
}

} // namespace seabattle
