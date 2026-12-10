#include <iostream>
#include <vector>
#include <cassert>
#include <fstream>
#include "types.hpp"
#include "logger.hpp" 
#include "solutions.hpp"

int main (int argc, char **argv) {
    assert(argc == 3);
    
    std::vector<std::string> args(argv, argv + argc);
    
    assert(args[2] == "1" || args[2] == "2");
    size_t path_size = args[1].size();
    assert(path_size > 4);
    assert(
        args[1][path_size - 4] == '.' && 
        args[1][path_size - 3] == 't' && 
        args[1][path_size - 2] == 'x' && 
        args[1][path_size - 1] == 't'
    );


    log(LogLevel::INFO, "Parsing input...");
    PuzzleInput input = parse_input(args[1]);
    log(LogLevel::INFO, "Parsing done!");


    log(LogLevel::INFO, "Solving part " + args[2] + "...");
    PuzzleOutput output;
    if (args[2] == "1") { 
        output = solve_puzzle_part1(input);
    }
    else {
        output = solve_puzzle_part2(input);
    }
    log(LogLevel::INFO, "Solving part " + args[2] + " done!");

    std::string output_path(args[1], 0, args[1].size() - 4);
    output_path += "_out.txt";

    log(LogLevel::INFO, "Saving output...");
    save_puzzle_output(output, output_path);
    log(LogLevel::INFO, "Saving output done!");

    return 0;
}