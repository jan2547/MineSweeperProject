//
// Created by Pornchanok Nomrawi on 11/16/25.
//

#include "Node.h"

Node::Node(int r, int c, int count)
    : row(r), col(c), bombCount(count),placedBombs(0)
{}

void Node::reset()
{
    placedBombs=0;
}

bool Node::isSatisfied() const
{
    return placedBombs==bombCount;
}
