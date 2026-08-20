//
// Created by Pornchanok Nomrawi on 10/26/25.
//

#include "GenerateGrid.h"

#include "SFML/Window/Sensor.hpp"

GenerateGrid::GenerateGrid(std::vector<std::vector<Cell>> &board, int row, int col, int bomb)
    :_board(board),_row(row),_col(col),_bombCount(bomb)
{}
// place ransom bomb base on user want
void GenerateGrid::placeRandomBomb()
{
    int bombPlaced =0;
    std::cout<<"placing "<<_bombCount<<" bomb randomly now...\n";
    _originalBombPositions.clear();
    while (bombPlaced<_bombCount)
    {
        int row = rand()%_row;
        int col = rand()%_col;
        // Only place if not already a bomb
        if (_board[row][col].type!=TileType::MINE)
        {
            _board[row][col].type=TileType::MINE;
            _originalBombPositions.push_back({row, col});
            bombPlaced++;// update bomb#
        }
    }
}
// calculate numbers based how may bomb around that cell
void GenerateGrid::calculateNumber()
{
    std::cout << "calculating numbers now...\n";

    for (int r = 0;r<_row;r++)
    {
        for (int c = 0;c<_col;c++)
        {
            //skip if it's bomb
            if (_board[r][c].type==TileType::MINE)continue;

            //count the bomb around the current cell
            int count = countBombAround(r,c);
            switch (count)
            {
                case 0:_board[r][c].type=TileType::EMPTY0;break;
                case 1:_board[r][c].type=TileType::ONE;break;
                case 2:_board[r][c].type=TileType::TWO;break;
                case 3:_board[r][c].type=TileType::THREE;break;
                case 4:_board[r][c].type=TileType::FOUR;break;
                case 5:_board[r][c].type=TileType::FIVE;break;
                case 6:_board[r][c].type=TileType::SIX;break;
                case 7:_board[r][c].type=TileType::SEVEN;break;
                case 8:_board[r][c].type=TileType::EIGHT;break;
            }

        }

    }

}
// count bomb around the cell
int GenerateGrid::countBombAround(int row, int col)const
{
int count = 0;
    // check all 8 directions
    for (int dr = -1; dr <= 1; dr++)
    {
        for (int dc = -1; dc <= 1; dc++)
        {
            // skip center
            if (dr == 0 && dc == 0) continue;

            int newRow = row + dr;
            int newCol = col + dc;

            // check bounds
            if (newRow >= 0 && newRow < _row && newCol >= 0 && newCol < _col)
            {

                if ( _board[newRow][newCol].type == TileType::MINE)
                {
                    count++;
                }
            }
        }
    }
    return count;
}

void GenerateGrid::deleteBomb()
{
    for (int r = 0; r < _row; r++)
    {
        for (int c = 0; c < _col; c++)
        {
            if (_board[r][c].type == TileType::MINE)
            {
                // replace mine with empty, solver will find where bombs were
                _board[r][c].type = TileType::EMPTY0;
                _board[r][c].state=CellState::COVERED;
            }
        }
    }
}
void GenerateGrid::printBoardDebug() const
{
    std::cout<<"printing board....\n";
    for (int r = 0; r < _row; r++)
    {
        for (int c = 0; c < _col; c++)
        {
                switch (_board[r][c].type)
                {
                    case TileType::EMPTY0: std::cout<<"-";break;
                    case TileType::ONE: std::cout<<"1";break;
                    case TileType::TWO: std::cout<<"2";break;
                    case TileType::THREE: std::cout<<"3";break;
                    case TileType::FOUR: std::cout<<"4";break;
                    case TileType::FIVE: std::cout<<"5";break;
                    case TileType::SIX: std::cout<<"6";break;
                    case TileType::SEVEN: std::cout<<"7";break;
                    case TileType::EIGHT: std::cout<<"8";break;
                    case TileType::MINE: std::cout<<"@";break;
                }

        }
        std::cout << "\n";
    }
    std::cout << "\n";
}
std::vector<std::pair<int, int>> GenerateGrid::getOriginalBombPosition()
{
    return _originalBombPositions;
}
