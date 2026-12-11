#pragma once

#include "Types.h"
#include <vector>

namespace seabattle {

class Ship {
public:
    explicit Ship(const ShipPlacement& placement);

    int length() const noexcept;
    int hits() const noexcept;
    bool isSunk() const noexcept;
    const std::vector<Coordinate>& coordinates() const noexcept;
    bool contains(const Coordinate& coordinate) const noexcept;
    void registerHit() noexcept;

private:
    int length_ = 0;
    int hits_ = 0;
    std::vector<Coordinate> coordinates_;
};

} // namespace seabattle
