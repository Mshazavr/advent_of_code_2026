#include <string>
#include <fstream>
#include "solutions.hpp"
#include "types.hpp"
#include <cstdint>
#include "logger.hpp"
#include <format>
#include <cassert>

PuzzleInput parse_input(const std::string &path) {
    std::ifstream file(path);

    // edit here...

    std::vector<std::vector<Cell>> grid;

    std::string line;
    while(file >> line) {
        std::vector<Cell> grid_line;
        grid_line.reserve(line.size());
        for(const auto c: line) {
            if (c == '.') grid_line.push_back(Cell::EMPTY);
            else if (c == '#') grid_line.push_back(Cell::TREE);
            else {
                assert(false);
            }
        }
        grid.push_back(grid_line);
    }
    return { .grid = grid };
}

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input) {
    // edit here...
    int result = 0;

    int n = input.grid.size();
    assert(n > 0);
    int m = input.grid[0].size();

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (input.grid[i][j] != Cell::TREE) continue;

            for (int k = 1; k <= std::min(i, j); ++k) {
                if (
                    input.grid[i - k][j] == Cell::TREE &&
                    input.grid[i][j - k] == Cell::TREE &&
                    input.grid[i - k][j - k] == Cell::TREE
                ) {
                    ++result;
                }
            }
        }
    }

    return { .result = result };
}

bool is_tree(const std::vector<std::vector<Cell>> &grid, int x, int y) {
    assert(grid.size() > 0);
    if (x < 0 || x >= grid.size() || y < 0 || y >= grid[0].size()) {
        return false;
    }
    return grid[x][y] == Cell::TREE;
}

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input) {
    // edit here...
    int result = 0;

    int n = input.grid.size();
    assert(n > 0);
    int m = input.grid[0].size();

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (input.grid[i][j] != Cell::TREE) continue;

            for (int k = 1; k <= std::max(n, m); ++k) {
                for (int delta = 0; delta < k; ++delta) {
                    if (
                        is_tree(input.grid, i - k + delta, j - delta) &&
                        is_tree(input.grid, i + delta, j - k + delta) &&
                        is_tree(input.grid, i - k + 2 * delta, j - k)
                    ) {
                        ++result;
                    }
                }
            }
        }
    }

    return { .result = result };
}

void save_puzzle_output(const PuzzleOutput &output, const std::string &path) {
    std::ofstream file(path);

    // edit here...
    file << output.result << std::endl;
}