#include "Ship.h"

namespace seabattle {

Ship::Ship(const ShipPlacement& placement) : length_(placement.length) {
    coordinates_.reserve(static_cast<std::size_t>(placement.length));
    for (int offset = 0; offset < placement.length; ++offset) {
        Coordinate coordinate = placement.start;
        if (placement.orientation == Orientation::Horizontal) {
            coordinate.col += offset;
        } else {
            coordinate.row += offset;
        }
        coordinates_.push_back(coordinate);
    }
}

int Ship::length() const noexcept { return length_; }
int Ship::hits() const noexcept { return hits_; }
bool Ship::isSunk() const noexcept { return hits_ >= length_; }
const std::vector<Coordinate>& Ship::coordinates() const noexcept { return coordinates_; }

bool Ship::contains(const Coordinate& coordinate) const noexcept {
    for (const auto& cell : coordinates_) {
        if (cell == coordinate) return true;
    }
    return false;
}

void Ship::registerHit() noexcept {
    if (hits_ < length_) ++hits_;
}

} // namespace seabattle
