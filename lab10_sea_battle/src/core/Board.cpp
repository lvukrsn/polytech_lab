#include "Board.h"
#include <algorithm>
#include <functional>
#include <utility>

namespace seabattle {

bool Board::isInside(int row, int col) const noexcept {
    return row >= 0 && row < Size && col >= 0 && col < Size;
}

bool Board::isPlacementValid(const ShipPlacement& placement, std::string& error) const {
    if (placement.length < 1 || placement.length > 4) {
        error = "Длина корабля должна быть от 1 до 4 палуб.";
        return false;
    }

    for (int offset = 0; offset < placement.length; ++offset) {
        int row = placement.start.row;
        int col = placement.start.col;
        if (placement.orientation == Orientation::Horizontal) col += offset;
        else row += offset;

        if (!isInside(row, col)) {
            error = "Корабль выходит за границы поля.";
            return false;
        }

        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                const int neighbourRow = row + dr;
                const int neighbourCol = col + dc;
                if (isInside(neighbourRow, neighbourCol) &&
                    cells_[neighbourRow][neighbourCol].hasShip()) {
                    error = "Корабли не должны пересекаться или соприкасаться, даже по диагонали.";
                    return false;
                }
            }
        }
    }

    return true;
}

bool Board::tryPlaceShip(const ShipPlacement& placement, std::string& error) {
    if (!isPlacementValid(placement, error)) return false;

    const int shipIndex = static_cast<int>(ships_.size());
    ships_.emplace_back(placement);
    for (const auto& coordinate : ships_.back().coordinates()) {
        cells_[coordinate.row][coordinate.col].placeShip(shipIndex);
    }
    return true;
}

bool Board::placeFleet(const std::vector<ShipPlacement>& placements, std::string& error) {
    const std::vector<int> expected{4, 3, 3, 2, 2, 2, 1, 1, 1, 1};
    if (placements.size() != expected.size()) {
        error = "Во флоте должно быть ровно 10 кораблей.";
        return false;
    }

    std::vector<int> actual;
    actual.reserve(placements.size());
    for (const auto& placement : placements) actual.push_back(placement.length);
    std::sort(actual.begin(), actual.end(), std::greater<int>());

    if (actual != expected) {
        error = "Неверный состав флота. Нужны корабли: 1 четырехпалубный, 2 трехпалубных, 3 двухпалубных и 4 однопалубных.";
        return false;
    }

    Board candidate;
    for (const auto& placement : placements) {
        if (!candidate.tryPlaceShip(placement, error)) return false;
    }

    *this = std::move(candidate);
    return true;
}

ShotResult Board::shoot(const Coordinate& coordinate) {
    if (!isInside(coordinate.row, coordinate.col)) return ShotResult::InvalidCoordinate;

    Cell& cell = cells_[coordinate.row][coordinate.col];
    if (cell.wasShot()) return ShotResult::AlreadyShot;

    if (!cell.hasShip()) {
        cell.markMiss();
        return ShotResult::Miss;
    }

    cell.markHit();
    const int shipIndex = cell.shipIndex();
    if (shipIndex < 0 || shipIndex >= static_cast<int>(ships_.size())) {
        return ShotResult::Hit; // защитная ветка на случай поврежденного состояния
    }

    Ship& ship = ships_[static_cast<std::size_t>(shipIndex)];
    ship.registerHit();
    if (ship.isSunk()) {
        markAroundSunkShip(ship);
        return ShotResult::Sunk;
    }
    return ShotResult::Hit;
}

bool Board::canShoot(const Coordinate& coordinate) const noexcept {
    if (!isInside(coordinate.row, coordinate.col)) return false;
    return !cells_[coordinate.row][coordinate.col].wasShot();
}

bool Board::allShipsSunk() const noexcept {
    if (ships_.empty()) return false;
    return std::all_of(ships_.begin(), ships_.end(),
        [](const Ship& ship) { return ship.isSunk(); });
}

int Board::remainingShips() const noexcept {
    return static_cast<int>(std::count_if(ships_.begin(), ships_.end(),
        [](const Ship& ship) { return !ship.isSunk(); }));
}

int Board::remainingDecks() const noexcept {
    int result = 0;
    for (const auto& ship : ships_) result += ship.length() - ship.hits();
    return result;
}

const Cell& Board::cellAt(int row, int col) const {
    return cells_.at(static_cast<std::size_t>(row)).at(static_cast<std::size_t>(col));
}

std::string Board::ownView() const {
    std::string result;
    result.reserve(Size * Size);
    for (int row = 0; row < Size; ++row) {
        for (int col = 0; col < Size; ++col) {
            switch (cells_[row][col].state()) {
            case CellState::Empty: result.push_back('~'); break;
            case CellState::Ship: result.push_back('S'); break;
            case CellState::Hit: result.push_back('X'); break;
            case CellState::Miss: result.push_back('o'); break;
            }
        }
    }
    return result;
}

std::string Board::opponentView() const {
    std::string result;
    result.reserve(Size * Size);
    for (int row = 0; row < Size; ++row) {
        for (int col = 0; col < Size; ++col) {
            switch (cells_[row][col].state()) {
            case CellState::Empty:
            case CellState::Ship: result.push_back('~'); break;
            case CellState::Hit: result.push_back('X'); break;
            case CellState::Miss: result.push_back('o'); break;
            }
        }
    }
    return result;
}

void Board::markAroundSunkShip(const Ship& ship) {
    for (const auto& coordinate : ship.coordinates()) {
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                const int row = coordinate.row + dr;
                const int col = coordinate.col + dc;
                if (isInside(row, col) && cells_[row][col].state() == CellState::Empty) {
                    cells_[row][col].markMiss();
                }
            }
        }
    }
}

} // namespace seabattle
