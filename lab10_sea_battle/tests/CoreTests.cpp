#include "Board.h"
#include "FleetIO.h"
#include "Game.h"
#include "Player.h"
#include <cassert>
#include <iostream>
#include <random>
#include <vector>
#include <utility>

using namespace seabattle;

static std::vector<ShipPlacement> sampleFleet() {
    std::vector<std::string> lines{
        "4 A1 H",
        "3 F1 V",
        "3 H6 H",
        "2 A4 V",
        "2 D4 V",
        "2 F8 H",
        "1 J1 H",
        "1 J4 H",
        "1 D8 H",
        "1 A9 H"
    };
    std::vector<ShipPlacement> placements;
    std::string error;
    const bool ok = FleetIO::parseLines(lines, placements, error);
    if (!ok) std::cerr << error << '\n';
    assert(ok);
    return placements;
}

int main() {
    std::string error;
    const auto fleet = sampleFleet();
    Board first;
    assert(first.placeFleet(fleet, error));
    assert(first.remainingShips() == 10);
    assert(first.remainingDecks() == 20);

    Coordinate a1{};
    assert(parseCoordinate("A1", a1));
    assert(a1.row == 0 && a1.col == 0);
    assert(coordinateToString(a1) == "A1");
    Coordinate j10{};
    assert(parseCoordinate("j10", j10));
    assert(j10.row == 9 && j10.col == 9);
    assert(!parseCoordinate("K1", j10));
    assert(!parseCoordinate("A0", j10));

    // Клетка с кораблём после выстрела становится попаданием.
    assert(first.shoot(a1) == ShotResult::Hit);
    assert(first.shoot(a1) == ShotResult::AlreadyShot);

    // Невалидная расстановка с соприкасающимися кораблями отвергается.
    std::vector<ShipPlacement> invalid = fleet;
    invalid[6] = {1, {0, 4}, Orientation::Horizontal}; // E1 рядом с первым кораблём
    Board invalidBoard;
    assert(!invalidBoard.placeFleet(invalid, error));

    // Случайная расстановка многократно генерирует допустимый флот.
    std::mt19937 engine(123456U);
    for (int i = 0; i < 25; ++i) {
        std::vector<ShipPlacement> randomFleet;
        assert(FleetIO::generateRandom(randomFleet, engine, error));
        Board randomBoard;
        assert(randomBoard.placeFleet(randomFleet, error));
    }

    // Проверяем переход хода после промаха и дополнительный ход после попадания.
    Board board0;
    Board board1;
    assert(board0.placeFleet(fleet, error));
    assert(board1.placeFleet(fleet, error));
    Game game(std::move(board0), std::move(board1),
              std::make_unique<HumanPlayer>("P1"),
              std::make_unique<HumanPlayer>("P2"));
    assert(game.currentTurn() == 0);
    assert(game.fire(0, {9, 0}) == ShotResult::Miss); // A10 - вода в sample
    assert(game.currentTurn() == 1);
    assert(game.fire(0, {0, 0}) == ShotResult::InvalidCoordinate); // сейчас ход второго
    assert(game.fire(1, {0, 0}) == ShotResult::Hit); // A1 - попадание
    assert(game.currentTurn() == 1); // попадание даёт дополнительный ход

    // Проверяем победу: игрок 1 последовательно поражает все палубы второго поля.
    Board winBoard0;
    Board winBoard1;
    assert(winBoard0.placeFleet(fleet, error));
    assert(winBoard1.placeFleet(fleet, error));
    Game winGame(std::move(winBoard0), std::move(winBoard1),
                 std::make_unique<HumanPlayer>("Winner"),
                 std::make_unique<HumanPlayer>("Loser"));
    ShotResult lastResult = ShotResult::InvalidCoordinate;
    for (const auto& placement : fleet) {
        for (int offset = 0; offset < placement.length; ++offset) {
            Coordinate coordinate = placement.start;
            if (placement.orientation == Orientation::Horizontal) coordinate.col += offset;
            else coordinate.row += offset;
            lastResult = winGame.fire(0, coordinate);
        }
    }
    assert(lastResult == ShotResult::Win);
    assert(winGame.isFinished());
    assert(winGame.winner() == 0);

    // Сдача также корректно фиксирует победителя соперника.
    Board resignBoard0;
    Board resignBoard1;
    assert(resignBoard0.placeFleet(fleet, error));
    assert(resignBoard1.placeFleet(fleet, error));
    Game resignGame(std::move(resignBoard0), std::move(resignBoard1),
                    std::make_unique<HumanPlayer>("P1"),
                    std::make_unique<HumanPlayer>("P2"));
    resignGame.resign(0);
    assert(resignGame.isFinished());
    assert(resignGame.winner() == 1);

    std::cout << "All core tests passed.\n";
    return 0;
}
