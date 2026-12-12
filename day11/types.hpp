#pragma once

#include <vector>
#include <variant>
#include <optional>

enum ConditionType {
    LESS,
    MORE
};

struct Condition {
    ConditionType type;
    long long threshold;
};

enum InstructionType {
    ADD,
    SUB
};

struct Instruction {
    InstructionType type;
    long long value;
    std::optional<Condition> condition;
};

const long long PI_ID = 2026;

struct PuzzleInput {
    // edit here...
    std::vector<Instruction> instructions;
};

struct PuzzleOutput {
    // edit here...
    long long result;
};