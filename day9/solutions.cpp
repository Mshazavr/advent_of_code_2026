#include <string>
#include <fstream>
#include "solutions.hpp"
#include <string>
#include <cassert>
#include <iostream>
#include <vector>
#include "types.hpp"

PuzzleInput parse_input(const std::string &path) {
    std::ifstream file(path);

    // edit here...
    int num_rows, num_cols;
    std::vector<std::vector<Cell>> grid;

    std::string line;
    while(file >> line) {
        if (grid.size() != 0) {
            assert(num_cols == line.size());
        }
        else {
            num_cols = line.size();
        }
        std::vector<Cell> row;
        row.reserve(num_cols);
        for (auto c: line) {
            if (c == '.') {
                row.push_back(Cell::BROKEN);
            }
            else if (c == '#') {
                row.push_back(Cell::OBSTACLE);
            }
            else if (c == '|') {
                row.push_back(Cell::VERTICAL);
            }
            else if (c == '-') {
                row.push_back(Cell::HORIZONTAL);
            }
            else if (c == 'L') {
                row.push_back(Cell::UP_RIGHT);
            }
            else if (c == 'J') {
                row.push_back(Cell::UP_LEFT);
            }
            else if (c == 'F') {
                row.push_back(Cell::DOWN_RIGHT);
            }
            else if (c == '7') {
                row.push_back(Cell::DOWN_LEFT);
            }
            else {
                assert(false);
            }
        }
        grid.push_back(row);
    }

    num_rows = grid.size();

    return {
        .num_rows = num_rows,
        .num_cols = num_cols,
        .grid = grid
    };
}

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input) {
    // edit here...
    std::vector<std::vector<Cell>> evolving_grid = input.grid;

    // Direction indices for the masks:
    // .0.
    // 3X1
    // .2.

    std::vector<std::vector<int>> exclusion_masks(input.num_rows, std::vector<int>(input.num_cols, 0));
    std::vector<std::vector<int>> inclusion_masks(input.num_rows, std::vector<int>(input.num_cols, 0));

    auto valid_location = [&evolving_grid](int x, int y) {
        return x >= 0 && x < evolving_grid.size() && y >= 0 && y < evolving_grid[0].size(); 
    };

    auto cell_connects_up = [](Cell cell) {
        return cell == Cell::UP_LEFT || cell == Cell::UP_RIGHT || cell == Cell::VERTICAL;
    };

    auto cell_connects_right = [](Cell cell) {
        return cell == Cell::UP_RIGHT || cell == Cell::DOWN_RIGHT || cell == Cell::HORIZONTAL;
    };

    auto cell_connects_down = [](Cell cell) {
        return cell == Cell::DOWN_LEFT || cell == Cell::DOWN_RIGHT || cell == Cell::VERTICAL;
    };

    auto cell_connects_left = [](Cell cell) {
        return cell == Cell::UP_LEFT || cell == Cell::DOWN_LEFT || cell == Cell::HORIZONTAL;
    };

    auto compute_exclusion_mask = [
        &evolving_grid, 
        &valid_location, 
        &cell_connects_up, 
        &cell_connects_right, 
        &cell_connects_down, 
        &cell_connects_left
    ](int x, int y) {
        if (!valid_location(x, y)) {
            assert(false);
        }
        
        int mask = 0;
        if (!valid_location(x-1, y) || (evolving_grid[x-1][y] != Cell::BROKEN && !cell_connects_down(evolving_grid[x-1][y]))) mask += (1 << 0);
        if (!valid_location(x, y+1) || (evolving_grid[x][y+1] != Cell::BROKEN && !cell_connects_left(evolving_grid[x][y+1]))) mask += (1 << 1);
        if (!valid_location(x+1, y) || (evolving_grid[x+1][y] != Cell::BROKEN && !cell_connects_up(evolving_grid[x+1][y]))) mask += (1 << 2);
        if (!valid_location(x, y-1) || (evolving_grid[x][y-1] != Cell::BROKEN && !cell_connects_right(evolving_grid[x][y-1]))) mask += (1 << 3);
        return mask;
    }; 


    auto compute_inclusion_mask = [
        &evolving_grid, 
        &valid_location, 
        &cell_connects_up, 
        &cell_connects_right, 
        &cell_connects_down, 
        &cell_connects_left
    ](int x, int y) {
        if (!valid_location(x, y)) {
            assert(false);
        }
        
        int mask = 0;
        if (valid_location(x-1, y) && cell_connects_down(evolving_grid[x-1][y])) mask += (1 << 0);
        if (valid_location(x, y+1) && cell_connects_left(evolving_grid[x][y+1])) mask += (1 << 1);
        if (valid_location(x+1, y) && cell_connects_up(evolving_grid[x+1][y])) mask += (1 << 2);
        if (valid_location(x, y-1) && cell_connects_right(evolving_grid[x][y-1])) mask += (1 << 3);
        return mask;
    }; 

    bool made_progress = true;
    while(made_progress) {
        made_progress = false;

        for(int x = 0; x < input.num_rows; ++x) {
            for(int y = 0; y < input.num_cols; ++y) {
                exclusion_masks[x][y] = compute_exclusion_mask(x, y);
                inclusion_masks[x][y] = compute_inclusion_mask(x, y);
            }
        }

        for(int x = 0; x < input.num_rows; ++x) {
            for(int y = 0; y < input.num_cols; ++y) {
                bool was_broken = false;
                if (evolving_grid[x][y] == Cell::BROKEN) {
                    was_broken = true;
                    // -----------------------------
                    // inclusion based tactics:
                    // -----------------------------
                    if (
                        (valid_location(x-1, y) && (inclusion_masks[x][y] >> 0) & 1) &&
                        (valid_location(x, y-1) && (inclusion_masks[x][y] >> 3) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::UP_LEFT;
                    }

                    if (
                        (valid_location(x-1, y) && (inclusion_masks[x][y] >> 0) & 1) &&
                        (valid_location(x, y+1) && (inclusion_masks[x][y] >> 1) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::UP_RIGHT;
                    }               

                    if (
                        (valid_location(x+1, y) && (inclusion_masks[x][y] >> 2) & 1) &&
                        (valid_location(x, y-1) && (inclusion_masks[x][y] >> 3) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::DOWN_LEFT;
                    }

                    if (
                        (valid_location(x+1, y) && (inclusion_masks[x][y] >> 2) & 1) &&
                        (valid_location(x, y+1) && (inclusion_masks[x][y] >> 1) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::DOWN_RIGHT;
                    }

                    if (
                        (valid_location(x-1, y) && (inclusion_masks[x][y] >> 0) & 1) &&
                        (valid_location(x+1, y) && (inclusion_masks[x][y] >> 2) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::VERTICAL;
                    }

                    if (
                        (valid_location(x, y-1) && (inclusion_masks[x][y] >> 1) & 1) &&
                        (valid_location(x, y+1) && (inclusion_masks[x][y] >> 3) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::HORIZONTAL;
                    }

                    // -----------------------------
                    // exclusion based tactics:
                    // -----------------------------
                    if (
                        (!valid_location(x+1, y) || (exclusion_masks[x][y] >> 2) & 1) &&
                        (!valid_location(x, y+1) || (exclusion_masks[x][y] >> 1) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::UP_LEFT;
                    }

                    if (
                        (!valid_location(x+1, y) || (exclusion_masks[x][y] >> 2) & 1) &&
                        (!valid_location(x, y-1) || (exclusion_masks[x][y] >> 3) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::UP_RIGHT;
                    }

                    if (
                        (!valid_location(x-1, y) || (exclusion_masks[x][y] >> 0) & 1) &&
                        (!valid_location(x, y+1) || (exclusion_masks[x][y] >> 1) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::DOWN_LEFT;
                    }

                    if (
                        (!valid_location(x-1, y) || (exclusion_masks[x][y] >> 0) & 1) &&
                        (!valid_location(x, y-1) || (exclusion_masks[x][y] >> 3) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::DOWN_RIGHT;
                    }

                    if (
                        (!valid_location(x, y-1) || (exclusion_masks[x][y] >> 3) & 1) &&
                        (!valid_location(x, y+1) || (exclusion_masks[x][y] >> 1) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::VERTICAL;
                    }

                    if (
                        (!valid_location(x-1, y) || (exclusion_masks[x][y] >> 0) & 1) &&
                        (!valid_location(x+1, y) || (exclusion_masks[x][y] >> 2) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::HORIZONTAL;
                    }
                }


                if (was_broken && evolving_grid[x][y] != Cell::BROKEN) {
                    made_progress = true;
                }
            }
        }
    }

    long long cost = 0;
    for (long long x = 0; x < input.num_rows; ++x) {
        for (long long y = 0; y < input.num_cols; ++y) {
            cost += cell_cost(evolving_grid[x][y]) * (1ll + x + y * 1000ll);
        }
    }

    return {
        .cost = cost
    };
}


struct DisjointSets {
    std::vector<int> parent_ids;
    std::vector<int> set_sizes;
};

DisjointSets create_disjoin_sets(int num_nodes) {
    std::vector<int> parent_ids(num_nodes);
    std::vector<int> set_sizes(num_nodes);
    for (int i = 0; i < parent_ids.size(); ++i) {
        parent_ids[i] = i;
        set_sizes[i] = 1;
    }
    return {
        .parent_ids = parent_ids,
        .set_sizes = set_sizes
    };
}

int get_set_representative(DisjointSets &sets, int node_id) {
    if (sets.parent_ids[node_id] == node_id) return node_id;
    return sets.parent_ids[node_id] = get_set_representative(sets, sets.parent_ids[node_id]);
}

void merge_sets(DisjointSets &sets, int node_a_id, int node_b_id) {
    node_a_id = get_set_representative(sets, node_a_id);
    node_b_id = get_set_representative(sets, node_b_id);
    if (node_a_id == node_b_id) return;

    if (sets.set_sizes[node_a_id] < sets.set_sizes[node_b_id]) {
        std::swap(node_a_id, node_b_id);
    }

    sets.parent_ids[node_b_id] = node_a_id;
    sets.set_sizes[node_a_id] += sets.set_sizes[node_b_id];
}

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input) {
    // edit here...

    std::vector<std::vector<Cell>> evolving_grid = input.grid;

    // Direction indices for the masks:
    // .0.
    // 3X1
    // .2.

    std::vector<std::vector<int>> exclusion_masks(input.num_rows, std::vector<int>(input.num_cols, 0));
    std::vector<std::vector<int>> inclusion_masks(input.num_rows, std::vector<int>(input.num_cols, 0));

    auto valid_location = [&evolving_grid](int x, int y) {
        return x >= 0 && x < evolving_grid.size() && y >= 0 && y < evolving_grid[0].size(); 
    };

    auto get_cell_id = [&input](int x, int y) {
        return x * input.num_cols + y;
    };

    auto is_trace_cell = [&evolving_grid, &valid_location](int x, int y) {
        if (!valid_location(x, y)) return false;
        return evolving_grid[x][y] != Cell::OBSTACLE;
    };

    DisjointSets node_sets = create_disjoin_sets(input.num_rows * input.num_cols);
    int num_traces = 0;
    for (int x = 0; x < input.num_rows; ++x) {
        for (int y = 0; y < input.num_cols; ++y) {
            num_traces += is_trace_cell(x, y) ? 1 : 0;
        }
    }

    auto cell_connects_up = [](Cell cell) {
        return cell == Cell::UP_LEFT || cell == Cell::UP_RIGHT || cell == Cell::VERTICAL;
    };

    auto cell_connects_right = [](Cell cell) {
        return cell == Cell::UP_RIGHT || cell == Cell::DOWN_RIGHT || cell == Cell::HORIZONTAL;
    };

    auto cell_connects_down = [](Cell cell) {
        return cell == Cell::DOWN_LEFT || cell == Cell::DOWN_RIGHT || cell == Cell::VERTICAL;
    };

    auto cell_connects_left = [](Cell cell) {
        return cell == Cell::UP_LEFT || cell == Cell::DOWN_LEFT || cell == Cell::HORIZONTAL;
    };

    auto refresh_sets_from_cell = [
        &cell_connects_up, 
        &cell_connects_down, 
        &cell_connects_left, 
        &cell_connects_right, 
        &valid_location,
        &get_cell_id,
        &node_sets, 
        &evolving_grid
    ](int x, int y) {
        if (!valid_location(x, y)) return;

        int node_a_id = get_cell_id(x, y);

        if (cell_connects_up(evolving_grid[x][y])) {
            int node_b_id = get_cell_id(x-1, y);
            merge_sets(node_sets, node_a_id, node_b_id);
        }
        if (cell_connects_down(evolving_grid[x][y])) {
            int node_b_id = get_cell_id(x+1, y);
            merge_sets(node_sets, node_a_id, node_b_id);
        }
        if (cell_connects_left(evolving_grid[x][y])) {
            int node_b_id = get_cell_id(x, y-1);
            merge_sets(node_sets, node_a_id, node_b_id);
        }
        if (cell_connects_right(evolving_grid[x][y])) {
            int node_b_id = get_cell_id(x, y+1);
            merge_sets(node_sets, node_a_id, node_b_id);
        }
    };

    auto compute_exclusion_mask = [
        &evolving_grid, 
        &valid_location, 
        &cell_connects_up, 
        &cell_connects_right, 
        &cell_connects_down, 
        &cell_connects_left,
        &get_cell_id,
        &node_sets,
        &num_traces
    ](int x, int y) {
        if (!valid_location(x, y)) {
            assert(false);
        }
        
        int mask = 0;
        if (!valid_location(x-1, y) || (evolving_grid[x-1][y] != Cell::BROKEN && !cell_connects_down(evolving_grid[x-1][y]))) mask += (1 << 0);
        if (!valid_location(x, y+1) || (evolving_grid[x][y+1] != Cell::BROKEN && !cell_connects_left(evolving_grid[x][y+1]))) mask += (1 << 1);
        if (!valid_location(x+1, y) || (evolving_grid[x+1][y] != Cell::BROKEN && !cell_connects_up(evolving_grid[x+1][y]))) mask += (1 << 2);
        if (!valid_location(x, y-1) || (evolving_grid[x][y-1] != Cell::BROKEN && !cell_connects_right(evolving_grid[x][y-1]))) mask += (1 << 3);

        // small cycle prevention exclusions
        int set_id = get_set_representative(node_sets, get_cell_id(x, y));
        int set_size = node_sets.set_sizes[set_id];
        if(set_size == num_traces) return mask;

        if (valid_location(x-1, y) && !cell_connects_down(evolving_grid[x-1][y]) && set_id == get_set_representative(node_sets, get_cell_id(x-1, y))) mask |= (1 << 0);
        if (valid_location(x, y+1) && !cell_connects_left(evolving_grid[x][y+1]) && set_id == get_set_representative(node_sets, get_cell_id(x, y+1))) mask |= (1 << 1);
        if (valid_location(x+1, y) && !cell_connects_up(evolving_grid[x+1][y]) && set_id == get_set_representative(node_sets, get_cell_id(x+1, y))) mask |= (1 << 2);
        if (valid_location(x, y-1) && !cell_connects_right(evolving_grid[x][y-1]) && set_id == get_set_representative(node_sets, get_cell_id(x, y-1))) mask |= (1 << 3);

        return mask;
    }; 


    auto compute_inclusion_mask = [
        &evolving_grid, 
        &valid_location, 
        &cell_connects_up, 
        &cell_connects_right, 
        &cell_connects_down, 
        &cell_connects_left
    ](int x, int y) {
        if (!valid_location(x, y)) {
            assert(false);
        }
        
        int mask = 0;
        if (valid_location(x-1, y) && cell_connects_down(evolving_grid[x-1][y])) mask += (1 << 0);
        if (valid_location(x, y+1) && cell_connects_left(evolving_grid[x][y+1])) mask += (1 << 1);
        if (valid_location(x+1, y) && cell_connects_up(evolving_grid[x+1][y])) mask += (1 << 2);
        if (valid_location(x, y-1) && cell_connects_right(evolving_grid[x][y-1])) mask += (1 << 3);
        return mask;
    }; 

    bool made_progress = true;
    while(made_progress) {
        made_progress = false;

        for(int x = 0; x < input.num_rows; ++x) {
            for(int y = 0; y < input.num_cols; ++y) {
                refresh_sets_from_cell(x, y);
            }
        }

        for(int x = 0; x < input.num_rows; ++x) {
            for(int y = 0; y < input.num_cols; ++y) {
                exclusion_masks[x][y] = compute_exclusion_mask(x, y);
                inclusion_masks[x][y] = compute_inclusion_mask(x, y);
            }
        }

        for(int x = 0; x < input.num_rows; ++x) {
            for(int y = 0; y < input.num_cols; ++y) {
                bool was_broken = false;
                if (evolving_grid[x][y] == Cell::BROKEN) {
                    was_broken = true;
                    // -----------------------------
                    // inclusion based tactics:
                    // -----------------------------
                    if (
                        (valid_location(x-1, y) && (inclusion_masks[x][y] >> 0) & 1) &&
                        (valid_location(x, y-1) && (inclusion_masks[x][y] >> 3) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::UP_LEFT;
                    }

                    if (
                        (valid_location(x-1, y) && (inclusion_masks[x][y] >> 0) & 1) &&
                        (valid_location(x, y+1) && (inclusion_masks[x][y] >> 1) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::UP_RIGHT;
                    }               

                    if (
                        (valid_location(x+1, y) && (inclusion_masks[x][y] >> 2) & 1) &&
                        (valid_location(x, y-1) && (inclusion_masks[x][y] >> 3) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::DOWN_LEFT;
                    }

                    if (
                        (valid_location(x+1, y) && (inclusion_masks[x][y] >> 2) & 1) &&
                        (valid_location(x, y+1) && (inclusion_masks[x][y] >> 1) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::DOWN_RIGHT;
                    }

                    if (
                        (valid_location(x-1, y) && (inclusion_masks[x][y] >> 0) & 1) &&
                        (valid_location(x+1, y) && (inclusion_masks[x][y] >> 2) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::VERTICAL;
                    }

                    if (
                        (valid_location(x, y-1) && (inclusion_masks[x][y] >> 1) & 1) &&
                        (valid_location(x, y+1) && (inclusion_masks[x][y] >> 3) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::HORIZONTAL;
                    }

                    // -----------------------------
                    // exclusion based tactics:
                    // -----------------------------
                    if (
                        (!valid_location(x+1, y) || (exclusion_masks[x][y] >> 2) & 1) &&
                        (!valid_location(x, y+1) || (exclusion_masks[x][y] >> 1) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::UP_LEFT;
                    }

                    if (
                        (!valid_location(x+1, y) || (exclusion_masks[x][y] >> 2) & 1) &&
                        (!valid_location(x, y-1) || (exclusion_masks[x][y] >> 3) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::UP_RIGHT;
                    }

                    if (
                        (!valid_location(x-1, y) || (exclusion_masks[x][y] >> 0) & 1) &&
                        (!valid_location(x, y+1) || (exclusion_masks[x][y] >> 1) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::DOWN_LEFT;
                    }

                    if (
                        (!valid_location(x-1, y) || (exclusion_masks[x][y] >> 0) & 1) &&
                        (!valid_location(x, y-1) || (exclusion_masks[x][y] >> 3) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::DOWN_RIGHT;
                    }

                    if (
                        (!valid_location(x, y-1) || (exclusion_masks[x][y] >> 3) & 1) &&
                        (!valid_location(x, y+1) || (exclusion_masks[x][y] >> 1) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::VERTICAL;
                    }

                    if (
                        (!valid_location(x-1, y) || (exclusion_masks[x][y] >> 0) & 1) &&
                        (!valid_location(x+1, y) || (exclusion_masks[x][y] >> 2) & 1)
                    ) {
                        evolving_grid[x][y] = Cell::HORIZONTAL;
                    }
                }


                if (was_broken && evolving_grid[x][y] != Cell::BROKEN) {
                    made_progress = true;
                }
            }
        }
    }

    long long cost = 0;
    for (long long x = 0; x < input.num_rows; ++x) {
        for (long long y = 0; y < input.num_cols; ++y) {
            cost += cell_cost(evolving_grid[x][y]) * (1ll + x + y * 1000ll);
        }
    }

    return {
        .cost = cost
    };
}

void save_puzzle_output(const PuzzleOutput &output, const std::string &path) {
    std::ofstream file(path);

    // edit here...
    file << "Cost: " << output.cost << std::endl;
}