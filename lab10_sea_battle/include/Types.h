#pragma once

#include <string>
#include <vector>

namespace seabattle {

constexpr int BoardSize = 10;

struct Coordinate {
    int row = -1; // 0..9, соответствуют 1..10
    int col = -1; // 0..9, соответствуют A..J

    bool operator==(const Coordinate& other) const noexcept {
        return row == other.row && col == other.col;
    }
};

enum class Orientation {
    Horizontal,
    Vertical
};

struct ShipPlacement {
    int length = 0;
    Coordinate start;
    Orientation orientation = Orientation::Horizontal;
};

enum class CellState {
    Empty,
    Ship,
    Hit,
    Miss
};

enum class ShotResult {
    InvalidCoordinate,
    AlreadyShot,
    Miss,
    Hit,
    Sunk,
    Win
};

std::string toString(ShotResult result);
bool parseCoordinate(const std::string& text, Coordinate& coordinate);
std::string coordinateToString(const Coordinate& coordinate);

} // namespace seabattle
