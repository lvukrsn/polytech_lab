#include "Player.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <random>
#include <utility>

namespace seabattle {

Player::Player(std::string name) : name_(std::move(name)) {}
const std::string& Player::name() const noexcept { return name_; }

HumanPlayer::HumanPlayer(std::string name) : Player(std::move(name)) {}
bool HumanPlayer::isComputer() const noexcept { return false; }

AIPlayer::AIPlayer(std::string name)
    : Player(std::move(name)),
      randomEngine_(static_cast<unsigned int>(
          std::chrono::high_resolution_clock::now().time_since_epoch().count())) {}

bool AIPlayer::isComputer() const noexcept { return true; }

Coordinate AIPlayer::chooseShot(const Board& enemyBoard) {
    while (!targets_.empty()) {
        const Coordinate target = targets_.back();
        targets_.pop_back();
        if (enemyBoard.canShoot(target)) return target;
    }

    std::vector<Coordinate> available;
    available.reserve(BoardSize * BoardSize);
    for (int row = 0; row < BoardSize; ++row) {
        for (int col = 0; col < BoardSize; ++col) {
            Coordinate coordinate{row, col};
            if (enemyBoard.canShoot(coordinate)) available.push_back(coordinate);
        }
    }

    if (available.empty()) return {-1, -1};
    std::uniform_int_distribution<std::size_t> distribution(0, available.size() - 1);
    return available[distribution(randomEngine_)];
}

void AIPlayer::observeShot(const Coordinate& coordinate, ShotResult result) {
    if (result == ShotResult::Sunk || result == ShotResult::Win) {
        targets_.clear();
        return;
    }

    if (result != ShotResult::Hit) return;

    static constexpr std::array<Coordinate, 4> directions{{
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    }};

    for (const auto& direction : directions) {
        Coordinate candidate{coordinate.row + direction.row,
                             coordinate.col + direction.col};
        if (candidate.row >= 0 && candidate.row < BoardSize &&
            candidate.col >= 0 && candidate.col < BoardSize) {
            // В очередь добавляется только координата; повторная проверка
            // доступности выполняется непосредственно перед выстрелом.
            targets_.push_back(candidate);
        }
    }
}

} // namespace seabattle
