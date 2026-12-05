#include <string>
#include <fstream>
#include <cstdint>
#include "solutions.hpp"
#include "types.hpp"

PuzzleInput parse_input(const std::string &path) {
    std::ifstream file(path);

    // edit here...
    std::string program;
    file >> program;

    return { .program = program };
}

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input) {
    // edit here...
    int current_idx = 0;
    uint64_t total_distance = 0;
    for(const auto &waypoint_char: input.program) {
        Waypoint waypoint = waypoint_from_char(waypoint_char);

        current_idx = (current_idx + 1) % waypoints_ordered.size();
        total_distance += 1;
        while (waypoints_ordered[current_idx] != waypoint) {
            current_idx = (current_idx + 1) % waypoints_ordered.size();
            total_distance += 1;
        }
    }

    return { .distance = total_distance };
}

int clockwise_offset_distance(int from, int to) {
    if (to > from) return to - from;
    return to + 6 - from;
}

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input) {
    // edit here...
    int num_waypoints_per_offset[6] = {0, 0, 0, 0, 0, 0};
    for (const auto &waypoint_char: input.program) {
        Waypoint waypoint = waypoint_from_char(waypoint_char);
        int offset = waypoint_offset(waypoint);
        num_waypoints_per_offset[offset] += 1;
    }

    uint64_t total_distance = 0;

    total_distance += 6 * num_waypoints_per_offset[0];
    num_waypoints_per_offset[0] = 0;
    int prev_offset = 0;

    for (int i = 0; i < 5; ++i) {
        int next_offset = -1;
        int mx_distance = 0;
        for (int offset_candidate = 1; offset_candidate <= 5; ++offset_candidate) {
            if (num_waypoints_per_offset[offset_candidate] == 0) continue;

            if (clockwise_offset_distance(prev_offset, offset_candidate) > mx_distance) {
                mx_distance = clockwise_offset_distance(prev_offset, offset_candidate);
                next_offset = offset_candidate;
            }
        }

        if (next_offset == -1) break;

        total_distance += clockwise_offset_distance(prev_offset, next_offset);
        total_distance += 6 * (num_waypoints_per_offset[next_offset] - 1);
        num_waypoints_per_offset[next_offset] = 0;
        prev_offset = next_offset;
    }

    return { .distance = total_distance };
}

void save_puzzle_output(const PuzzleOutput &output, const std::string &path) {
    std::ofstream file(path);

    // edit here...
    file << output.distance;
}