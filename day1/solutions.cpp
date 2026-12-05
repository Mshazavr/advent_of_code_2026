#include <string>
#include <fstream>
#include "solutions.hpp"
#include "types.hpp"
#include <unordered_map>
#include <algorithm>
#include <cassert>
#include <tuple>

PuzzleInput parse_input(const std::string &path) {
    std::ifstream file(path);

    std::vector<int> thing_ids;
    int next_value;
    while (file >> next_value) {
        thing_ids.push_back(next_value);
    }

    return {
        .thing_ids = thing_ids
    };
}

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input) {
    std::unordered_map<int, int> id_frequencies;
    for (const auto &thing_id: input.thing_ids) {
        id_frequencies[thing_id] += 1;
    }

    std::vector<std::tuple<int, int>> frequency_id_tuples;
    frequency_id_tuples.reserve(input.thing_ids.size());
    for (const auto &thing_id: input.thing_ids) {
        int current_frequency = id_frequencies[thing_id];
        if (current_frequency > 0) {
            frequency_id_tuples.push_back({current_frequency, thing_id});
            id_frequencies[thing_id] = 0;
        }
    }

    sort(frequency_id_tuples.begin(), frequency_id_tuples.end());

    int n = frequency_id_tuples.size();
    assert(n > 2);

    return {
        .result = (
            std::get<1>(frequency_id_tuples[n - 1]) * 
            std::get<1>(frequency_id_tuples[n - 2]) * 
            std::get<1>(frequency_id_tuples[n - 3])
        )
    };
}

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input) {
    std::unordered_map<int, int> id_frequencies;
    for (const auto &thing_id: input.thing_ids) {
        id_frequencies[thing_id] += 1;
    }

    std::vector<std::tuple<int, int>> frequency_id_tuples;
    frequency_id_tuples.reserve(input.thing_ids.size());
    for (const auto &thing_id: input.thing_ids) {
        int current_frequency = id_frequencies[thing_id];
        if (current_frequency > 0) {
            frequency_id_tuples.push_back({current_frequency, thing_id});
            id_frequencies[thing_id] = 0;
        }
    }

    sort(frequency_id_tuples.begin(), frequency_id_tuples.end());

    int n = frequency_id_tuples.size();
    assert(n > 2);

    return {
        .result = (
            std::get<1>(frequency_id_tuples[0]) * 
            std::get<1>(frequency_id_tuples[1]) * 
            std::get<1>(frequency_id_tuples[2])
        )
    };
}

void save_puzzle_output(const PuzzleOutput &output, const std::string &path) {
    std::ofstream file(path);
    file << output.result << std::endl;
}