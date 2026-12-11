#pragma once

#include "Board.h"
#include <random>
#include <string>
#include <vector>

namespace seabattle {

class Player {
public:
    explicit Player(std::string name);
    virtual ~Player() = default;

    const std::string& name() const noexcept;
    virtual bool isComputer() const noexcept = 0;

private:
    std::string name_;
};

class HumanPlayer final : public Player {
public:
    explicit HumanPlayer(std::string name);
    bool isComputer() const noexcept override;
};

class AIPlayer final : public Player {
public:
    explicit AIPlayer(std::string name = "Компьютер");

    bool isComputer() const noexcept override;
    Coordinate chooseShot(const Board& enemyBoard);
    void observeShot(const Coordinate& coordinate, ShotResult result);

private:
    std::mt19937 randomEngine_;
    std::vector<Coordinate> targets_;

    void addTarget(const Coordinate& coordinate, const Board& board);
};

} // namespace seabattle
