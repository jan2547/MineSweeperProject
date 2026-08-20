//
// Created by Pornchanok Nomrawi on 11/12/25.
//

#ifndef MINESWEEPERSOLVER_H
#define MINESWEEPERSOLVER_H
#include "TileType.h"
#include "Node.h"
#include<vector>
#include<iostream>
#include <utility>
#include"Step.h"


class MineSweeperSolver
{
    private:
    std::vector<std::vector<Cell>>* _board;
    std::vector<Node> _nodes;//list of all node
    int _row, _col;
    int _totalBombs;//total number of bombs to place into the board?
    std::queue<Step> _steps; //recorded backtracking steps
    std::vector<std::pair<int, int>> _originalBombPositions;
    std::vector<std::pair<int, int>> _nodePositions;

    // generate all combinations of bomb placements for ONE node
    void generateCombinations(Node& node, int start, int n, std::vector<Cell*>& combination);
    bool isSolved();  // check if all nodes satisfied
    void placeBomb(std::vector<Cell*>&combinations, Node&node, int nodeIndex) ; // record one placement step + actually place bombs for this combination
    bool canPlaceBomb(std::vector<Cell*>&combination);  // check if placing bombs is safe (no violations)
    bool solve(int index); //recursive backtracking over nodes
    std::pair<int,int> findCellCoordinates(Cell* cell)const;
    void undoPlacement(std::vector<Cell*>& combination,int nodeIndex);

    public:
    MineSweeperSolver(std::vector<std::vector<Cell>>* board, int row, int col, int totalBombs,std::vector<std::pair<int, int>> originalPositions);
    void revealAllNumber(); // reaveal all tile that have number
    bool solvePuzzle();//use to start solving
    std::queue<Step>getSteps()const;// to access recorded steps (for Malena animation later)
    bool verifyAgainstOriginal() const;// check solution with original
    std::vector<std::pair<int, int>> getNodePositions() const;

};

#endif //MINESWEEPERSOLVER_H
