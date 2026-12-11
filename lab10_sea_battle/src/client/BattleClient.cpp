#include "BattleClient.h"
#include "FleetIO.h"
#include "NetUtils.h"
#include "Types.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <utility>
#include <winsock2.h>
#include <windows.h>
#include <ws2tcpip.h>

namespace seabattle {

BattleClient::BattleClient(std::string host, unsigned short port)
    : host_(std::move(host)), port_(port) {}

bool BattleClient::connectToServer(SOCKET& socket) {
    addrinfo hints{};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    addrinfo* addresses = nullptr;
    const std::string portText = std::to_string(port_);
    const int lookup = getaddrinfo(host_.c_str(), portText.c_str(), &hints, &addresses);
    if (lookup != 0) {
        std::cerr << "Не удалось определить адрес сервера. Код: " << lookup << '\n';
        return false;
    }

    bool connected = false;
    for (addrinfo* address = addresses; address != nullptr; address = address->ai_next) {
        socket = ::socket(address->ai_family, address->ai_socktype, address->ai_protocol);
        if (socket == INVALID_SOCKET) continue;
        if (::connect(socket, address->ai_addr, static_cast<int>(address->ai_addrlen)) == 0) {
            connected = true;
            break;
        }
        closeSocket(socket);
    }
    freeaddrinfo(addresses);
    return connected;
}

int BattleClient::run() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    WSADATA data{};
    const int startup = WSAStartup(MAKEWORD(2, 2), &data);
    if (startup != 0) {
        std::cerr << "WSAStartup: " << startup << '\n';
        return 1;
    }

    SOCKET socket = INVALID_SOCKET;
    if (!connectToServer(socket)) {
        std::cerr << "Не удалось подключиться к " << host_ << ':' << port_ << '\n';
        WSACleanup();
        return 1;
    }

    std::string line;
    if (!receiveLine(socket, line)) {
        std::cerr << "Сервер не отправил приветствие.\n";
        closeSocket(socket);
        WSACleanup();
        return 1;
    }
    std::cout << "Подключено к серверу " << host_ << ':' << port_ << "\n";

    std::string mode;
    while (true) {
        std::cout << "\nВыберите режим:\n"
                  << "  1 - игра против другого человека по сети\n"
                  << "  2 - игра против компьютера\n"
                  << "Ваш выбор: ";
        std::string modeChoice;
        std::getline(std::cin, modeChoice);
        if (modeChoice == "1") { mode = "HUMAN"; break; }
        if (modeChoice == "2") { mode = "AI"; break; }
        std::cout << "Введите 1 или 2.\n";
    }

    std::vector<ShipPlacement> placements;
    std::string error;
    bool fleetReady = false;

    while (!fleetReady) {
        std::cout << "\nСпособ расстановки флота:\n"
                  << "  1 - случайная расстановка\n"
                  << "  2 - загрузить из файла\n"
                  << "  3 - ввести вручную\n"
                  << "Ваш выбор: ";
        std::string placementChoice;
        std::getline(std::cin, placementChoice);

        if (placementChoice == "1") {
            std::mt19937 engine(std::random_device{}());
            fleetReady = FleetIO::generateRandom(placements, engine, error);
        } else if (placementChoice == "2") {
            std::cout << "Путь к файлу [data/fleet.txt]: ";
            std::string path;
            std::getline(std::cin, path);
            if (path.empty()) path = "data/fleet.txt";
            fleetReady = FleetIO::loadFromFile(path, placements, error);
        } else if (placementChoice == "3") {
            std::cout << "Введите 10 строк в формате: длина координата направление\n"
                      << "Например: 3 B4 V (вертикально) или 2 G7 H (горизонтально).\n";
            std::vector<std::string> inputLines;
            inputLines.reserve(10);
            for (int i = 0; i < 10; ++i) {
                std::cout << i + 1 << "/10: ";
                std::string input;
                std::getline(std::cin, input);
                inputLines.push_back(input);
            }
            fleetReady = FleetIO::parseLines(inputLines, placements, error);
        } else {
            error = "Выберите вариант 1, 2 или 3.";
        }

        if (!fleetReady) {
            std::cout << "Ошибка расстановки: " << error << "\nПопробуйте ещё раз.\n";
        }
    }

    Board localBoard;
    if (!localBoard.placeFleet(placements, error)) {
        std::cerr << "Внутренняя ошибка проверки флота: " << error << '\n';
        closeSocket(socket);
        WSACleanup();
        return 1;
    }

    std::cout << "\nВаш флот подготовлен.\n";
    printBoards(localBoard.ownView(), std::string(BoardSize * BoardSize, '~'));

    const std::string joinCommand = "JOIN " + mode + " " + FleetIO::encode(placements);
    if (!sendLine(socket, joinCommand)) {
        std::cerr << "Не удалось отправить расстановку серверу.\n";
        closeSocket(socket);
        WSACleanup();
        return 1;
    }

    std::cout << (mode == "AI" ? "Ожидание запуска игры против компьютера...\n"
                                 : "Ожидание подключения соперника...\n");

    bool matchStarted = false;
    while (receiveLine(socket, line)) {
        if (line.rfind("WAITING", 0) == 0) {
            std::cout << "Сервер: " << line.substr(8) << '\n';
            continue;
        }
        if (line.rfind("MATCH_FOUND", 0) == 0) {
            std::cout << "Соперник найден. Игра начинается!\n";
            matchStarted = true;
            break;
        }
        if (line.rfind("ERROR", 0) == 0) {
            std::cerr << line << '\n';
            break;
        }
        std::cout << "Сервер: " << line << '\n';
    }

    if (!matchStarted) {
        closeSocket(socket);
        WSACleanup();
        return 1;
    }

    bool finished = false;
    while (!finished && receiveLine(socket, line)) {
        if (line.rfind("INFO ", 0) == 0) {
            std::cout << line.substr(5) << '\n';
        } else if (line.rfind("STATE ", 0) == 0) {
            std::istringstream parser(line);
            std::string marker, own, enemy;
            parser >> marker >> own >> enemy;
            if (own.size() == BoardSize * BoardSize && enemy.size() == BoardSize * BoardSize) {
                printBoards(own, enemy);
            }
        } else if (line == "YOUR_TURN") {
            std::string coordinateText;
            Coordinate coordinate;
            while (true) {
                std::cout << "\nВаш ход. Введите координату (A1-J10) или quit для сдачи: ";
                std::getline(std::cin, coordinateText);
                if (coordinateText == "quit" || coordinateText == "QUIT") {
                    if (!sendLine(socket, "RESIGN")) {
                        std::cerr << "Не удалось отправить команду сдачи.\n";
                        finished = true;
                    }
                    break;
                }
                if (parseCoordinate(coordinateText, coordinate)) break;
                std::cout << "Некорректная координата. Пример: B7 или J10.\n";
            }
            if (finished) break;
            if (coordinateText == "quit" || coordinateText == "QUIT") continue;
            if (!sendLine(socket, "SHOT " + coordinateToString(coordinate))) {
                std::cerr << "Соединение с сервером потеряно.\n";
                break;
            }
        } else if (line.rfind("WAIT_TURN", 0) == 0) {
            std::cout << "Ожидание хода соперника...\n";
        } else if (line.rfind("AI_TURN", 0) == 0) {
            std::cout << "Компьютер выбирает выстрел...\n";
        } else if (line.rfind("RESULT ", 0) == 0) {
            std::istringstream parser(line);
            std::string marker, coordinate, result;
            parser >> marker >> coordinate >> result;
            std::cout << "Ваш выстрел " << coordinate << ": ";
            if (result == "MISS") std::cout << "мимо.\n";
            else if (result == "HIT") std::cout << "попадание! Вы ходите ещё раз.\n";
            else if (result == "SUNK") std::cout << "корабль потоплен! Вы ходите ещё раз.\n";
            else if (result == "WIN") std::cout << "последний корабль потоплен!\n";
        } else if (line.rfind("OPPONENT_SHOT ", 0) == 0) {
            std::istringstream parser(line);
            std::string marker, coordinate, result;
            parser >> marker >> coordinate >> result;
            std::cout << "Выстрел соперника " << coordinate << ": ";
            if (result == "MISS") std::cout << "мимо.\n";
            else if (result == "HIT") std::cout << "попадание по вашему кораблю.\n";
            else if (result == "SUNK") std::cout << "ваш корабль потоплен.\n";
            else if (result == "WIN") std::cout << "все ваши корабли потоплены.\n";
        } else if (line.rfind("GAME_OVER WIN", 0) == 0) {
            std::cout << "\nПОБЕДА! " << line.substr(14) << '\n';
            finished = true;
        } else if (line.rfind("GAME_OVER LOSE", 0) == 0) {
            std::cout << "\nПОРАЖЕНИЕ. " << line.substr(15) << '\n';
            finished = true;
        } else if (line.rfind("GAME_OVER DISCONNECT", 0) == 0) {
            std::cout << "\nИгра завершена: соперник отключился.\n";
            finished = true;
        } else if (line.rfind("ERROR ", 0) == 0) {
            std::cout << "Ошибка: " << line.substr(6) << '\n';
        } else {
            std::cout << "Сервер: " << line << '\n';
        }
    }

    closeSocket(socket);
    WSACleanup();
    return 0;
}

void BattleClient::printBoards(const std::string& own, const std::string& enemy) const {
    auto draw = [](const std::string& title, const std::string& data) {
        std::cout << "\n" << title << "\n   A B C D E F G H I J\n";
        for (int row = 0; row < BoardSize; ++row) {
            std::cout.width(2);
            std::cout << row + 1 << ' ';
            for (int col = 0; col < BoardSize; ++col) {
                const char value = data[static_cast<std::size_t>(row * BoardSize + col)];
                std::cout << value << ' ';
            }
            std::cout << '\n';
        }
    };

    std::cout << "\n========== СОСТОЯНИЕ ПОЛЕЙ ==========";
    draw("ВАШЕ ПОЛЕ: S - корабль, X - попадание, o - промах", own);
    draw("ПОЛЕ СОПЕРНИКА: X - попадание, o - промах", enemy);
    std::cout << "=====================================\n";
}