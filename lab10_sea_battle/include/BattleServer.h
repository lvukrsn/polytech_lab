#pragma once

#include "Game.h"
#include "NetUtils.h"
#include <condition_variable>
#include <deque>
#include <memory>
#include <mutex>
#include <string>

namespace seabattle {

class BattleServer {
public:
    explicit BattleServer(unsigned short port = 10000);
    int run();

private:
    struct Match;
    struct WaitingPlayer;

    unsigned short port_;
    SOCKET listenSocket_ = INVALID_SOCKET;
    std::mutex matchmakingMutex_;
    std::deque<std::shared_ptr<WaitingPlayer>> waitingPlayers_;

    bool initializeWinsock();
    void handleClient(SOCKET clientSocket);
    void runMatch(const std::shared_ptr<Match>& match);
    void sendState(const std::shared_ptr<Match>& match, int playerIndex);
    void finishMatch(const std::shared_ptr<Match>& match) noexcept;
};

} // namespace seabattle
