# 💣 Minesweeper Solver & Visualizer

A C++ application that generates Minesweeper puzzles and uses **recursive backtracking** to find valid mine placements while visualizing the solving process.

**Project Type:** Course Project

## Overview

Minesweeper is a logic puzzle where numbered cells indicate how many mines are hidden in the surrounding eight cells.

I developed this project as part of my C++ coursework to explore recursion, backtracking algorithms, constraint checking, and graphical visualization.

The application generates a board with user-defined dimensions and mine count, then uses a solver to find mine placements consistent with the numbered clues.

## Features

- Generates Minesweeper boards with customizable dimensions
- Supports a user-defined number of mines
- Randomly places mines and calculates neighboring mine counts
- Uses recursive backtracking to search for valid solutions
- Checks possible mine placements against puzzle constraints
- Records the solver's decisions
- Animates flag placement and removal
- Highlights the numbered clue being evaluated
- Displays debugging information in the terminal

## How It Works

The solver uses **recursive backtracking** to search for mine placements that satisfy the numbered clues.

1. **Generate the board:** Randomly place mines and calculate the numbers for surrounding cells.
2. **Create constraints:** Use the numbered clues to determine how many mines must be placed in neighboring cells.
3. **Generate combinations:** Explore possible mine placements for each constraint.
4. **Check validity:** Reject combinations that conflict with existing constraints.
5. **Backtrack:** Undo placements when a combination does not lead to a valid solution.
6. **Visualize:** Display the recorded placement and removal steps through the graphical interface.

This process continues until the solver finds a valid arrangement or exhausts the possibilities.

## Technologies Used

- **Language:** C++
- **Graphics:** Malena Framework / SFML
- **Build System:** CMake
- **Algorithms:** Recursion, Backtracking, Constraint Checking
- **Data Structures:** Vectors, Queues, Custom Classes

## Building and Running

This project uses the Malena Framework, which is built on SFML.

### Requirements

- macOS with a compatible C++ compiler
- CMake
- Git
- Internet connection to download dependencies

### Instructions

**1. Clone the repository**

```bash
git clone https://github.com/jan2547/MineSweeperProject.git
cd MineSweeperProject
```

**2. Configure the project**

```bash
cmake -S . -B build
```

**3. Compile**

```bash
cmake --build build
```

**4. Run the application**

```bash
./build/MineSweeperProject
```

Enter the number of rows, columns, and mines when prompted in Terminal.

CMake is configured to download the Malena Framework automatically.

**Note:** These build instructions are based on the repository's CMake configuration. A fresh build and launch have not yet been verified for this project.

## What I Learned

Through this project, I gained experience with:

- Implementing recursive backtracking algorithms
- Generating and checking possible combinations
- Managing constraints across multiple puzzle cells
- Using C++ classes and data structures to organize complex logic
- Tracking algorithm decisions for visualization
- Integrating problem-solving algorithms with a graphical interface

## Framework Credit

This project uses the [Malena Framework](https://github.com/daversmith/Malena), developed by Dave Smith, for its graphical interface and visualization.
