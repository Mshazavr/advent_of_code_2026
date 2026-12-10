#pragma once

#include <vector>

enum Cell {
    ROAD,
    OBSTACLE,
    ROBOT,
    SAFETY
};

typedef std::vector<std::vector<Cell>> Grid;

struct PuzzleInput {
    // edit here...
    std::vector<Grid> grids;
};

struct PuzzleOutput {
    // edit here...
    long long result;
};