//
// Created by Pornchanok Nomrawi on 10/19/25.
//

#include "GridApp.h"

#include "MineSweeperSolver.h"


GridApp::GridApp(int row, int col, std::vector<std::vector<Cell>> *board,int totBomb,std::vector<std::pair<int, int>> originalBombPositions)
: ml::Application(sf::VideoMode({static_cast<unsigned>(row * 75),
                    static_cast<unsigned>(col * 75)}, 32),"Minesweeper"),
   tiles(row*col),
  _grid(sf::Vector2u{static_cast<unsigned>(col), static_cast<unsigned>(row)}),
  rects(12),
  _row(row),
  _col(col),
  _tileSize(75),
_board(board),
_totalBombs(totBomb),
_originalBombPositions(originalBombPositions)
{

       if (_board != nullptr)
       {
               std::cout << "(constructor)Board size: " << _board->size() << "x" << (*_board)[0].size() << "\n";
           }


}

void GridApp::initialization(){
    std::cout << "Creating " << _row << "x" << _col<<"Board";

    // get the sprite sheet
    const sf::Texture& atlas = GameContext::Assets::get(Textures::MINESWEEPER);

    // slice the PNG into pieces (11 rows, 12 columns)
    rects = ml::TextureSlicer::getImageRects(atlas, 11, 12);

    // setup grid
    _grid.setSpacing(0); //no spacing
    addComponent(_grid);// dont forget!!!!!!!!!!!

    // create all tiles and covered all of it at start
    for (auto& tile : tiles)
    {

        tile.setSize({static_cast<float>(_tileSize), static_cast<float>(_tileSize)});//take in vector
        tile.setTexture(&atlas);
        tile.setTextureRect(rects.getIntRect(0, 0)); // Covered tile is at 0,0
        tile.setFillColor(sf::Color::White);
        _grid.addComponent(tile);//
        addComponent(tile); // dont forget it ever again!!!
    }


    std::cout << "Grid now ready!\n";
    if (!_solverRan)
    {
        runSolver();
        _solverRan = true;
    }
}

void GridApp::registerEvents()
{
    onUpdate([this]()
    {
        animetionSteps();

    });


    // // it will reveal when the user click any tiles
    // for (int i = 0; i < tiles.size(); i++)
    // {
    //     tiles[i].onClick([this, i]()
    //     {
    //         // Calculate row and column from index
    //         int row = i / _col;
    //         int col = i % _col;
    //         std::cout << "Clicked tile at (" << row << ", " << col << ")\n";
    //         if (_board!=nullptr) // if we have the board, reveal the actual tile type
    //         {
    //             TileType type =(*_board)[row][col].type;
    //
    //             //update the board state
    //             tiles[i].setTextureRect(getTileTextureRect(type));
    //             (*_board)[row][col].state=CellState::REVEALED;
    //             //reveal
    //             revealTile(row, col, type);
    //         }else
    //         {
    //            //just show emtypy tile
    //             tiles[i].setTextureRect(rects.getIntRect(0, 1));
    //             // std::cout << "Clicked tile " << i << " at row " << row
    //             //           << ", col " << col << "\n";//show what tile u click, just for checking
    //             }
    //     });
    // }
    //
    // std::cout << "Events registered for " << tiles.size() << " tiles\n";
}

///to map TileType to the sprite sheet coodinate
sf::IntRect GridApp::getTileTextureRect(TileType type)
{
    switch (type)
    {
        case TileType::EMPTY0: return rects.getIntRect(0, 1);//empty
        case TileType::ONE: return rects.getIntRect(1, 0);
        case TileType::TWO: return rects.getIntRect(1, 1);
        case TileType::THREE: return rects.getIntRect(1, 2);
        case TileType::FOUR: return rects.getIntRect(1, 3);
        case TileType::FIVE: return rects.getIntRect(1, 4);
        case TileType::SIX: return rects.getIntRect(1, 5);
        case TileType::SEVEN: return rects.getIntRect(1, 6);
        case TileType::EIGHT: return rects.getIntRect(1, 7);
        case TileType::MINE: return rects.getIntRect(0, 5); //bomb
        case TileType::FLAG: return rects.getIntRect(0, 2);
        default: return rects.getIntRect(0, 0); //covered

    }
}


//set a what on a tile based on its TileType
void GridApp::setTile(int row, int col, TileType type)
{
    int index = row * _col + col;
    if (index>=0&&index<tiles.size())
    {
        tiles[index].setTextureRect(getTileTextureRect(type));
    }
}

//reveal a tile, just for checking
void GridApp::revealTile(int row, int col, TileType type)
{
    setTile(row, col, type);
    std::cout<<"reveal tile at ("<<row<< ", "<<col<<") - type: ";

    switch (type)
    {
        case TileType::EMPTY0: std::cout<<"Empty\n";break;
        case TileType::ONE: std::cout<<"1\n";break;
        case TileType::TWO: std::cout<<"2\n";break;
        case TileType::THREE: std::cout<<"3\n";break;
        case TileType::FOUR: std::cout<<"4\n";break;
        case TileType::FIVE: std::cout<<"5\n";break;
        case TileType::SIX: std::cout<<"6\n";break;
        case TileType::SEVEN: std::cout<<"7\n";break;
        case TileType::EIGHT: std::cout<<"8\n";break;
        case TileType::MINE: std::cout<<"Mine!\n";break;
    }
}

//to set tile sprite manually (for testing)
void GridApp::setTileSprite(int row, int col, int spriteRow, int spriteCol)
{
    int index = row * _col + col;
    if (index>=0&&index<tiles.size())
    {
        tiles[index].setTextureRect(rects.getIntRect(spriteRow, spriteCol));
        std::cout<<"Set tile at ("<<row<<","<<col<<") to sprite ("<<spriteRow<<", "<<spriteCol<<"\n";

    }
}

void GridApp::revealNumber()
{
    if (_board==nullptr) return;

    for (int row=0; row<_row; row++)
    {
        for (int col=0; col<_col; col++)
        {
            TileType type = (*_board)[row][col].type;

            //skip empty and mine
            if (type==TileType::EMPTY0||type==TileType::FLAG) continue;

            //reveal this tile(number tiles)
            int index =row * _col + col;
            tiles[index].setTextureRect(getTileTextureRect(type));
            // (*_board)[row][col].state=CellState::REVEALED;

        }
    }
}


void GridApp::runSolver()
{
    MineSweeperSolver solver(_board,_row,_col,_totalBombs,_originalBombPositions);
    bool solved = solver.solvePuzzle();
    if (solved)
    {
        // check with original (for console checking for now)
        solver.verifyAgainstOriginal();
    }

    _animetionSteps=solver.getSteps();// copy q to the animetionstep
    _allNodePosition = solver.getNodePositions();

    revealNumber();//show all number tile only
    _clock.restart();
    std::cout << "(runSolver)Animation starting...\n";

    //for debuging
    //:
    std::cout<<"\nrecorded backtracking steps: \n";
    std::queue<Step> debugCopy = _animetionSteps;
    int stepNum=0;
    while (!debugCopy.empty())
    {
        Step s = debugCopy.front();
        debugCopy.pop();
        std::cout << "Step " << stepNum++ << ": "
                  << (s.placing ? "PLACE" : "REMOVE")
                  << " flag at (" << s.row << "," << s.col
                  << ") for node " << s.nodeIndex << "\n";
    }
}

void GridApp::animetionSteps()
{
    //check if there are steps left to animate
    if (!_animetionSteps.empty())
    {
        //check if time has passed
        if (_clock.getElapsedTime().asMilliseconds()>=900)
        {
            //get next step from q
            Step s = _animetionSteps.front();
            _animetionSteps.pop();

            //remove highlight from old node
            if (_lastNodeIndex>=0&&_lastNodeIndex<_allNodePosition.size())
            {
                auto [r,c]=_allNodePosition[_lastNodeIndex]; // get node position (row/col
                int index = r * _col + c;//convert to index
                tiles[index].setFillColor(sf::Color::White);// change to white
            }

            //highlight current node
            if (s.nodeIndex>=0&&s.nodeIndex<_allNodePosition.size())
            {
                auto [r,c]=_allNodePosition[s.nodeIndex];
                int index = r * _col + c;
                tiles[index].setFillColor(sf::Color::Yellow);
                std::cout<<"Node index "<<s.nodeIndex<<" at:"<<r<<","<<c<<"\n";
            }

            //show action(place or remove flag)
            int flagIndex =s.row*_col + s.col;
            if (s.placing)// if placing flag
            {
                //place flag
                tiles[flagIndex].setTextureRect(getTileTextureRect(TileType::FLAG));
                tiles[flagIndex].setFillColor(sf::Color::White);
            }
            else//if remove flag
            {
                tiles[flagIndex].setTextureRect(rects.getIntRect(0,0)); //change back to cover sprite
                tiles[flagIndex].setFillColor(sf::Color::White);
            }
            _lastNodeIndex = s.nodeIndex; //remember this node
            _clock.restart();//restrat timer for next step
        }
    }
    else if (_lastNodeIndex>=0)// for removing the last highlight
    {
        if (_lastNodeIndex<_allNodePosition.size())//if last node index is valid
        {
            auto [r,c]=_allNodePosition[_lastNodeIndex];//get last position node
            int index = r * _col + c;
            tiles[index].setFillColor(sf::Color::White);
        }
        _lastNodeIndex = -1;//no node highlighted
    }
}
