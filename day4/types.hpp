#pragma once

#include <string>
#include <vector>

struct PuzzleInput {
    // edit here...
    std::vector<std::string> barcodes;
};

const int NUM_VALID_BARCODE_CHARS = 7;
const char VALID_BARCODE_CHARS[7] = {
    'r', 'o', 'y', 'g', 'b', 'v', '?' 
};

struct PuzzleOutput {
    // edit here...
    int result;
};