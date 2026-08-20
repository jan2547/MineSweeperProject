//
// Created by Pornchanok Nomrawi on 11/12/25.
//

#include "MineSweeperSolver.h"

MineSweeperSolver::MineSweeperSolver(std::vector<std::vector<Cell>> *board, int row, int col, int totalBombs,std::vector<std::pair<int, int>> originalPositions)
    : _board(board),_row(row),_col(col),_totalBombs(totalBombs),_originalBombPositions(originalPositions)
{
    std::cout << "Initializing MineSweeperSolver...\n";
    revealAllNumber();// reveal all the number
    int bombCount = 0;
    //1. scan the whole board and find the number tile
    for (int r=0; r<_row; r++)
    {
        for (int c=0; c<_col; c++)
        {
            TileType t = (*board)[r][c].type;
            //skip if empty tile or mines
            if (t==TileType::EMPTY0||t==TileType::MINE) continue;

            //convert TileType to int bomb count
            switch (t)
            {
                case TileType::ONE: bombCount =1; break;
                case TileType::TWO: bombCount =2; break;
                case TileType::THREE: bombCount=3; break;
                case TileType::FOUR: bombCount=4; break;
                case TileType::FIVE: bombCount=5; break;
                case TileType::SIX:bombCount=6; break;
                case TileType::SEVEN: bombCount=7; break;
                case TileType::EIGHT: bombCount=8; break;
                default:break;
            }
            //2. create node for each number tile
            Node node(r,c,bombCount);
            //2.1. find all covered neighbors of this node in 8 direction
            for (int dr=-1; dr<=1; dr++)
            {
                for (int dc=-1; dc<=1; dc++)
                {
                    if (dr==0 && dc==0)continue;
                    int nr=r+dr;
                    int nc=c+dc;

                    if (nr>=0 && nr<_row && nc>=0 && nc<_col)
                    {
                        if ((*board)[nr][nc].state==CellState::COVERED)
                            node.coveredNeighbors.push_back(&(*board)[nr][nc]);
                    }
                }
            }
            //2.2 generate all the combinations for this node
            std::vector<Cell*> combo;//just temp vector
            generateCombinations(node,0,node.bombCount,combo);
            std::cout << "Node at (" << r << "," << c << ") need" << bombCount
                                 << " bombs, has " << node.coveredNeighbors.size()
                                << " covered neighbors, " << node.combinations.size()
                                << " possible combinations\n";
            //Debug: print covered neighbors
            std::cout << "    Covered neighbors: ";
            for (Cell* neigh : node.coveredNeighbors)
            {
                auto [nr, nc] = findCellCoordinates(neigh);
                std::cout << "(" << nr << "," << nc << ") ";
            }
            std::cout<< "\n";

            //  Debug: print each combination
            int comboIdx = 0;
            for (auto& comb : node.combinations)
            {
                std::cout << "    Combo #" << comboIdx++ << ": ";
                for (Cell* cell : comb)
                {
                    auto [cr, cc] = findCellCoordinates(cell);
                    std::cout << "(" << cr << "," << cc << ") ";
                }
                std::cout << "\n";
            }

            //3. push back in to the list
            _nodes.push_back(node);
            _nodePositions.push_back({r, c}); //track the position
        }
    }
    std::cout << "Created " << _nodes.size() << " constraint nodes\n";
}

void MineSweeperSolver::revealAllNumber()
{
    if (_board==nullptr) return;

    for (int row=0; row<_row; row++)
    {
        for (int col=0; col<_col; col++)
        {
            TileType type = (*_board)[row][col].type;

            //skip empty and mine
            if (type==TileType::EMPTY0||type==TileType::MINE) continue;;

            (*_board)[row][col].state=CellState::REVEALED;

        }
    }
}


void MineSweeperSolver::generateCombinations(Node &node, int start, int n, std::vector<Cell *> &combination)
{
    //Base case: if the combination has the desired number of bombs
    if (combination.size()==n)
    {
        // add this combination to the list of valid combinations
        node.combinations.push_back(combination);
        return;
    }
    // recursice case:
    // loop through neighbors
    for (int i = start; i < node.coveredNeighbors.size(); i++)
    {
        Cell* cell = node.coveredNeighbors[i]; //get the pointer to the i-th covered neighbor of this node
        combination.push_back(cell); // Choose this position
        generateCombinations(node, i + 1, n, combination) ; // Recursively find the next positions
        combination.pop_back(); // Backtrack: Un-choose the position(remove the last added cell so we can trya diffent chocie)
    }
}

bool MineSweeperSolver::solve(int index)
{
    std::cout << "\n(solve) Entering index " << index
             << " / " << _nodes.size() << "\n";

    //Base case: if index==total number of nodes
    if (index ==_nodes.size())
    {
        if (isSolved())//check if all nodes have correct bomb count
        {
            std::cout << "(solve) All nodes satisfied. Solution found!\n";
            return true ;
        }
        else
            std::cout << "(solve) Reached end but some nodes are NOT satisfied.\n";
            return false;//continue searching
    }

    //Get current node
    Node& node = _nodes[index];

    std::cout << "(solve) Working on node " << index
              << " at (" << node.row << "," << node.col
              << ") - needs " << node.bombCount << " bombs, "
              << node.coveredNeighbors.size() << " covered neighbors, "
              << node.combinations.size() << " combinations\n";

    //try each combination in node.combintions
    int comboIndex = 0;
    for (std::vector<Cell *>& combination : node.combinations)
    {
        std::cout << "(solve) Trying combination #" << comboIndex++
                  << " for node " << index << "\n";

        if (isSolved())
        {
            std::cout << "(solve) Early stop: already solved.\n";
            return true;
        };

        if (canPlaceBomb(combination)) //check if bombs can be placed without breaking the board's rules
        {
            placeBomb(combination, node,index) ; //Place bombs for this combination

               if (solve(index + 1))  //Recursively solve the next node
                   return true;  //If solving the next node works, return true

            // BACKTRACK!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
            std::cout << "\n\n(solve) Backtracking on node " << index << "\n";
            undoPlacement(combination,index);
        }
        else
            std::cout<<"(solve) Skipping combination (canPlaceBomb == false)\n";
    }
    std::cout << "(solve) tried all combinations for node " << index
             << " with no solution.\n";
    return false; // No valid bomb placement was found for this node
}

bool MineSweeperSolver::isSolved()
{
    for (int i = 0; i < _nodes.size(); ++i)
    {
        const Node &node = _nodes[i];
        if (!node.isSatisfied())
        {
            std::cout << "(isSolved) Node " << i << " at ("
                      << node.row << "," << node.col << ") "
                      << "has placedBombs=" << node.placedBombs
                      << " but needs " << node.bombCount << "\n";
            return false;
        }
    }
    std::cout << "(isSolved) All nodes satisfied.\n";
    return true;
}


std::pair<int, int> MineSweeperSolver::findCellCoordinates(Cell *cell) const
{
    for (int row=0; row<_row; ++row)
    {
        for (int col=0; col<_col; ++col)
        {
            if (&(*_board)[row][col]==cell)
            {
                return {row, col};
            }
        }
    }
    return {-1, -1};
}

void MineSweeperSolver::undoPlacement(std::vector<Cell *> &combination, int nodeIndex)
{
    //update all nodes: subtract the bomb we're removing
    for (int i =0;i<_nodes.size();i++)
    {
        Node& node = _nodes[i];
        int sharedBomb=0;

        //count how many bomb from this combination touch this node
        for (Cell* cell: combination)
        {
            //skip if this cell is not flagged(already removed)
            if (cell->state != CellState::FLAGGED) continue;

            //is this cell a neighbor of this node?
            for (Cell* neigh : node.coveredNeighbors)
            {
                if (cell== neigh)
                {
                    sharedBomb++;
                    break;
                }
            }
        }
        //subtract from this node's count
        if (sharedBomb>0)
        {
            node.placedBombs -= sharedBomb;
            std::cout << "(backtrack) Updated Node " << i
            << " at (" << node.row << "," << node.col
            << ") - now has " << node.placedBombs
            << " / " << node.bombCount << "\n";
        }
    }
    //actually remove the flags from this board
    for (Cell*cell:combination)
    {
        auto[r,c]=findCellCoordinates(cell);
        {
            //record the remove step to q
            _steps.push(Step{r,c,false, nodeIndex});
            std::cout<<"Remove flag at : "<< r << "," << c << "\n";
        }
        //unflage the cell
        cell->state=CellState::COVERED;
        cell->type=TileType::EMPTY0;
    }
}

std::queue<Step>MineSweeperSolver::getSteps() const
{
    return _steps;
}



void MineSweeperSolver::placeBomb(std::vector<Cell *> &combinations, Node &node, int nodeIndex)
{
    std::vector<Cell*> actuallyPlaced;//track what we actually flag
    int newBombs = 0;
    std::cout << "(placeBomb) Node " << nodeIndex
             << " at (" << node.row << "," << node.col << ")\n";

   //1. place the bombs(skip if already flag)
    //loop throught each cell in this chosen combination
    for (Cell* cell: combinations)
    {
        //skipp if this cell already flaged
        if (cell->state==CellState::FLAGGED) continue;

        //find coord for logging
        auto[r,c] = findCellCoordinates(cell);
        //check if this bomb belong s to current node
        for (Cell* neigh : node.coveredNeighbors)
        {
            if (cell== neigh)
            {
                newBombs++;// this bomb is contribute to this node
                break;// found math, stop checking other neighbors
            }
        }

        //record step: placing a flag
        if (r!=-1 && c!=-1)
        {
            _steps.push(Step{r,c,true,nodeIndex});
            std::cout<<"placed flag at: "<<r<<","<<c<<"\n";
        }
        //actually flag the cell
        cell->state = CellState::FLAGGED;
        cell->type=TileType::FLAG;

        //remember we placed this
        actuallyPlaced.push_back(cell);
    }
    //2. update current node's counter
    node.placedBombs+=newBombs;
    std::cout << "(placeBom) Node " << nodeIndex
                  << " now has placedBombs = " << node.placedBombs
                  << " / " << node.bombCount << "\n";

    //3. update all other nodes that share these bombs
    //place bomb for all other node that shere thease cells
    for (int i=0; i<_nodes.size(); i++)
    {
        if (i==nodeIndex) continue;//skip the current node

        Node&otherNode =_nodes[i];
        int sharedBomb=0;

        //count shared bomb(only from actually placed cells)
        for (Cell* cell: actuallyPlaced)
        {
            for (Cell* neigh : otherNode.coveredNeighbors)
            {
                if (cell== neigh)
                {
                    sharedBomb++;
                    break;
                }
            }
        }
        //update the other node
        if (sharedBomb>0)
        {
            otherNode.placedBombs += sharedBomb;
            std::cout << "(placeBomb) Also updated Node " << i
            << " at (" << otherNode.row << "," << otherNode.col
            << ") - now has " << otherNode.placedBombs
            << " / " << otherNode.bombCount << "\n";
        }
    }
}

bool MineSweeperSolver::canPlaceBomb(std::vector<Cell *> &combination)
{
    std::cout << "(canPlaceBomb) Checking combination of size "
              << combination.size() << "\n";

    // 1. can not place bomb on a reavealed or already flgged cell
    for (Cell* cell: combination)
    {
        // if this cell is already revealed , it cannot be a bomb
        if (cell->state == CellState::REVEALED)
        {
            auto[r,c] = findCellCoordinates(cell);
            std::cout << "REJECT 1: cell (" << r << "," << c
                      << ") is already REVEALED\n";
            return false;
        }

    }
    //check how this combination that are neighbor of this node
    for (int i = 0; i < _nodes.size(); i++)
    {
        Node& node = _nodes[i];// current number tile
        int newBombs=0;// count bomb in this combination that are neighbors of this node

        //count how many cells in this combination touch this specific node
        for (Cell* c : combination)
        {
            // Skip if this cell is already flagged (don't count it twice)
            if (c->state == CellState::FLAGGED)
                continue;

            //check if this bomb belong to the nod's coverNeighbors
            for (Cell* neigh: node.coveredNeighbors)
            {
                if (c==neigh)
                {
                    newBombs++;// add this bomb to the node
                    break;// no need to check other neighbors
                }
            }
        }
        // total bomb for this node if we place this combination
        int totalAfterPlacement = node.placedBombs +newBombs;

        //2. cannot exceed the node's bombCount
        if (totalAfterPlacement > node.bombCount)
        {
            std::cout << "REJECT 2: Node " << i << " at ("
                      << node.row << "," << node.col << ") would have "
                      << totalAfterPlacement << " bombs but needs only "
                      << node.bombCount << "\n";
            return false;
        }
        //3. must still have enough remaining possible neighbors to reach bombCount
        // Count neighbors that will STILL BE AVAILABLE after this placement

        int coveredNotFlagged = 0;// count covered neighors that are NOT flagged
        for (Cell* neigh : node.coveredNeighbors)
        {
            // Skip if already flagged
            if (neigh->state == CellState::FLAGGED) continue;

            //skip if this neighbor is in the combination we're testing
            bool inCombination = false;
            for (Cell* c : combination)
            {
                if (c==neigh)
                {
                    inCombination = true;
                    break;
                }
            }
            //only if not in combination (still available for future placements)
            if (!inCombination)
                coveredNotFlagged++;
        }

        int remainingNeighbors = coveredNotFlagged;
        //if even using all remaining neightbods, we cannot satisfy bombCount
        if (totalAfterPlacement + remainingNeighbors<node.bombCount)
        {
            std::cout << "REJECT 3: Node " << i << " at ("
                      << node.row << "," << node.col << ") cannot reach "
                      << node.bombCount << " bombs; "
                      << "totalAfterPlacement=" << totalAfterPlacement
                      << ", remainingNeighbors=" << remainingNeighbors << "\n";
            return false;
        }
    }
    std::cout << "OK: combination is still consistent with all nodes\n";
    return true;// all check passed
}
bool MineSweeperSolver::solvePuzzle()
{
    std::cout<<"starting the solver...\n";

    bool result = solve(0);
    if (result)
    {
        std::cout<<"solved the puzzle!\n";
        for (int r=0; r<_row; r++)
        {
            for (int c=0; c<_col; c++)
            {
                if ((*_board)[r][c].state==CellState::FLAGGED)
                {
                    std::cout <<"Bomb at("<<r<<","<<c<<")\n";

                }
            }
        }
    }
    else
        std::cout<<"(solverPuzzle) No solution found!\n";
    return result;
}

bool MineSweeperSolver::verifyAgainstOriginal() const
{
    std::cout << "\nComparing with original bomb\n";

    // get all flagged positions from solution
    std::vector<std::pair<int, int>> solvedPositions;
    for (int r = 0; r < _row; r++)
    {
        for (int c = 0; c < _col; c++)
        {
            if ((*_board)[r][c].state == CellState::FLAGGED)
            {
                solvedPositions.push_back({r, c});
            }
        }
    }

    std::cout << "Original bombs: " << _originalBombPositions.size() << "\n";
    std::cout << "Solved bombs:   " << solvedPositions.size() << "\n";

    // Check if counts match
    if (_originalBombPositions.size() != solvedPositions.size())
    {
        std::cout << "FAILED: Different number of bombs!\n";
        return false;
    }

    // sort both for easy comparison
    auto original = _originalBombPositions;
    auto solved = solvedPositions;
    std::sort(original.begin(), original.end());
    std::sort(solved.begin(), solved.end());

    // Compare position by position
    bool allMatch = true;
    for (size_t i = 0; i < original.size(); i++)
    {
        std::cout << "Position " << i << ": "
                  << "Original(" << original[i].first << "," << original[i].second << ") "
                  << "vs Solved(" << solved[i].first << "," << solved[i].second << ") ";

        if (original[i] == solved[i])
        {
            std::cout << "match!\n";
        }
        else
        {
            std::cout << "not match!\n";
            allMatch = false;
        }
    }

    if (allMatch)
    {
        std::cout << "\nPERFECT! Solution matches original exactly!\n";
    }
    else
    {
        std::cout << "\nSolution does NOT match original!\n";
    }
    return allMatch;
}

std::vector<std::pair<int, int>> MineSweeperSolver::getNodePositions() const
{
    return _nodePositions;
}

