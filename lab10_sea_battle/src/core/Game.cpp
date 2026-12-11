#include "Game.h"
#include <stdexcept>
#include <utility>

namespace seabattle {

Game::Game(Board firstBoard,
           Board secondBoard,
           std::unique_ptr<Player> firstPlayer,
           std::unique_ptr<Player> secondPlayer)
    : boards_{std::move(firstBoard), std::move(secondBoard)},
      players_{std::move(firstPlayer), std::move(secondPlayer)} {
    if (!players_[0] || !players_[1]) {
        throw std::invalid_argument("В игре должны быть два игрока.");
    }
}

int Game::currentTurn() const noexcept { return currentTurn_; }
int Game::winner() const noexcept { return winner_; }
bool Game::isFinished() const noexcept { return finished_; }

Player& Game::player(int index) { return *players_[index]; }
const Player& Game::player(int index) const { return *players_[index]; }
Board& Game::board(int index) { return boards_[index]; }
const Board& Game::board(int index) const { return boards_[index]; }

ShotResult Game::fire(int playerIndex, const Coordinate& coordinate) {
    if (finished_ || playerIndex != currentTurn_) return ShotResult::InvalidCoordinate;

    Board& enemyBoard = boards_[1 - playerIndex];
    const ShotResult result = enemyBoard.shoot(coordinate);

    if (result == ShotResult::InvalidCoordinate || result == ShotResult::AlreadyShot) {
        return result;
    }

    if (enemyBoard.allShipsSunk()) {
        finished_ = true;
        winner_ = playerIndex;
        return ShotResult::Win;
    }

    // В классическом варианте попадание даёт право на дополнительный ход.
    // После промаха очередь переходит другому игроку.
    if (result == ShotResult::Miss) currentTurn_ = 1 - currentTurn_;
    return result;
}

void Game::resign(int playerIndex) noexcept {
    if (!finished_ && (playerIndex == 0 || playerIndex == 1)) {
        finished_ = true;
        winner_ = 1 - playerIndex;
    }
}

} // namespace seabattle
