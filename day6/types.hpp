#pragma once

#include <vector>
#include <unordered_map>
#include <tuple>

typedef int NodeID;

struct PuzzleInput {
    // edit here...
    std::unordered_map<NodeID, int> node_id_to_bounded_id;
    std::vector<NodeID> bounded_id_to_node_id;
    std::vector<std::vector<int>> graph;
};

struct PuzzleOutput {
    // edit here...
    NodeID central_node;
    std::tuple<int, int> target_coordinates;
};