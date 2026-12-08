#include <string>
#include <fstream>
#include "solutions.hpp"
#include "types.hpp"
#include <iostream>
#include <cassert>
#include <optional>

#include <iostream>
#include <Eigen/Dense>
 
using Eigen::MatrixXd;

enum InstructionVariant {
    IS_AT,
    IS_FROM,
    IS_BETWEEN
};

enum Sign {
    POSITIVE,
    NEGATIVE
};

bool is_capital_letter(char c) {
    return c >= 'A' && c <= 'Z';
}

bool is_numeric(char c) {
    return c >= '0' && c <= '9';
}

void parse_substr(const std::string s, size_t &pos, const std::string substr) {
    assert(s.substr(pos, substr.size()) == substr);
    pos += substr.size();
}

std::string parse_string(const std::string s, size_t &pos) {
    assert(pos < s.size() && is_capital_letter(s[pos]));
    std::string result = "";
    while(pos < s.size() && is_capital_letter(s[pos])) {
        result += s[pos++];
    }
    return result;
}

Sign parse_sign(const std::string s, size_t &pos) {
    assert(pos < s.size() && (s[pos] == '+' | s[pos] == '-'));
    if (s[pos] == '+') {
        ++pos;
        return Sign::POSITIVE;
    }
    ++pos;
    return Sign::NEGATIVE;
}

int parse_number(const std::string s, size_t &pos) {
    assert(pos < s.size() && is_numeric(s[pos]));
    int result = 0;
    while(pos < s.size() && is_numeric(s[pos])) {
        result = result * 10 + s[pos++] - '0';
    }
    return result;
}

void parse_eol(const std::string s, size_t &pos) {
    assert(pos == s.size());
}

InstructionVariant parse_instruction_variant(const std::string s, size_t &pos) {
    assert(s.substr(pos, 4) == " is ");
    pos += 4;
    if (s.substr(pos, 3) == "at ") {
        pos += 3;
        return InstructionVariant::IS_AT;
    }
    if (s.substr(pos, 8) == "between ") {
        pos += 8;
        return InstructionVariant::IS_BETWEEN;
    }

    return InstructionVariant::IS_FROM;
}

PuzzleInput parse_input(const std::string &path) {
    std::ifstream file(path);

    // edit here...

    std::unordered_map<NodeID, int> node_id_to_handle;
    std::vector<Instruction> instructions;
    int shovel_handle;
    int x_handle;

    auto register_node = [&node_id_to_handle, &shovel_handle, &x_handle](NodeID node_id) {
        int node_handle;
        if (node_id_to_handle.find(node_id) == node_id_to_handle.end()) {
            node_handle = node_id_to_handle.size();
            node_id_to_handle[node_id] = node_handle;
        }
        else {
            node_handle = node_id_to_handle[node_id];
        }

        if (node_id == SHOVEL_NODE_ID) {
            shovel_handle = node_handle;
        }

        if (node_id == X_NODE_ID) {
            x_handle = node_handle;
        }

        return node_handle;
    };

    std::string line;
    while(std::getline(file, line)) {
        size_t pos = 0;
        std::string node_id = parse_string(line, pos);
        int node_handle = register_node(node_id);

        InstructionVariant instruction_variant = parse_instruction_variant(line, pos);

        if (instruction_variant == InstructionVariant::IS_AT) {
            float x = parse_number(line, pos);

            parse_substr(line, pos, ",");

            float y = parse_number(line, pos);

            parse_eol(line, pos);

            instructions.push_back(
                Location{
                    .node_handle = node_handle, 
                    .location = {x, y}
                }
            );
        }
        else if (instruction_variant == InstructionVariant::IS_BETWEEN) {
            std::string node_id_first = parse_string(line, pos);
            int node_handle_first = register_node(node_id_first);

            parse_substr(line, pos, " and ");

            std::string node_id_second = parse_string(line, pos);
            int node_handle_second = register_node(node_id_second);

            parse_eol(line, pos);

            instructions.push_back(
                Between{
                    .node_handle = node_handle,
                    .node_handle_first = node_handle_first, 
                    .node_handle_second = node_handle_second
                }
            );
        }
        else if (instruction_variant == InstructionVariant::IS_FROM) {
            Sign x_sign = parse_sign(line, pos);
            float x = parse_number(line, pos);

            parse_substr(line, pos, ",");

            Sign y_sign = parse_sign(line, pos);
            float y = parse_number(line, pos);

            parse_substr(line, pos, " from ");

            std::string node_id_from = parse_string(line, pos);
            int node_handle_from = register_node(node_id_from);

            parse_eol(line, pos);

            instructions.push_back(
                RelativeLocation {
                    .node_handle = node_handle, 
                    .node_handle_from = node_handle_from, 
                    .location_diff = {
                        x * (x_sign == Sign::POSITIVE ? 1 : -1), 
                        y * (y_sign == Sign::POSITIVE ? 1 : -1)
                    }
                }
            );
        }
        else {
            assert(false);
        }
    }
    return {
        .node_id_to_handle = node_id_to_handle,
        .instructions = instructions,
        .shovel_handle = shovel_handle,
        .x_handle = x_handle
    };
}

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input) {
    // edit here...

    std::vector<std::vector<int>> node_handle_to_instruction_idxs(input.node_id_to_handle.size(), std::vector<int>{});
    for(int i = 0; i < input.instructions.size(); ++i) {
        if (const auto *location = std::get_if<Location>(&input.instructions[i])) {
            node_handle_to_instruction_idxs[location->node_handle].push_back(i);
        }
        else if (const auto *relative_location = std::get_if<RelativeLocation>(&input.instructions[i])) {
            node_handle_to_instruction_idxs[relative_location->node_handle].push_back(i);
        }
        else if (const auto *between = std::get_if<Between>(&input.instructions[i])) {
            node_handle_to_instruction_idxs[between->node_handle].push_back(i);
        }
    }

    std::vector<std::optional<std::tuple<float, float>>> locations(input.node_id_to_handle.size(), std::nullopt);
    std::vector<bool> visited(input.node_id_to_handle.size(), false);

    auto find_location = [&locations, &node_handle_to_instruction_idxs, &visited, &input](auto &&self, int node_handle) {
        if(visited[node_handle] || locations[node_handle].has_value()) {
            return;
        }

        visited[node_handle] = true;

        for (auto instruction_idx: node_handle_to_instruction_idxs[node_handle]) {
            const auto &instruction = input.instructions[instruction_idx];

            if (const auto *location = std::get_if<Location>(&instruction)) {
                locations[node_handle] = location->location;
                return;
            }
            else if (const auto *relative_location = std::get_if<RelativeLocation>(&instruction)) {
                self(self, relative_location->node_handle_from);
                if (locations[relative_location->node_handle_from].has_value()) {

                    locations[node_handle] = locations[relative_location->node_handle_from].value();
                    std::get<0>(locations[node_handle].value()) += std::get<0>(relative_location->location_diff);
                    std::get<1>(locations[node_handle].value()) += std::get<1>(relative_location->location_diff);

                    return;
                }

            }
            else if (const auto *between = std::get_if<Between>(&instruction)) {
                self(self, between->node_handle_first);
                self(self, between->node_handle_second);
                if (locations[between->node_handle_first].has_value() && locations[between->node_handle_second].has_value()) {
                    locations[node_handle] = {
                        (std::get<0>(locations[between->node_handle_first].value()) + std::get<0>(locations[between->node_handle_second].value())) / 2.0,
                        (std::get<1>(locations[between->node_handle_first].value()) + std::get<1>(locations[between->node_handle_second].value())) / 2.0
                    };
                }
            }
        }
    };

    find_location(find_location, input.shovel_handle);
    std::tuple<float, float> shovel_location = locations[input.shovel_handle].value();

    return {
        .shovel_location = shovel_location
    };
}

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input) {
    // edit here...
    
    std::vector<std::optional<std::tuple<float, float>>> locations(input.node_id_to_handle.size(), std::nullopt);

    Eigen::MatrixXd instruction_matrix_0 = Eigen::MatrixXd::Zero(input.instructions.size(), input.node_id_to_handle.size());
    Eigen::VectorXd instruction_values_0 = Eigen::VectorXd::Zero(input.instructions.size());

    Eigen::MatrixXd instruction_matrix_1 = Eigen::MatrixXd::Zero(input.instructions.size(), input.node_id_to_handle.size());
    Eigen::VectorXd instruction_values_1 = Eigen::VectorXd::Zero(input.instructions.size());
    
    for(int i = 0; i < input.instructions.size(); ++i) {
        if (const auto *location = std::get_if<Location>(&input.instructions[i])) {
            instruction_matrix_0(i, location->node_handle) = 1.0;
            instruction_values_0(i) = std::get<0>(location->location);

            instruction_matrix_1(i, location->node_handle) = 1.0;
            instruction_values_1(i) = std::get<1>(location->location);
        }
        else if (const auto *relative_location = std::get_if<RelativeLocation>(&input.instructions[i])) {
            instruction_matrix_0(i, relative_location->node_handle) = 1.0;
            instruction_matrix_0(i, relative_location->node_handle_from) = -1.0;
            instruction_values_0(i) = std::get<0>(relative_location->location_diff);

            instruction_matrix_1(i, relative_location->node_handle) = 1.0;
            instruction_matrix_1(i, relative_location->node_handle_from) = -1.0;
            instruction_values_1(i) = std::get<1>(relative_location->location_diff);
        }
        else if (const auto *between = std::get_if<Between>(&input.instructions[i])) {
            instruction_matrix_0(i, between->node_handle) = 2.0;
            instruction_matrix_0(i, between->node_handle_first) = -1.0;
            instruction_matrix_0(i, between->node_handle_second) = -1.0;
            instruction_values_0(i) = 0.0;

            instruction_matrix_1(i, between->node_handle) = 2.0;
            instruction_matrix_1(i, between->node_handle_first) = -1.0;
            instruction_matrix_1(i, between->node_handle_second) = -1.0;
            instruction_values_1(i) = 0.0;
        }
    }

    Eigen::VectorXd solution_0 = instruction_matrix_0.colPivHouseholderQr().solve(instruction_values_0);
    Eigen::VectorXd solution_1 = instruction_matrix_1.colPivHouseholderQr().solve(instruction_values_1);

    std::tuple<float, float> shovel_location = {solution_0(input.shovel_handle), solution_1(input.shovel_handle)};
    std::tuple<float, float> x_location = {solution_0(input.x_handle), solution_1(input.x_handle)};

    return {
        .shovel_location = shovel_location,
        .x_location = x_location
    };
}

void save_puzzle_output(const PuzzleOutput &output, const std::string &path) {
    std::ofstream file(path);

    // edit here...
    file << std::get<0>(output.shovel_location) << "," << std::get<1>(output.shovel_location) << std::endl;
    file << std::get<0>(output.x_location) << "," << std::get<1>(output.x_location) << std::endl;
}