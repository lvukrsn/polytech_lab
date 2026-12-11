#include "NetUtils.h"

namespace seabattle {

bool sendLine(SOCKET socket, const std::string& line) {
    std::string data = line;
    if (data.empty() || data.back() != '\n') data.push_back('\n');

    std::size_t totalSent = 0;
    while (totalSent < data.size()) {
        const int sent = send(socket,
                              data.data() + totalSent,
                              static_cast<int>(data.size() - totalSent),
                              0);
        if (sent == SOCKET_ERROR || sent == 0) return false;
        totalSent += static_cast<std::size_t>(sent);
    }
    return true;
}

bool receiveLine(SOCKET socket, std::string& line, std::size_t maxLength) {
    line.clear();
    char ch = '\0';
    while (line.size() < maxLength) {
        const int received = recv(socket, &ch, 1, 0);
        if (received == 0 || received == SOCKET_ERROR) return false;
        if (ch == '\n') return true;
        if (ch != '\r') line.push_back(ch);
    }
    return false;
}

void closeSocket(SOCKET& socket) noexcept {
    if (socket != INVALID_SOCKET) {
        shutdown(socket, SD_BOTH);
        closesocket(socket);
        socket = INVALID_SOCKET;
    }
}

} // namespace seabattle
