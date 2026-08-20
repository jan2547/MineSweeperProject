//
// Created by Pornchanok Nomrawi on 10/19/25.
//

#ifndef GRIDAPP_H
#define GRIDAPP_H
#include <Malena/Application/Application.h>
#include <Malena/Graphics/Grid.h>
#include <Malena/Graphics/Sprite.h>
#include <Malena/Managers/TextureManager.h>
#include <Malena/Utilities/TextureSlicer.h>
#include<Malena/Graphics/RectangleButton.h>
#include "AppManifest.h"
#include <Malena/Manifests/Context.h>
#include<vector>
#include"MineSweeperSolver.h"
#include "TileType.h"


class GridApp :public ml::Application{
    using Textures = AppManifest::Images;// for sexier code
    using GameContext= ml::Context<AppManifest>;// for sexier code
    private:

    std::vector<ml::RectangleButton> tiles;
    ml::Grid _grid;
    ml::ImageRects rects;
    std::vector<std::vector<Cell>>* _board;
    std::vector<std::pair<int, int>> _originalBombPositions;
    int _boardSize;
    int _row;
    int _col;
    int _tileSize;
    int _totalBombs;
    std::queue<Step> _animetionSteps;
    std::vector<std::pair<int, int>> _allNodePosition;
    sf::Clock _clock;
    int _lastNodeIndex =-1;
    bool _solverRan=false;
    sf::IntRect getTileTextureRect(TileType type);

    public:

    GridApp(int row,int col, std::vector<std::vector<Cell>>* board,int totBomb,std::vector<std::pair<int, int>> originalBombPositions);
    void initialization() override;
    void registerEvents() override;
    // new method to set a tile's appearance based on TileType
    void setTile(int row, int col, TileType type);
    // method to reveal a tile (change from covered to revealed)
    void revealTile(int row, int col, TileType type);
    //simple method to manually set sprite coordinates for testing
    void setTileSprite(int row, int col, int spriteRow, int spriteCol);
    void revealNumber();
    void runSolver();
    void animetionSteps();
};



#endif //GRIDAPP_H
