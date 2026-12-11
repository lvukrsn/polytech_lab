#include "BattleServer.h"
#include <windows.h>
#include <iostream>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    seabattle::BattleServer server(10000);
    return server.run();
}
