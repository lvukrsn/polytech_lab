#include "FleetIO.h"
#include <algorithm>
#include <fstream>
#include <sstream>

namespace seabattle {

const std::vector<int>& FleetIO::standardFleet() {
    static const std::vector<int> sizes{4, 3, 3, 2, 2, 2, 1, 1, 1, 1};
    return sizes;
}

bool FleetIO::loadFromFile(const std::string& path,
                           std::vector<ShipPlacement>& placements,
                           std::string& error) {
    std::ifstream file(path);
    if (!file) {
        error = "Не удалось открыть файл расстановки: " + path;
        return false;
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) lines.push_back(line);
    return parseLines(lines, placements, error);
}

bool FleetIO::parseLines(const std::vector<std::string>& lines,
                         std::vector<ShipPlacement>& placements,
                         std::string& error) {
    std::vector<ShipPlacement> parsed;
    for (std::size_t lineNumber = 0; lineNumber < lines.size(); ++lineNumber) {
        std::string line = lines[lineNumber];
        const std::size_t comment = line.find('#');
        if (comment != std::string::npos) line.erase(comment);

        std::istringstream stream(line);
        int length = 0;
        std::string coordinateText;
        char orientationChar = '\0';
        if (!(stream >> length)) continue; // пустая строка или комментарий
        if (!(stream >> coordinateText >> orientationChar)) {
            error = "Строка " + std::to_string(lineNumber + 1) +
                    ": ожидается формат: длина координата направление (например: 3 B4 V).";
            return false;
        }

        std::string extra;
        if (stream >> extra) {
            error = "Строка " + std::to_string(lineNumber + 1) + ": лишние данные.";
            return false;
        }

        Coordinate start;
        if (!parseCoordinate(coordinateText, start)) {
            error = "Строка " + std::to_string(lineNumber + 1) +
                    ": неверная координата " + coordinateText + ".";
            return false;
        }

        ShipPlacement placement;
        placement.length = length;
        placement.start = start;
        if (orientationChar == 'H' || orientationChar == 'h') {
            placement.orientation = Orientation::Horizontal;
        } else if (orientationChar == 'V' || orientationChar == 'v') {
            placement.orientation = Orientation::Vertical;
        } else {
            error = "Строка " + std::to_string(lineNumber + 1) +
                    ": направление должно быть H (горизонтально) или V (вертикально).";
            return false;
        }
        parsed.push_back(placement);
    }

    if (!validate(parsed, error)) return false;
    placements = std::move(parsed);
    return true;
}

bool FleetIO::generateRandom(std::vector<ShipPlacement>& placements,
                             std::mt19937& randomEngine,
                             std::string& error) {
    std::vector<ShipPlacement> generated;
    Board emptyBoard;
    if (!placeRandomRecursive(standardFleet(), 0, emptyBoard, generated, randomEngine)) {
        error = "Не удалось автоматически расставить флот. Повторите попытку.";
        return false;
    }
    placements = std::move(generated);
    return true;
}

bool FleetIO::parseEncoded(const std::string& encoded,
                           std::vector<ShipPlacement>& placements,
                           std::string& error) {
    std::vector<std::string> lines;
    std::stringstream input(encoded);
    std::string item;
    while (std::getline(input, item, ';')) {
        if (item.empty()) continue;
        std::replace(item.begin(), item.end(), ',', ' ');
        lines.push_back(item);
    }
    return parseLines(lines, placements, error);
}

std::string FleetIO::encode(const std::vector<ShipPlacement>& placements) {
    std::ostringstream result;
    for (std::size_t i = 0; i < placements.size(); ++i) {
        if (i != 0) result << ';';
        const auto& placement = placements[i];
        result << placement.length << ','
               << coordinateToString(placement.start) << ','
               << (placement.orientation == Orientation::Horizontal ? 'H' : 'V');
    }
    return result.str();
}

bool FleetIO::validate(const std::vector<ShipPlacement>& placements,
                       std::string& error) {
    Board board;
    return board.placeFleet(placements, error);
}

bool FleetIO::placeRandomRecursive(const std::vector<int>& sizes,
                                   std::size_t index,
                                   const Board& current,
                                   std::vector<ShipPlacement>& result,
                                   std::mt19937& randomEngine) {
    if (index >= sizes.size()) return true;

    std::vector<ShipPlacement> candidates;
    const int length = sizes[index];
    for (int row = 0; row < BoardSize; ++row) {
        for (int col = 0; col < BoardSize; ++col) {
            candidates.push_back({length, {row, col}, Orientation::Horizontal});
            if (length > 1) {
                candidates.push_back({length, {row, col}, Orientation::Vertical});
            }
        }
    }

    std::shuffle(candidates.begin(), candidates.end(), randomEngine);
    for (const auto& candidate : candidates) {
        Board next = current;
        std::string ignored;
        if (!next.tryPlaceShip(candidate, ignored)) continue;

        result.push_back(candidate);
        if (placeRandomRecursive(sizes, index + 1, next, result, randomEngine)) {
            return true;
        }
        result.pop_back();
    }
    return false;
}

} // namespace seabattle
