#include <string>
#include <fstream>
#include "solutions.hpp"
#include "types.hpp"
#include "logger.hpp"
#include <iostream>
#include <cassert>
#include <unordered_set>
#include <algorithm>

PuzzleInput parse_input(const std::string &path) {
    std::ifstream file(path);

    auto is_numeric = [](char c) { return c >= '0' && c <= '9'; };

    std::string line;
    auto parse_whitespaces = [&line](int &pos) {
        bool has_whitespace = false;
        while(pos < line.size() && line[pos] == ' ') {
            ++pos;
            has_whitespace = true;
        }
        return has_whitespace;
    };
    auto parse_token = [&line](int &pos, const std::string &token) {
        if (line.substr(pos, token.size()) != token) {
            return false;
        }
        pos += token.size();
        return true;
    };
    auto parse_number = [&line, &is_numeric](int &pos) {
        assert(pos < line.size() && (is_numeric(line[pos]) || line[pos] == '-'));
        long long factor = 1;
        if (line[pos] == '-') {
            factor = -1;
            ++pos;
        }

        long long result = 0;
        while (is_numeric(line[pos])) {
            result = result * 10ll + (long long)(line[pos++] - '0');
        }
        return result * factor;
    };
    auto parse_sign = [&line](int &pos) {
        assert(pos < line.size() && line[pos] == '<' || line[pos] == '>');
        char result = line[pos++];
        return result;
    };

    // edit here...
    Instruction instruction_buffer = {};
    std::vector<Instruction> instructions;
    while(std::getline(file, line)) {
        int pos = 0;
        assert(parse_token(pos, "acc")); 
        assert(parse_whitespaces(pos));
        assert(parse_token(pos, "="));
        assert(parse_whitespaces(pos));
        if (parse_token(pos, "acc")) {
            instruction_buffer.type = InstructionType::ADD;
            assert(parse_whitespaces(pos));
            assert(parse_token(pos, "+"));
            assert(parse_whitespaces(pos));
            instruction_buffer.value = parse_number(pos);
            parse_whitespaces(pos);
        }
        else {
            instruction_buffer.type = InstructionType::SUB;
            instruction_buffer.value = parse_number(pos);
            assert(parse_whitespaces(pos));
            assert(parse_token(pos, "-"));
            assert(parse_whitespaces(pos));
            assert(parse_token(pos, "acc"));
            parse_whitespaces(pos);
        }

        if (parse_token(pos, "if")) {
            assert(parse_whitespaces(pos));
            assert(parse_token(pos, "acc"));
            assert(parse_whitespaces(pos));
            char sign = parse_sign(pos);
            assert(parse_whitespaces(pos));
            long long threshold = parse_number(pos);
            if (sign == '<') {
                instruction_buffer.condition = {
                    .type = ConditionType::LESS,
                    .threshold = threshold
                };
            }
            else /*(sign == '>')*/ {
                assert(sign == '>');
                instruction_buffer.condition = {
                    .type = ConditionType::MORE,
                    .threshold = threshold
                };
            }
        }
        else {
            assert(pos == line.size());
            instruction_buffer.condition = std::nullopt;
        }

        instructions.push_back(instruction_buffer);
    }

    return {
        .instructions = instructions
    };
}

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input) {
    // edit here...
    long long result = PI_ID;
    for (const auto &instruction: input.instructions) {
        bool condition_pass = true;
        if (instruction.condition.has_value()) {
            const auto &condition = instruction.condition.value();
            if (condition.type == ConditionType::LESS) {
                condition_pass = result < condition.threshold;
            }
            else /*if (condition.type == ConditionType::MORE)*/ {
                condition_pass = result > condition.threshold;
            }
        }

        if (!condition_pass) {
            continue;
        }

        if (instruction.type == InstructionType::ADD) {
            result = result + instruction.value;
        }
        else {
            result = instruction.value - result;
        }
    }

    return {
        .result = result
    };
}

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input) {
    // edit here...

    using Interval = std::tuple<long long, long long>;
    using PreImage = std::vector<Interval>;

    auto consolidate_preimage = [](PreImage &preimage) {
        sort(preimage.begin(), preimage.end());
        PreImage consolidated_preimage;
        for(const auto &interval: preimage) {
            if (consolidated_preimage.empty()) {
                consolidated_preimage.push_back(interval);
                continue;
            }

            const auto &[new_s, new_e] = interval;
            auto &[last_s, last_e] = consolidated_preimage.back();
            if (new_s > last_e + 1) {
                consolidated_preimage.push_back(interval);
            }
            else {
                last_e = std::max(last_e, new_e);
            }
        }
        // the careless copying could be optimized
        preimage = consolidated_preimage;
    };

    auto instruction_base_inverse = [](const Instruction &instruction, const Interval &interval) {
        if (instruction.type == InstructionType::ADD) {
            return Interval {
                std::get<0>(interval) - instruction.value, 
                std::get<1>(interval) - instruction.value
            };
        }
        else {
            return Interval {
                instruction.value - std::get<1>(interval),
                instruction.value - std::get<0>(interval),
            };
        }
    };

    auto upper_bound = [](const Interval &interval, long long threshold) -> std::optional<Interval> {
        if (std::get<0>(interval) < threshold) {
            return Interval {
                std::get<0>(interval),
                std::min(std::get<1>(interval), threshold - 1),
            };
        }
        return std::nullopt;
    };

    auto lower_bound = [](const Interval &interval, long long threshold) -> std::optional<Interval> {
        if (std::get<1>(interval) > threshold) {
            return Interval {
                std::max(std::get<0>(interval), threshold + 1),
                std::get<1>(interval),
            };
        }
        return std::nullopt;
    };

    std::vector<Interval> preimage = {{PI_ID, PI_ID}};
    std::vector<Interval> new_preimage_buffer;
    preimage.reserve(10000000);
    new_preimage_buffer.reserve(10000000);

    for (int instruction_idx = (int)input.instructions.size() - 1; instruction_idx >= 0; --instruction_idx) {
        auto &instruction = input.instructions[instruction_idx];
        new_preimage_buffer.clear();
        
        for (auto target: preimage) {
            Interval base_inverse = instruction_base_inverse(instruction, target);

            if (!instruction.condition.has_value()) {
                new_preimage_buffer.push_back(base_inverse);
            }
            else {
                const auto &condition = instruction.condition.value();

                std::optional<Interval> base_inverse_clipped = (
                    condition.type == ConditionType::LESS
                    ? upper_bound(base_inverse, condition.threshold)
                    : lower_bound(base_inverse, condition.threshold)
                );
                if (base_inverse_clipped.has_value()) {
                    new_preimage_buffer.push_back(base_inverse_clipped.value());
                }

                std::optional<Interval> target_clipped = (
                    condition.type == ConditionType::LESS
                    ? lower_bound(target, condition.threshold - 1)
                    : upper_bound(target, condition.threshold + 1)
                );
                if (target_clipped.has_value()) {
                    new_preimage_buffer.push_back(target_clipped.value());
                }
            }
        }

        consolidate_preimage(new_preimage_buffer);

        preimage = new_preimage_buffer;
    }

    long long preimage_size = 0;
    for (const auto &interval: preimage) {
        preimage_size += std::get<1>(interval) - std::get<0>(interval) + 1ll;
    }

    return {
        .result = preimage_size
    };
}

void save_puzzle_output(const PuzzleOutput &output, const std::string &path) {
    std::ofstream file(path);

    // edit here...
    file << output.result << std::endl;
}