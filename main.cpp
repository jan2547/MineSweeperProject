#include <iostream>

#include "GenerateGrid.h"
#include"GridApp.h"
#include "MineSweeperSolver.h"

int main() {
    srand(time(0));


    int row,col,bomb;
    std::cout << "Enter row: ";
    std::cin >> row;
    std::cout << "Enter col: ";
    std::cin >> col;
    std::cout << "Enter # bomb: ";
    std::cin >> bomb;

    std::vector<std::vector<Cell>> board(row, std::vector<Cell>(col));
    GenerateGrid genG(board,row,col, bomb);
    std::cout << "1. empty:\n";
    genG.printBoardDebug();
    std::cout << "2. bomb placed:\n";
    genG.placeRandomBomb();
    genG.printBoardDebug();
    std::cout << "3. number filled:\n";
    genG.calculateNumber();
    genG.printBoardDebug();
    std::cout << "4. delete bomb:\n";
    genG.deleteBomb();
    genG.printBoardDebug();
    std::vector<std::pair<int, int>> originalBombs = genG.getOriginalBombPosition();
    GridApp app(row,col,&board, bomb, originalBombs);
    app.run();

    return 0;
}
