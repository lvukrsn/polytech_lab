#pragma once

#include <winsock2.h>
#include <string>

namespace seabattle {

class BattleClient {
public:
    BattleClient(std::string host = "127.0.0.1", unsigned short port = 10000);
    int run();

private:
    std::string host_;
    unsigned short port_;

    bool connectToServer(SOCKET& socket);
    void printBoards(const std::string& own, const std::string& enemy) const;
};

} // namespace seabattle
