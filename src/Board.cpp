#include <algorithm>
#include "Board.hpp"

Board::Board() 
{
    for(auto& row : grid)
        row.fill(0);
}

int Board::getCellValue(int x, int y) const
{
    if(x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT)
        return -1;

    return grid[y][x];
}

bool Board::isValidPosition(const Tetromino& tetromino) const
{
    for(const auto& mino : tetromino.getMinos())
    {
        int x = mino.x;
        int y = mino.y;

        if(x < 0 || x >= BOARD_WIDTH || y >= BOARD_HEIGHT)
            return false;

        if (y >= 0 && grid[y][x] != 0)
            return false;
    }
    return true;
}

bool Board::isGameOver(const Tetromino& tetromino) const
{
    return !isValidPosition(tetromino);
}

void Board::lockTetromino(const Tetromino& tetromino)
{
    int color = static_cast<int>(tetromino.getType()) + 1;

    for(const auto& mino : tetromino.getMinos()) 
    {
        int x = mino.x;
        int y = mino.y;

        if (y >= 0 && y < BOARD_HEIGHT && x >= 0 && x < BOARD_WIDTH)
            grid[y][x] = color;
    }
}

std::vector<int> Board::clearCompletedLines()
{
    std::vector<int> rows;
    int dest = BOARD_HEIGHT;
    for (int y = BOARD_HEIGHT - 1; y >= 0; --y)
    {
        if (std::find(grid[y].begin(), grid[y].end(), 0) == grid[y].end())
            rows.push_back(y);
        else
            grid[--dest] = grid[y];
    }
    while (dest > 0)
        grid[--dest].fill(0);
    return rows;
}

void Board::resetBoard()
{
    for(auto& row : grid)
        row.fill(0);
}