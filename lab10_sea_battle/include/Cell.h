#pragma once

#include "Types.h"

namespace seabattle {

class Cell {
public:
    CellState state() const noexcept;
    int shipIndex() const noexcept;
    bool hasShip() const noexcept;
    bool wasShot() const noexcept;

    void placeShip(int shipIndex) noexcept;
    void markHit() noexcept;
    void markMiss() noexcept;

private:
    CellState state_ = CellState::Empty;
    int shipIndex_ = -1;
};

} // namespace seabattle
