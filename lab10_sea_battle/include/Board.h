#pragma once

#include "Cell.h"
#include "Ship.h"
#include <array>
#include <string>
#include <vector>

namespace seabattle {

class Board {
public:
    static constexpr int Size = BoardSize;

    Board() = default;

    // Полный стандартный флот: 4; 3,3; 2,2,2; 1,1,1,1.
    bool placeFleet(const std::vector<ShipPlacement>& placements, std::string& error);
    bool tryPlaceShip(const ShipPlacement& placement, std::string& error);

    ShotResult shoot(const Coordinate& coordinate);
    bool canShoot(const Coordinate& coordinate) const noexcept;
    bool allShipsSunk() const noexcept;
    int remainingShips() const noexcept;
    int remainingDecks() const noexcept;

    const Cell& cellAt(int row, int col) const;
    std::string ownView() const;
    std::string opponentView() const;

private:
    std::array<std::array<Cell, Size>, Size> cells_{};
    std::vector<Ship> ships_;

    bool isInside(int row, int col) const noexcept;
    bool isPlacementValid(const ShipPlacement& placement, std::string& error) const;
    void markAroundSunkShip(const Ship& ship);
};

} // namespace seabattle
