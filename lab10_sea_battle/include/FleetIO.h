#pragma once

#include "Board.h"
#include <random>
#include <string>
#include <vector>

namespace seabattle {

class FleetIO {
public:
    static const std::vector<int>& standardFleet();

    static bool loadFromFile(const std::string& path,
                             std::vector<ShipPlacement>& placements,
                             std::string& error);

    static bool parseLines(const std::vector<std::string>& lines,
                           std::vector<ShipPlacement>& placements,
                           std::string& error);

    static bool generateRandom(std::vector<ShipPlacement>& placements,
                               std::mt19937& randomEngine,
                               std::string& error);

    static bool parseEncoded(const std::string& encoded,
                             std::vector<ShipPlacement>& placements,
                             std::string& error);

    static std::string encode(const std::vector<ShipPlacement>& placements);
    static bool validate(const std::vector<ShipPlacement>& placements,
                         std::string& error);

private:
    static bool placeRandomRecursive(const std::vector<int>& sizes,
                                     std::size_t index,
                                     const Board& current,
                                     std::vector<ShipPlacement>& result,
                                     std::mt19937& randomEngine);
};

} // namespace seabattle
