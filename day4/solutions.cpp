#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <cassert>
#include <algorithm>
#include "solutions.hpp"
#include "types.hpp"

PuzzleInput parse_input(const std::string &path) {
    std::ifstream file(path);

    // edit here...
    std::vector<std::string> barcodes;
    std::string line;
    while (file >> line) {
        for (auto c: line) {
            bool found = false;
            for (int i = 0; i < NUM_VALID_BARCODE_CHARS; ++i) {
                if (c == VALID_BARCODE_CHARS[i]) {
                    found = true;
                    break;
                }
            }
            assert(found);
        }
        barcodes.push_back(line);
    }
    return {
        .barcodes = barcodes
    };
}

int min_instruction_length_for_barcode(const std::string &barcode) {
    std::vector<char> position_mask(barcode.size(), ' '); 
    for (int instr_length = 1; instr_length < barcode.size(); ++instr_length) {
        bool possible = true;
        for (int i = 0; i < barcode.size(); ++i) {
            int code_position = i % instr_length;
            if (barcode[i] == '?') continue;
            if (position_mask[code_position] == ' ') {
                position_mask[code_position] = barcode[i];
            }
            else if (position_mask[code_position] != barcode[i]){
                possible = false;
                break;
            }
        }
        if(possible) {
            return instr_length;
        }
        std::fill(position_mask.begin(), position_mask.end(), ' ');
    }
    return barcode.size();
}

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input) {
    // edit here...

    int result = 0;
    for (const auto &barcode: input.barcodes) {
        result += min_instruction_length_for_barcode(barcode);
    }

    return {
        .result = result
    };
}

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input) {
    // edit here...
    std::string giant_barcode;
    for (const auto &barcode: input.barcodes) {
        giant_barcode += barcode;
    }
    int result = min_instruction_length_for_barcode(giant_barcode);
    return { .result = result };
}

void save_puzzle_output(const PuzzleOutput &output, const std::string &path) {
    std::ofstream file(path);

    // edit here...
    file << output.result;
}