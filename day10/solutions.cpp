#include <string>
#include <fstream>
#include "solutions.hpp"
#include "types.hpp"
#include <string>
#include <vector>
#include <cassert>
#include <queue>
#include <unordered_map>
#include <map>
#include <unordered_map>
#include "logger.hpp"
#include <optional>

using Location = std::tuple<int, int>;
using Combo = std::vector<Location>;
using TwoLocations = std::tuple<Location, Location>;

PuzzleInput parse_input(const std::string &path) {
    std::ifstream file(path);

    // edit here...
    
    std::vector<Grid> grids;
    Grid grid;
    std::string line;

    while(std::getline(file, line)) {
        if (line.size() == 0) {
            if (grid.size() != 0) {
                grids.push_back(grid);
            }
            grid = {};
            continue;
        }

        std::vector<Cell> grid_row;
        grid_row.reserve(line.size());
        for(auto c: line) {
            if (c == '.') grid_row.push_back(Cell::ROAD);
            if (c == '#') grid_row.push_back(Cell::OBSTACLE);
            if (c == '@') grid_row.push_back(Cell::ROBOT);
            if (c == 'S') grid_row.push_back(Cell::SAFETY);
        }
        grid.push_back(grid_row);
    }

    if (grid.size() != 0) {
        grids.push_back(grid);
    }

    return {
        .grids = grids
    };
}

int min_instructions_to_safety(const Grid &grid) {
    assert(grid.size() > 0);

    auto cell_id = [&grid](int x, int y) {
        return x * grid[0].size() + y;
    };

    std::unordered_map<int, std::vector<int>> distances; 
    std::vector<std::tuple<int, int>> robot_locations;

    for (int x = 0; x < grid.size(); ++x) {
        for (int y = 0; y < grid[x].size(); ++y) {
            if (grid[x][y] == Cell::ROBOT) {
                distances[cell_id(x, y)] = std::vector<int>(grid.size() * grid[0].size(), -1);
                robot_locations.push_back({x, y});
            }
        }
    }

    int num_instructions = 0;

    std::vector<std::tuple<int, int>> neighbour_directions = {
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1}
    };

    auto valid_cell = [&grid](int x, int y) {
        return x >= 0 && x < grid.size() && y >= 0 && y < grid[0].size();
    };

    for (auto [x, y]: robot_locations) {
        std::queue<std::tuple<int, int>> visited_cells;
        std::vector<int> &current_distances = distances[cell_id(x, y)];
        current_distances[cell_id(x, y)] = 0;
        visited_cells.push({x, y});

        while(!visited_cells.empty()) {
            auto [visited_x, visited_y] = visited_cells.front();
            visited_cells.pop();

            if (grid[visited_x][visited_y] == Cell::SAFETY) {
                num_instructions += current_distances[cell_id(visited_x, visited_y)];
            }
            
            for (auto [dx, dy]: neighbour_directions) {
                int neighbour_x = visited_x + dx;
                int neighbour_y = visited_y + dy;

                if (
                    valid_cell(neighbour_x, neighbour_y) && 
                    grid[neighbour_x][neighbour_y] != Cell::OBSTACLE && 
                    current_distances[cell_id(neighbour_x, neighbour_y)] == -1
                ) {
                    current_distances[cell_id(neighbour_x, neighbour_y)] = (
                        current_distances[cell_id(visited_x, visited_y)] + 1
                    );
                    visited_cells.push({neighbour_x, neighbour_y});
                }
            }
        }
    }

    return num_instructions;
}

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input) {
    // edit here...

    long long result = 1;
    for (const auto &grid: input.grids) {
        result *= min_instructions_to_safety(grid);
    }

    return {
        .result = result
    };
}


int min_instructions_to_safety_2(const Grid &grid) {
    assert(grid.size() > 0);

    auto cell_id = [&grid](int x, int y) {
        return (int)(x * grid[0].size() + y);
    };

    auto cell_id_to_cell = [&grid](int id) {
        int y = id % grid[0].size();
        int x = id / grid[0].size();
        return std::tuple<int,int>(x, y);
    };

    std::unordered_map<int, std::vector<bool>> reachable_from; 
    Combo robot_locations;
    Combo corresponding_safety_locations;

    std::vector<int> cell_isolated_index(cell_id(grid.size(), grid[0].size()), 0);
    std::vector<std::vector<int>> isolated_index_to_cell_id;
    std::vector<int> combo_component_sizes;
    long long max_component_size = 0;

    auto get_combo_id = [&max_component_size, &cell_isolated_index, &cell_id](Combo combo) {
        long long result = 0;
        long long base = 1;
        for (auto [x, y]: combo) {
            result += cell_isolated_index[cell_id(x, y)] * base;
            base *= max_component_size;
        }
        return result;
    };

    auto get_combo_from_id = [&max_component_size, &isolated_index_to_cell_id, &cell_id_to_cell](long long combo_id) {
        Combo combo(isolated_index_to_cell_id.size());
        for(int combo_component_idx = 0; combo_component_idx < isolated_index_to_cell_id.size(); ++combo_component_idx) {
            int isolated_idx = combo_id % max_component_size;
            combo[combo_component_idx] = cell_id_to_cell(isolated_index_to_cell_id[combo_component_idx][isolated_idx]);
            combo_id /= max_component_size;
        }
        return combo;
    };

    for (int x = 0; x < grid.size(); ++x) {
        for (int y = 0; y < grid[x].size(); ++y) {
            if (grid[x][y] == Cell::ROBOT) {
                reachable_from[cell_id(x, y)] = std::vector<bool>(grid.size() * grid[0].size(), false);
                robot_locations.push_back({x, y});
                combo_component_sizes.push_back(1);
                isolated_index_to_cell_id.push_back({cell_id(x, y)});
            }
        }
    }
    corresponding_safety_locations.reserve(robot_locations.size());

    std::vector<std::tuple<int, int>> neighbour_directions = {
        {-1, 0},
        {1, 0},
        {0, -1},
        {0, 1}
    };

    auto valid_cell = [&grid](int x, int y) {
        return x >= 0 && x < grid.size() && y >= 0 && y < grid[0].size();
    };

    auto blocked_or_invalid = [&grid, &valid_cell](int x, int y) {
        return !valid_cell(x, y) || grid[x][y] == Cell::OBSTACLE;
    };

    for (int combo_component_idx = 0; combo_component_idx < robot_locations.size(); ++combo_component_idx) {
        auto [x, y] = robot_locations[combo_component_idx];
        std::queue<Location> visited_cells;
        std::vector<bool> &current_reachable_from = reachable_from[cell_id(x, y)];
        current_reachable_from[cell_id(x, y)] = 0;
        visited_cells.push({x, y});

        while(!visited_cells.empty()) {
            auto [visited_x, visited_y] = visited_cells.front();
            visited_cells.pop();

            if (grid[visited_x][visited_y] == Cell::SAFETY) {
                corresponding_safety_locations.push_back({visited_x, visited_y});
            }
            
            for (auto [dx, dy]: neighbour_directions) {
                int neighbour_x = visited_x + dx;
                int neighbour_y = visited_y + dy;

                if (
                    valid_cell(neighbour_x, neighbour_y) && 
                    grid[neighbour_x][neighbour_y] != Cell::OBSTACLE && 
                    !current_reachable_from[cell_id(neighbour_x, neighbour_y)]
                ) {
                    current_reachable_from[cell_id(neighbour_x, neighbour_y)] = true;
                    visited_cells.push({neighbour_x, neighbour_y});
                    cell_isolated_index[cell_id(neighbour_x, neighbour_y)] = combo_component_sizes[combo_component_idx]++;
                    isolated_index_to_cell_id[combo_component_idx].push_back(cell_id(neighbour_x, neighbour_y)); 
                }
            }
        }
    }

    for (auto sz: combo_component_sizes) {
        if (sz > max_component_size) max_component_size = sz;
    }

    // This solution is only valid if robot to safety reachability is 1-1
    // This condition is not specified in the problem, but is true in all the test cases
    assert(robot_locations.size() == corresponding_safety_locations.size());

    using ComboHandle = long long;
    std::unordered_map<ComboHandle, int> combo_distances;
    std::queue<ComboHandle> combo_queue;
    combo_distances[get_combo_id(robot_locations)] = 0;
    combo_queue.push(get_combo_id(robot_locations));

    Combo new_combo_buffer(robot_locations.size());
    auto advance_queue = [
        &grid,
        &neighbour_directions, 
        &valid_cell, 
        &new_combo_buffer,
        &get_combo_id,
        &get_combo_from_id
    ](
        std::unordered_map<ComboHandle, int> &distances, 
        std::queue<ComboHandle> &the_queue
    ) {
        ComboHandle current_combo_handle = the_queue.front();
        Combo current_combo = get_combo_from_id(current_combo_handle);
        the_queue.pop();

        for (auto [dx, dy]: neighbour_directions) {
            for (int i = 0; i < current_combo.size(); ++i) {
                auto [ith_x, ith_y] = current_combo[i];
                int new_ith_x = ith_x + dx;
                int new_ith_y = ith_y + dy;
                if (!valid_cell(new_ith_x, new_ith_y) || grid[new_ith_x][new_ith_y] == Cell::OBSTACLE) {
                    new_ith_x = ith_x;
                    new_ith_y = ith_y;
                }
                new_combo_buffer[i] = {new_ith_x, new_ith_y};
            }

            ComboHandle new_combo_handle = get_combo_id(new_combo_buffer);
            if (distances.find(new_combo_handle) == distances.end()) {
                distances[new_combo_handle] = distances[current_combo_handle] + 1;
                the_queue.push(new_combo_handle);
            }
        }

        return current_combo_handle;
    };


    std::unordered_map<ComboHandle, int> combo_distances_rev;
    std::queue<ComboHandle> combo_queue_rev;
    combo_distances_rev[get_combo_id(corresponding_safety_locations)] = 0;
    combo_queue_rev.push(get_combo_id(corresponding_safety_locations));

    std::vector<int> double_choice_indices_buffer(robot_locations.size());
    std::vector<TwoLocations> choices_buffer(robot_locations.size());
    auto advance_queue_rev = [
        &grid, 
        &neighbour_directions,
        &blocked_or_invalid, 
        &new_combo_buffer, 
        &double_choice_indices_buffer, 
        &choices_buffer,
        &get_combo_id,
        &get_combo_from_id
    ](
        std::unordered_map<ComboHandle, int> &distances, 
        std::queue<ComboHandle> &the_queue
    ) {
        ComboHandle current_combo_handle = the_queue.front();
        Combo current_combo = get_combo_from_id(current_combo_handle);
        the_queue.pop();

        for (auto [dx, dy]: neighbour_directions) {
            
            bool impossible = false;
            int num_double_choices = 0;

            for (int i = 0; i < current_combo.size(); ++i) {
                auto [ith_x, ith_y] = current_combo[i];

                int from_x = ith_x - dx;
                int from_y = ith_y - dy;
                int to_x = ith_x + dx;
                int to_y = ith_y + dy;

                if (blocked_or_invalid(from_x, from_y) && !blocked_or_invalid(to_x, to_y)) {
                    impossible = true;
                    break;
                }

                if (blocked_or_invalid(from_x, from_y) /*&& blocked_or_invalid(to_x, to_y)*/) {
                    new_combo_buffer[i] = {ith_x, ith_y};
                    continue;
                }

                if (/*!blocked_or_invalid(from_x, from_y) &&*/ !blocked_or_invalid(to_x, to_y)) {
                    new_combo_buffer[i] = {from_x, from_y};
                    continue;
                }

                double_choice_indices_buffer[num_double_choices] = i;
                choices_buffer[num_double_choices++] = {{from_x, from_y}, {ith_x, ith_y}};
            }

            if (impossible) {
                continue;
            }

            for (int branch = 0; branch < (1 << num_double_choices); ++branch) {
                for(int j = 0; j < num_double_choices; ++j) {
                    int combo_idx = double_choice_indices_buffer[j];
                    int choice_idx = (branch >> j) & 1;
                    new_combo_buffer[combo_idx] = (choice_idx == 0) ? std::get<0>(choices_buffer[j]) : std::get<1>(choices_buffer[j]);
                }

                ComboHandle new_combo_handle = get_combo_id(new_combo_buffer);
                if (distances.find(new_combo_handle) == distances.end()) {
                    distances[new_combo_handle] = distances[current_combo_handle] + 1;
                    the_queue.push(new_combo_handle);
                }
            }
        }

        return current_combo_handle;
    };

    int num_instructions;
    int prev_printed_size = 0;

    while(true) {
        if (combo_queue.empty()) return combo_distances[get_combo_id(corresponding_safety_locations)];
        if (combo_queue_rev.empty()) return combo_distances_rev[get_combo_id(robot_locations)];


        ComboHandle from_first_queue = advance_queue(combo_distances, combo_queue);
        if (combo_distances_rev.find(from_first_queue) != combo_distances_rev.end()) {
            num_instructions = combo_distances[from_first_queue] + combo_distances_rev[from_first_queue];
            break;
        }

        // the second queue grows much quicker, so we curb it
        if (combo_distances_rev.size() < combo_queue.size()) {
            ComboHandle from_second_queue = advance_queue_rev(combo_distances_rev, combo_queue_rev);
            if (combo_distances.find(from_second_queue) != combo_distances.end()) {
                num_instructions = combo_distances[from_second_queue] + combo_distances_rev[from_second_queue];
                break;
            }
        }

        if (combo_queue.size() - prev_printed_size > 100000) {
            prev_printed_size = combo_queue.size();
            log(LogLevel::INFO, "first queue size:  " + std::to_string(combo_queue.size()));
            log(LogLevel::INFO, "second queue size: " + std::to_string(combo_queue_rev.size()));
        }
    }

    log(LogLevel::INFO, "Min instructions: " + std::to_string(num_instructions));
    return num_instructions;
}

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input) {
    // edit here...

    long long result = 1;
    for (const auto &grid: input.grids) {
        result *= min_instructions_to_safety_2(grid);
    }

    return {
        .result = result
    };
}

void save_puzzle_output(const PuzzleOutput &output, const std::string &path) {
    std::ofstream file(path);

    // edit here...
    file << output.result;
}