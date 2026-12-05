#pragma once 

#include "types.hpp"

PuzzleInput parse_input(const std::string &path);

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input);

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input);

void save_puzzle_output(const PuzzleOutput &output, const std::string &path);