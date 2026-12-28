#include "Board.hpp"
#include "GhostTetromino.hpp"
#include "TetrominoBag.hpp"
#include "GameState.hpp"
#include <set>
#include <cstdlib>

void check(bool ok)
{
    if (!ok)
        std::abort();
}

int main()
{
    Board board;
    TetrominoBag bag;
    std::set<TetrominoType> types;
    for (int i = 0; i < 7; i++)
    {
        auto type = bag.getNextTetromino();
        types.insert(type);
        Tetromino p(type);
        p.move(0, 6);
        auto initial = p.getMinos();
        for (int r = 0; r < 4; r++)
            p.rotate(board, RotationDirection::CW);
        for (int k = 0; k < 4; k++)
        {
            check(initial[k].x == p.getMinos()[k].x);
            check(initial[k].y == p.getMinos()[k].y);
        }
        auto ghost = computeGhostPiece(board, p);
        check(board.isValidPosition(ghost));
        ghost.move(0, 1);
        check(!board.isValidPosition(ghost));
    }
    check(types.size() == 7);
    for (int x = 0; x < 5; x++)
    {
        Tetromino p(TetrominoType::O);
        p.move(2 * x - 4, BOARD_HEIGHT - 2);
        board.lockTetromino(p);
    }
    check(board.clearCompletedLines() == std::vector<int>({BOARD_HEIGHT - 1, BOARD_HEIGHT - 2}));
    check(board.getCellValue(4, BOARD_HEIGHT - 1) == 0);
    GameState game;
    game.addClearedLines(10);
    check(game.getLevel() == 2);
}
