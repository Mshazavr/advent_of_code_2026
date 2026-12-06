#include <string>
#include <fstream>
#include "solutions.hpp"
#include "types.hpp"
#include <unordered_map>
#include <tuple>
#include <cassert>
#include <iostream>
#include <queue>
#include <cmath>

bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

NodeID parse_node_id(const std::string s, size_t &pos) {
    assert(pos < s.size());
    assert(is_digit(s[pos]));
    
    int node_id = 0;
    while(pos < s.size() && is_digit(s[pos])) {
        node_id *= 10;
        node_id += s[pos] - '0';
        ++pos;
    }

    return node_id;
}

PuzzleInput parse_input(const std::string &path) {
    std::ifstream file(path);

    // edit here...
    std::unordered_map<NodeID, int> node_id_to_bounded_id;
    std::vector<NodeID> bounded_id_to_node_id;
    std::vector<std::vector<int>> graph;

    auto checkin_node_id = [&node_id_to_bounded_id, &bounded_id_to_node_id, &graph](NodeID node_id) {
        if (node_id_to_bounded_id.find(node_id) != node_id_to_bounded_id.end()) {
            return;
        }

        node_id_to_bounded_id[node_id] = bounded_id_to_node_id.size();
        bounded_id_to_node_id.push_back(node_id);
        graph.push_back({});
    }; 

    std::string line;
    while (file >> line) {
        size_t pos = 0;
        
        NodeID node_a = parse_node_id(line, pos);
        
        assert(pos < line.size() && line[pos] == '-');
        ++pos;

        while(pos < line.size()) {
            NodeID node_b = parse_node_id(line, pos);
            if (pos < line.size()) {
                assert(line[pos] == ',');
                ++pos;
            }

            checkin_node_id(node_a);
            checkin_node_id(node_b);

            int node_a_bounded_id = node_id_to_bounded_id[node_a];
            int node_b_bounded_id = node_id_to_bounded_id[node_b];

            graph[node_a_bounded_id].push_back(node_b_bounded_id);
            graph[node_b_bounded_id].push_back(node_a_bounded_id);
        }

    }

    return {
        .node_id_to_bounded_id = node_id_to_bounded_id,
        .bounded_id_to_node_id = bounded_id_to_node_id,
        .graph = graph
    };
}

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input) {
    // edit here...

    int corner_nodes[4];
    int next_corner_node_idx = 0;
    for(int node = 0; node < input.graph.size(); ++node) {
        if (input.graph[node].size() == 2) {
            corner_nodes[next_corner_node_idx++] = node;
        }
    }
    assert(next_corner_node_idx == 4);

    std::vector<int> distance_from_corner[4];

    for (int i = 0; i < 4; ++i) {
        int start_node = corner_nodes[i];
        distance_from_corner[i] = std::vector<int>(input.graph.size(), -1);
        distance_from_corner[i][start_node] = 0;

        std::queue<int> node_queue;
        node_queue.push(start_node);
        while(!node_queue.empty()) {
            int node = node_queue.front();
            node_queue.pop();
            for (auto nb: input.graph[node]) {
                if (distance_from_corner[i][nb] == -1) {
                    distance_from_corner[i][nb] = distance_from_corner[i][node] + 1;
                    node_queue.push(nb);
                }
            }
        }
    }

    int central_node_bounded_id;
    for (int node = 0; node < input.graph.size(); ++node) {
        if (
            distance_from_corner[0][node] == distance_from_corner[1][node] &&
            distance_from_corner[0][node] == distance_from_corner[2][node] &&
            distance_from_corner[0][node] == distance_from_corner[3][node]
        ) {
            central_node_bounded_id = node;
            break;
        }
    }

    return {
        .central_node = input.bounded_id_to_node_id[central_node_bounded_id]
    };
}

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input) {
    // edit here...
    const NodeID ORIENTING_NODE_IDS[3] = {1, 2, 3};
    
    const std::tuple<int, int> ORIENTING_NODE_COORDINATES[3] = {
        {47, 30}, {29, 59}, {56, 35}
    };
    const NodeID TARGET_NODE_ID = 2026;
    
    //const std::tuple<int, int> ORIENTING_NODE_COORDINATES[3] = {
    //    {11, 20}, {10, 22}, {12, 20}
    //};
    //const NodeID TARGET_NODE_ID = 7;

    const int target_node_bounded_id = input.node_id_to_bounded_id.at(TARGET_NODE_ID);
    const int orienting_node_bounded_ids[3] = {
        input.node_id_to_bounded_id.at(ORIENTING_NODE_IDS[0]),
        input.node_id_to_bounded_id.at(ORIENTING_NODE_IDS[1]),
        input.node_id_to_bounded_id.at(ORIENTING_NODE_IDS[2])
    };

    int corner_nodes[4];
    int next_corner_node_idx = 0;
    for(int node = 0; node < input.graph.size(); ++node) {
        if (input.graph[node].size() == 2) {
            corner_nodes[next_corner_node_idx++] = node;
        }
    }
    assert(next_corner_node_idx == 4);

    std::vector<int> distance_from_corner[4];

    for (int i = 0; i < 4; ++i) {
        int start_node = corner_nodes[i];
        distance_from_corner[i] = std::vector<int>(input.graph.size(), -1);
        distance_from_corner[i][start_node] = 0;

        std::queue<int> node_queue;
        node_queue.push(start_node);
        while(!node_queue.empty()) {
            int node = node_queue.front();
            node_queue.pop();
            for (auto nb: input.graph[node]) {
                if (distance_from_corner[i][nb] == -1) {
                    distance_from_corner[i][nb] = distance_from_corner[i][node] + 1;
                    node_queue.push(nb);
                }
            }
        }
    }

    int N = input.graph.size();
    int K = std::sqrt(N);

    std::tuple<int, int> orienting_node_grid_coordinates[3];

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (i == j) continue;
            if (distance_from_corner[i][corner_nodes[j]] != K - 1) continue;

            for (int k = 0; k < 3; ++k) {
                int distance_ul = distance_from_corner[i][orienting_node_bounded_ids[k]];
                int distance_ur = distance_from_corner[j][orienting_node_bounded_ids[k]];

                int row = (distance_ul + distance_ur - K + 1) / 2;
                int col = distance_ul - row;
                orienting_node_grid_coordinates[k] = {row, col};
            }

            int ul_coord_x = std::get<0>(ORIENTING_NODE_COORDINATES[0]) - std::get<0>(orienting_node_grid_coordinates[0]);
            int ul_coord_y = std::get<1>(ORIENTING_NODE_COORDINATES[0]) - std::get<1>(orienting_node_grid_coordinates[0]);

            if (
                ul_coord_x == std::get<0>(ORIENTING_NODE_COORDINATES[1]) - std::get<0>(orienting_node_grid_coordinates[1]) &&
                ul_coord_x == std::get<0>(ORIENTING_NODE_COORDINATES[2]) - std::get<0>(orienting_node_grid_coordinates[2]) &&
                ul_coord_y == std::get<1>(ORIENTING_NODE_COORDINATES[1]) - std::get<1>(orienting_node_grid_coordinates[1]) &&
                ul_coord_y == std::get<1>(ORIENTING_NODE_COORDINATES[2]) - std::get<1>(orienting_node_grid_coordinates[2])
            ) {
                int distance_ul = distance_from_corner[i][target_node_bounded_id];
                int distance_ur = distance_from_corner[j][target_node_bounded_id];

                int row = (distance_ul + distance_ur - K + 1) / 2;
                int col = distance_ul - row;
                return {
                    .target_coordinates = {ul_coord_x + row, ul_coord_y + col}
                };
            }
        }
    }

    assert(false);
    return {};
}

void save_puzzle_output(const PuzzleOutput &output, const std::string &path) {
    std::ofstream file(path);

    // edit here...
    file << output.central_node << std::endl;
    file << std::get<0>(output.target_coordinates) << ", " << std::get<1>(output.target_coordinates) << std::endl;
}