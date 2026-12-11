#include "BattleClient.h"
#include <cstdlib>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::string host = "127.0.0.1";
    unsigned short port = 10000;

    if (argc >= 2) host = argv[1];
    if (argc >= 3) {
        const int parsedPort = std::atoi(argv[2]);
        if (parsedPort > 0 && parsedPort <= 65535) {
            port = static_cast<unsigned short>(parsedPort);
        }
    }

    seabattle::BattleClient client(host, port);
    return client.run();
}
