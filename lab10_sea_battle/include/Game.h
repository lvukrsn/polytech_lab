#pragma once

#include "Player.h"
#include <memory>
#include <string>

namespace seabattle {

class Game {
public:
    Game(Board firstBoard,
         Board secondBoard,
         std::unique_ptr<Player> firstPlayer,
         std::unique_ptr<Player> secondPlayer);

    int currentTurn() const noexcept;
    int winner() const noexcept;
    bool isFinished() const noexcept;

    Player& player(int index);
    const Player& player(int index) const;
    Board& board(int index);
    const Board& board(int index) const;

    ShotResult fire(int playerIndex, const Coordinate& coordinate);
    void resign(int playerIndex) noexcept;

private:
    Board boards_[2];
    std::unique_ptr<Player> players_[2];
    int currentTurn_ = 0;
    int winner_ = -1;
    bool finished_ = false;
};

} // namespace seabattle
