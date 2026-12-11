#pragma once

#include <winsock2.h>
#include <string>

namespace seabattle {

bool sendLine(SOCKET socket, const std::string& line);
bool receiveLine(SOCKET socket, std::string& line, std::size_t maxLength = 8192);
void closeSocket(SOCKET& socket) noexcept;

} // namespace seabattle
