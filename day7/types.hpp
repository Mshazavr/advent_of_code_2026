#pragma once

#include <unordered_map>
#include <vector>
#include <string>
#include <variant>
#include <tuple>

typedef std::string NodeID;

const NodeID SHOVEL_NODE_ID = "SHOVEL";
const NodeID X_NODE_ID = "X";

struct Location {
    int node_handle;
    std::tuple<float, float> location;
};

struct RelativeLocation {
    int node_handle;
    int node_handle_from;
    std::tuple<float, float> location_diff;
};

struct Between {
    int node_handle;
    int node_handle_first;
    int node_handle_second;
};

typedef std::variant<Location, RelativeLocation, Between> Instruction;

struct PuzzleInput {
    // edit here...
    std::unordered_map<NodeID, int> node_id_to_handle;
    std::vector<Instruction> instructions;
    int shovel_handle;
    int x_handle;
};

struct PuzzleOutput {
    // edit here...
    std::tuple<float, float> shovel_location;
    std::tuple<float, float> x_location;
};