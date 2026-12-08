#include <string>
#include <fstream>
#include "solutions.hpp"
#include <iostream>
#include "types.hpp"

PuzzleInput parse_input(const std::string &path) {
    std::ifstream file(path);

    // edit here...
    PuzzleInput input = {};
    std::string throwaway;

    file >> throwaway;
    file >> input.seed;

    file >> throwaway >> throwaway;
    file >> input.start;

    file >> throwaway >> throwaway;
    file >> input.length;

    return input;
}

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input) {
    // edit here...

    std::string sequence = input.seed;
    int step = 1;
    while (sequence.size() < input.start + input.length + 1) {
        for (int i = step - 1 + step - 1; i >= step - 1; --i) {
            sequence += sequence[i];
        }
        ++step;
    }

    return {
        .password = sequence.substr(input.start - 1, input.length)
    };
}

long long reduce_index(long long seed_length, long long index) {
    if (index <= seed_length) {
        return index;
    }
    long long delta = index - seed_length;
    long long k = 1;
    while((k * (k+1)) / 2 < delta) {
        ++k;
    }

    if ((k * (k+1)) / 2 == delta) {
        return k;
    }

    long long delta_delta = ((k * (k+1)) / 2) - delta;
    return k + delta_delta;
}

long long full_reduce_index(long long seed_length, long long index) {
    while (index > seed_length) {
        index = reduce_index(seed_length, index);
    }
    return index;
}

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input) {
    // edit here...
    const long long start_offset = 100000000000000;
    const long long actual_start = input.start + start_offset;

    std::string password = "";
    for (long long idx = actual_start; idx < actual_start + (long long)input.length; ++idx) {
        long long reduced_index = full_reduce_index(input.seed.size(), idx);
        password += input.seed[reduced_index - 1];
    }

    return {
        .password = password
    };
}

void save_puzzle_output(const PuzzleOutput &output, const std::string &path) {
    std::ofstream file(path);

    // edit here...
    file << output.password << std::endl;
}