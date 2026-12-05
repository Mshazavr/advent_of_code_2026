#pragma once

#include <vector>

enum class Cell { EMPTY, TREE };

struct PuzzleInput {
    // edit here...
    std::vector<std::vector<Cell>> grid;
};

struct PuzzleOutput {
    // edit here...
    int result;
};