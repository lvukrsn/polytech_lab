#include "Cell.h"

namespace seabattle {

CellState Cell::state() const noexcept { return state_; }
int Cell::shipIndex() const noexcept { return shipIndex_; }
bool Cell::hasShip() const noexcept { return shipIndex_ >= 0; }
bool Cell::wasShot() const noexcept {
    return state_ == CellState::Hit || state_ == CellState::Miss;
}

void Cell::placeShip(int shipIndex) noexcept {
    shipIndex_ = shipIndex;
    state_ = CellState::Ship;
}

void Cell::markHit() noexcept { state_ = CellState::Hit; }
void Cell::markMiss() noexcept { state_ = CellState::Miss; }

} // namespace seabattle
