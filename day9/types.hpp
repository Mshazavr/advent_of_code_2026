#pragma once

#include <vector>
#include <cassert>

enum Cell {
    OBSTACLE,
    BROKEN,
    HORIZONTAL,
    VERTICAL,
    UP_RIGHT,
    UP_LEFT,
    DOWN_RIGHT,
    DOWN_LEFT
};

inline char cell_to_char(Cell cell) {
    if (cell == Cell::VERTICAL) return '|';
    if (cell == Cell::HORIZONTAL) return '-';
    if (cell == Cell::UP_LEFT) return 'J';
    if (cell == Cell::UP_RIGHT) return 'L';
    if (cell == Cell::DOWN_LEFT) return '7';
    if (cell == Cell::DOWN_RIGHT) return 'F';
    if (cell == Cell::OBSTACLE) return '#';
    if (cell == Cell::BROKEN) return '.';
    assert(false);
}

inline long long cell_cost(Cell cell) {
    if (cell == Cell::VERTICAL) return 2;
    if (cell == Cell::HORIZONTAL) return 3;
    if (cell == Cell::DOWN_RIGHT) return 5;
    if (cell == Cell::DOWN_LEFT) return 7;
    if (cell == Cell::UP_RIGHT) return 11;
    if (cell == Cell::UP_LEFT) return 13;
    
    return 0;
}

struct PuzzleInput {
    // edit here...
    int num_rows;
    int num_cols;
    std::vector<std::vector<Cell>> grid;
};

struct PuzzleOutput {
    // edit here...
    long long cost;
};