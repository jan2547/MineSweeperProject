//
// Created by Pornchanok Nomrawi on 11/16/25.
//

#ifndef NODE_H
#define NODE_H

#include <set>
#include <vector>

#include "TileType.h"


struct Node
{
    int row, col;
    int bombCount;// the number on the tile that shown how many bomb around itself
    std::vector<Cell*> coveredNeighbors;// neighbors that are still covered around the tile
    std::vector<std::vector<Cell*>> combinations;// all possible bomb combinations for this node
    int placedBombs;// number of bomb currently place around this node
    Node(int r, int c, int count);
    void reset();//reset the node for backtracking
    bool isSatisfied() const;// check if this node satisfied: if the number of placed bombs = its bomb count
};



#endif //NODE_H
