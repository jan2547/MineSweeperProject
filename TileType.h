//
// Created by Pornchanok Nomrawi on 11/12/25.
//

#ifndef TILETYPE_H
#define TILETYPE_H



enum class TileType {EMPTY0, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, MINE,FLAG
};
enum class CellState { COVERED, REVEALED, FLAGGED };

struct Cell {
    TileType type;
    CellState state;
    Cell() : type(TileType::EMPTY0), state(CellState::COVERED) {}
};



#endif //TILETYPE_H
