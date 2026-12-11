#include "Types.h"
#include <cctype>
#include <sstream>

namespace seabattle {

std::string toString(ShotResult result) {
    switch (result) {
    case ShotResult::InvalidCoordinate: return "INVALID";
    case ShotResult::AlreadyShot: return "ALREADY_SHOT";
    case ShotResult::Miss: return "MISS";
    case ShotResult::Hit: return "HIT";
    case ShotResult::Sunk: return "SUNK";
    case ShotResult::Win: return "WIN";
    }
    return "UNKNOWN";
}

bool parseCoordinate(const std::string& text, Coordinate& coordinate) {
    if (text.size() < 2 || text.size() > 3) {
        return false;
    }

    const unsigned char first = static_cast<unsigned char>(text[0]);
    const char letter = static_cast<char>(std::toupper(first));
    if (letter < 'A' || letter > 'J') {
        return false;
    }

    int number = 0;
    for (std::size_t i = 1; i < text.size(); ++i) {
        const unsigned char ch = static_cast<unsigned char>(text[i]);
        if (!std::isdigit(ch)) {
            return false;
        }
        number = number * 10 + (text[i] - '0');
    }

    if (number < 1 || number > BoardSize) {
        return false;
    }

    coordinate.col = letter - 'A';
    coordinate.row = number - 1;
    return true;
}

std::string coordinateToString(const Coordinate& coordinate) {
    if (coordinate.row < 0 || coordinate.row >= BoardSize ||
        coordinate.col < 0 || coordinate.col >= BoardSize) {
        return "?";
    }
    std::ostringstream stream;
    stream << static_cast<char>('A' + coordinate.col) << (coordinate.row + 1);
    return stream.str();
}

} // namespace seabattle
