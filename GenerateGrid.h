//
// Created by Pornchanok Nomrawi on 10/26/25.
//

#ifndef GENERATORGRID_H
#define GENERATORGRID_H
#include <vector>
#include<iostream>
#include "TileType.h"



// this class will randomly pant the bomb in 2D vector and then we will fill in the number
//that related to the bomb that around its
class GenerateGrid {
    private:
    std::vector<std::vector<Cell>> &_board;
    int _row, _col;
    int _bombCount;
    std::vector<std::pair<int, int>> _originalBombPositions;//have bomb

    public:
    GenerateGrid(std::vector<std::vector<Cell>> &board, int row, int col, int bomb);
    void placeRandomBomb();// place random bomb base on user want
    void calculateNumber();// calculate numbers based how may bomb around that cell
    int countBombAround(int row, int col)const; // count bomb around the cell
    void deleteBomb(); //delete the bomb after we got all the number filled
    void printBoardDebug() const; // print actual values ignoring state
    std::vector<std::pair<int,int>> getOriginalBombPosition();

};



#endif //GENERATORGRID_H
