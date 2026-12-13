#include <string>
#include <fstream>
#include "solutions.hpp"
#include "types.hpp"
#include <cassert>
#include <unordered_map>
#include <iostream>
#include <optional>
#include <queue>
#include "logger.hpp"

PuzzleInput parse_input(const std::string &path) {
    std::ifstream file(path);

    std::unordered_map<RoomName, RoomID> room_name_to_id;
    std::vector<Room> rooms;
    auto get_room_id = [&room_name_to_id, &rooms](char name) {
        RoomID room_id;
        if (room_name_to_id.find(name) == room_name_to_id.end()) {
            room_id = room_name_to_id.size();
            room_name_to_id[name] = room_id;
            rooms.push_back({});
        }
        else {
            room_id = room_name_to_id[name];
        }
        return room_id;
    };

    // edit here...
    std::string line;

    while(std::getline(file, line)) {
        if (line.size() == 0) continue;

        assert(line.substr(0, 6) == "Room \"");
        RoomName room_name = line[6];
        RoomID room_id = get_room_id(room_name);
        assert(line.substr(7, 2) == "\":");

        std::vector<std::vector<RoomID>> recursive;
        std::getline(file, line);
        while(std::getline(file, line)) {
            if (line.size() == 0) break;
            std::vector<RoomID> row;
            for (auto name: line) {
                row.push_back(get_room_id(name));
            }
            recursive.push_back(row);
        }

        std::vector<std::vector<Cell>> mundane;
        while(std::getline(file, line)) {
            if (line.size() == 0) break;
            std::vector<Cell> row;
            for (auto cell: line) {
                if (cell == '.') {
                    row.push_back(Cell::EMPTY);
                }
                else { 
                    assert(cell == '#');
                    row.push_back(Cell::BLOCKED);
                }
            }
            mundane.push_back(row);
        }

        rooms[room_id] = { recursive, mundane };
    }
    return {
        .room_name_to_id = room_name_to_id,
        .rooms = rooms
    };
}

PuzzleOutput solve_puzzle_part1(const PuzzleInput &input) {
    // edit here...
    int starting_room_id = input.room_name_to_id.at(STARTING_ROOM_NAME);
    assert(input.rooms.size() > starting_room_id);
    const long long base_length = input.rooms[starting_room_id].recursive.size();
    assert(base_length > 0);
    for (const auto &room: input.rooms) {
        assert(room.recursive.size() == base_length);
        assert(room.recursive[0].size() == base_length);
        assert(room.mundane.size() == base_length);
        assert(room.mundane[0].size() == base_length);
    }

    using RoomDepth = int;
    struct GridKey { 
        RoomID room_id; 
        RoomDepth room_depth; 
        auto operator<=>(const GridKey &other) const = default;
    };
    enum Side { WEST, NORTH, EAST, SOUTH };
    auto opposite_side = [](Side side) {
        if (side == Side::WEST) return Side::EAST;
        if (side == Side::EAST) return Side::WEST;
        if (side == Side::NORTH) return Side::SOUTH;
        if (side == Side::SOUTH) return Side::NORTH;
        assert(false);
    };
    auto side_diffs = [](Side &side) -> std::tuple<int, int>{
        if (side == Side::WEST) return {0, -1};
        if (side == Side::EAST) return {0, 1};
        if (side == Side::NORTH) return {-1, 0};
        if (side == Side::SOUTH) return {1, 0};
        assert(false);
    };
    std::vector<Side> all_sides = {Side::WEST, Side::EAST, Side::NORTH, Side::SOUTH};

    struct Coordinates { 
        int x; 
        int y; 
        auto operator<=>(const Coordinates &other) const = default;
    };
    auto invalid_coordinates = [&base_length](int x, int y) {
        return x < 0 || x >= base_length || y < 0 || y >= base_length;
    };

    using Offset = long long;
    struct BoundaryIdentifier { 
        Side side; 
        Offset offset; 
        auto operator<=>(const BoundaryIdentifier &other) const = default;
    };

    
    // ------------------------------------------------------------
    // Internal Node Types
    // ------------------------------------------------------------
    struct InternalNodeKey { 
        GridKey grid_key; 
        Coordinates coordinates; 
        BoundaryIdentifier boundary_identifier;
        auto operator<=>(const InternalNodeKey &other) const = default;
    };
    using InternalNodeIdx = int;
    std::unordered_map<InternalNodeIdx, std::unordered_map<InternalNodeIdx, long long>> internal_distances;
    std::vector<InternalNodeKey> all_internal_nodes;
    struct InternalNodeKeyHasher {
        const long long base_length;
        std::size_t operator()(const InternalNodeKey& node_key) const noexcept {
            std::hash<long long> hasher;
            long long seed = 0;
            seed ^= hasher(node_key.grid_key.room_id * REQUIRED_DEPTH + node_key.grid_key.room_depth) + 0x9e3779b9ll + (seed << 6ll) + (seed >> 2ll);
            seed ^= hasher(node_key.coordinates.x * base_length + node_key.coordinates.y) + 0x9e3779b9ll + (seed << 6ll) + (seed >> 2ll);
            seed ^= hasher(4 * node_key.boundary_identifier.offset + node_key.boundary_identifier.side) + 0x9e3779b9ll + (seed << 6ll) + (seed >> 2ll);
            return seed;
        }
    };

    std::unordered_map<InternalNodeKey, InternalNodeIdx, InternalNodeKeyHasher> internal_node_key_to_idx(0, InternalNodeKeyHasher{base_length});
    auto get_internal_node_idx = [&internal_node_key_to_idx, &all_internal_nodes](const InternalNodeKey &node_key) {
        InternalNodeIdx node_idx;
        if (internal_node_key_to_idx.find(node_key) == internal_node_key_to_idx.end()) {
            node_idx = internal_node_key_to_idx[node_key] = internal_node_key_to_idx.size();
            all_internal_nodes.push_back(node_key);
        }
        else {
            node_idx = internal_node_key_to_idx[node_key];
        }
        return node_idx;
    };

    // ------------------------------------------------------------
    // Boundary Node Types
    // ------------------------------------------------------------
    struct NodeKey { 
        GridKey grid_key;
        BoundaryIdentifier boundary_identifier; 
        auto operator<=>(const NodeKey &other) const = default;
    };
    using NodeIdx = int;
    using GridIdx = int;
    std::unordered_map<NodeIdx, std::unordered_map<NodeIdx, long long>> distances;
    std::vector<std::vector<NodeKey>> all_nodes((REQUIRED_DEPTH + 1) * input.rooms.size(),std::vector<NodeKey>{});
    auto grid_key_to_idx = [](const GridKey &grid_key) -> GridIdx { 
        return grid_key.room_id * (REQUIRED_DEPTH + 1) + grid_key.room_depth; 
    };
    struct NodeKeyHasher {
        const long long base_length;
        std::size_t operator()(const NodeKey& node_key) const noexcept {
            std::hash<long long> hasher;
            long long seed = 0;
            seed ^= hasher(node_key.grid_key.room_id * REQUIRED_DEPTH + node_key.grid_key.room_depth) + 0x9e3779b9ll + (seed << 6ll) + (seed >> 2ll);
            seed ^= hasher(4 * node_key.boundary_identifier.offset + node_key.boundary_identifier.side) + 0x9e3779b9ll + (seed << 6ll) + (seed >> 2ll);
            return seed;
        }
    };

    std::unordered_map<NodeKey, NodeIdx, NodeKeyHasher> node_key_to_idx(0, NodeKeyHasher{base_length});
    auto get_node_idx = [&node_key_to_idx, &all_nodes, &grid_key_to_idx](const NodeKey &node_key) {
        InternalNodeIdx node_idx;
        if (node_key_to_idx.find(node_key) == node_key_to_idx.end()) {
            node_idx = node_key_to_idx[node_key] = node_key_to_idx.size();
            all_nodes[grid_key_to_idx(node_key.grid_key)].push_back(node_key);
        }
        else {
            node_idx = node_key_to_idx[node_key];
        }
        return node_idx;
    };

    // Could be optimized to know the relevant nodes in advance
    auto construct_boundary_distances_from_internal = [
        &all_internal_nodes, 
        &internal_distances, 
        &distances, 
        &base_length, 
        &get_internal_node_idx, 
        &get_node_idx
    ](const GridKey &grid_key) {
        // relevant internal nodes and corresponding boundary nodes
        std::vector<std::tuple<InternalNodeKey, NodeKey>> internal_to_external;

        for (const auto &internal_node: all_internal_nodes) {
            const auto &[_, coordinates, boundary_identifier] = internal_node;
            const auto &[row, column] = coordinates;
            const auto &[side, offset] = boundary_identifier;
            if (internal_node.grid_key == grid_key) {
                if (column == 0 && side == Side::WEST) {
                    internal_to_external.push_back({
                        internal_node,
                        {grid_key, {Side::WEST, base_length * row + offset}}
                    });
                }
                if (column == base_length - 1 && side == Side::EAST) {
                    internal_to_external.push_back({
                        internal_node,
                        {grid_key, {Side::EAST, base_length * row + offset}}
                    });
                }
                if (row == 0 && side == Side::NORTH) {
                    internal_to_external.push_back({
                        internal_node,
                        {grid_key, {Side::NORTH, base_length * column + offset}}
                    });
                }
                if (row == base_length - 1 && side == Side::SOUTH) {
                    internal_to_external.push_back({
                        internal_node,
                        {grid_key, {Side::SOUTH, base_length * column + offset}}
                    });
                }
            }
        }

        for (int idx_a = 0; idx_a < internal_to_external.size(); ++idx_a) {
            const auto &[internal_a, external_a] = internal_to_external[idx_a];
            int internal_idx_a = get_internal_node_idx(internal_a);
            
            for (int idx_b = 0; idx_b < internal_to_external.size(); ++idx_b) {
                if (idx_a == idx_b) continue;
                
                const auto &[internal_b, external_b] = internal_to_external[idx_b];
                int internal_idx_b = get_internal_node_idx(internal_b);
                if (
                    internal_distances.find(internal_idx_a) != internal_distances.end() &&
                    internal_distances[internal_idx_a].find(internal_idx_b) != internal_distances[internal_idx_a].end() 
                ) {
                    // important to avoid materializing external indices until we know they are not pruned
                    int external_idx_a = get_node_idx(external_a);
                    int external_idx_b = get_node_idx(external_b);
                    distances[external_idx_a][external_idx_b] = internal_distances[internal_idx_a][internal_idx_b];
                }
            }
        }
    };

    auto compute_internal_distances = [
        &base_length,
        &all_nodes,
        &grid_key_to_idx,
        &input,
        &internal_distances,
        &distances,
        &get_internal_node_idx,
        &get_node_idx,
        &node_key_to_idx,
        &all_sides,
        &side_diffs,
        &opposite_side,
        &invalid_coordinates
    ](const GridKey &grid_key) {
        const auto &[id, depth] = grid_key;
        std::vector<InternalNodeKey> starting_nodes;
        std::vector<std::tuple<Side, int, int>> sides_and_coordinates;
        sides_and_coordinates.reserve(4);
        for (int offset = 0; offset < base_length; ++offset) {
            
            sides_and_coordinates = {
                {Side::WEST, offset, 0},
                {Side::EAST, offset, base_length - 1},
                {Side::NORTH, 0, offset},
                {Side::SOUTH, base_length - 1, offset}
            };

            for (const auto &[target_side, x, y]: sides_and_coordinates) {
                int child_grid_idx = grid_key_to_idx({ input.rooms[id].recursive[x][y], depth - 1 });
                for (const auto &[_grid_key, boundary_identifier]: all_nodes[child_grid_idx]) {
                    if (boundary_identifier.side == target_side) {
                        starting_nodes.push_back({grid_key, {x, y}, boundary_identifier});
                    }
                }
            }
        }

        for (const auto &starting_node: starting_nodes) {
            std::priority_queue<
                std::tuple<long long, InternalNodeKey>, 
                std::vector<std::tuple<long long, InternalNodeKey>>, 
                std::greater<std::tuple<long long, InternalNodeKey>>
            > queue;
            queue.push({0, starting_node});

            InternalNodeIdx starting_node_idx = get_internal_node_idx(starting_node);
            internal_distances[starting_node_idx][starting_node_idx] = 0;
            while (!queue.empty()) {
                const auto [distance, internal_node] = queue.top();
                queue.pop();

                InternalNodeIdx internal_node_idx = get_internal_node_idx(internal_node);
                NodeIdx node_idx = get_node_idx({{input.rooms[id].recursive[internal_node.coordinates.x][internal_node.coordinates.y], depth - 1}, internal_node.boundary_identifier});
                GridIdx grid_idx = grid_key_to_idx({input.rooms[id].recursive[internal_node.coordinates.x][internal_node.coordinates.y], depth - 1});

                if (internal_distances[starting_node_idx][internal_node_idx] < distance) {
                    continue;
                }

                if (distances.find(node_idx) == distances.end()) {
                    assert(false);
                }

                for (const auto &neighbour_node: all_nodes[grid_idx]) {
                    if(neighbour_node.boundary_identifier == internal_node.boundary_identifier) continue;
                    InternalNodeKey neighbour_internal_node = {internal_node.grid_key, internal_node.coordinates, neighbour_node.boundary_identifier};
                    InternalNodeIdx neighbour_internal_idx = get_internal_node_idx(neighbour_internal_node);
                    NodeIdx neighbour_idx = get_node_idx(neighbour_node);

                    if (distances[node_idx].find(neighbour_idx) == distances[node_idx].end()) continue;

                    if (
                        internal_distances[starting_node_idx].find(neighbour_internal_idx) == internal_distances[starting_node_idx].end() ||
                        internal_distances[starting_node_idx][neighbour_internal_idx] > distance + distances[node_idx][neighbour_idx]
                    ) {
                        long long new_distance = distance + distances[node_idx][neighbour_idx];
                        internal_distances[starting_node_idx][neighbour_internal_idx] = new_distance;
                        queue.push({new_distance, neighbour_internal_node});
                    }
                }

                for (auto side: all_sides) {
                    const auto &[dx, dy] = side_diffs(side);
                    Side opposite = opposite_side(side);

                    if (internal_node.boundary_identifier.side == side) {
                        if (invalid_coordinates(internal_node.coordinates.x + dx, internal_node.coordinates.y + dy)) continue;
                        GridKey neighbour_grid_key = { input.rooms[id].recursive[internal_node.coordinates.x + dx][internal_node.coordinates.y + dy], depth - 1 };
                        InternalNodeKey neighbour_internal_node = {
                            internal_node.grid_key, 
                            {internal_node.coordinates.x + dx, internal_node.coordinates.y + dy}, 
                            {opposite, internal_node.boundary_identifier.offset}
                        };
                        NodeKey neighbour_node = {neighbour_grid_key, {opposite, internal_node.boundary_identifier.offset}};
                        if (node_key_to_idx.find(neighbour_node) != node_key_to_idx.end()) {
                            InternalNodeIdx neighbour_internal_idx = get_internal_node_idx(neighbour_internal_node);
                            long long new_distance = distance + 1;
                            if (
                                internal_distances[starting_node_idx].find(neighbour_internal_idx) == internal_distances[starting_node_idx].end() ||
                                internal_distances[starting_node_idx][neighbour_internal_idx] > new_distance
                            ) {
                                internal_distances[starting_node_idx][neighbour_internal_idx] = new_distance;
                                queue.push({new_distance, neighbour_internal_node});
                            }
                        }
                    }
                }
            }
        }
    };


    auto compute_mundane_distances = [
        &base_length,
        &all_nodes,
        &grid_key_to_idx,
        &input,
        &distances,
        &get_internal_node_idx,
        &get_node_idx,
        &node_key_to_idx
    ](const RoomID id) {
        const GridKey grid_key = {id, 0};

        std::vector<std::tuple<NodeKey, Coordinates>> starting_nodes;
        for (int offset = 0; offset < base_length - 1; ++offset) {
            if (input.rooms[id].mundane[offset][0] == Cell::EMPTY) starting_nodes.push_back({{grid_key, {Side::WEST, offset}}, {offset, 0}});
            if (input.rooms[id].mundane[offset][base_length - 1] == Cell::EMPTY) starting_nodes.push_back({{grid_key, {Side::EAST, offset}}, {offset, (int)base_length - 1}});
            if (input.rooms[id].mundane[0][offset] == Cell::EMPTY) starting_nodes.push_back({{grid_key, {Side::NORTH, offset}}, {0, offset}});
            if (input.rooms[id].mundane[base_length - 1][offset] == Cell::EMPTY) starting_nodes.push_back({{grid_key, {Side::SOUTH, offset}}, {(int)base_length - 1, offset}});
        }

        std::vector<std::vector<int>> basic_distance_matrix;
        std::vector<Coordinates> neighbour_diffs = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
        for (const auto &[node, coords]: starting_nodes) {
            std::vector<int> basic_distances(base_length * base_length, -1);
            basic_distances[coords.x * base_length + coords.y] = 0;
            std::queue<Coordinates> queue;
            queue.push(coords);
            while(!queue.empty()) {
                const auto [x, y] = queue.front();
                queue.pop();

                for (const auto &[dx, dy]: neighbour_diffs) {
                    int new_x = x + dx;
                    int new_y = y + dy;
                    if (new_x < 0 || new_x >= base_length || new_y < 0 || new_y >= base_length) continue;
                    if (input.rooms[id].mundane[new_x][new_y] == Cell::BLOCKED) continue;
                    if (basic_distances[new_x * base_length + new_y] == -1) {
                        basic_distances[new_x * base_length + new_y] = basic_distances[x * base_length + y] + 1;
                        queue.push({new_x, new_y});
                    }
                }
            }

            basic_distance_matrix.push_back(basic_distances);
        }

        for (int idx_a = 0; idx_a < starting_nodes.size(); ++idx_a) {
            const auto &[node_a, coords_a] = starting_nodes[idx_a];
            for (int idx_b = 0; idx_b < starting_nodes.size(); ++idx_b) {
                if (idx_b == idx_a) continue;
                const auto &[node_b, coords_b] = starting_nodes[idx_b];
                if (basic_distance_matrix[idx_a][coords_b.x * base_length + coords_b.y] == -1) continue;
                NodeIdx node_idx_a = get_node_idx(node_a);
                NodeIdx node_idx_b = get_node_idx(node_b);
                distances[node_idx_a][node_idx_b] = basic_distance_matrix[idx_a][coords_b.x * base_length + coords_b.y];
            }
        }
    };

    for (int id = 0; id < input.rooms.size(); ++id) {
        compute_mundane_distances(id);
    }

    for (int depth = 1; depth <= REQUIRED_DEPTH; ++depth) {
        for (int id = 0; id < input.rooms.size(); ++id) {
            log(LogLevel::INFO, "Depth " + std::to_string(depth) + ", Room ID " + std::to_string(id) + ": computing internal distances...");
            compute_internal_distances({id, depth});

            log(LogLevel::INFO, "Depth " + std::to_string(depth) + ", Room ID " + std::to_string(id) + ": computing boundary distances...");
            construct_boundary_distances_from_internal({id, depth});
        }
    }


    long long result = -1;
    GridKey target_grid = {input.room_name_to_id.at(STARTING_ROOM_NAME), REQUIRED_DEPTH};
    GridIdx target_grid_idx = grid_key_to_idx(target_grid);
    for (const auto &node_a: all_nodes[target_grid_idx]){
        if (node_a.boundary_identifier.side != Side::WEST) continue;
        NodeIdx node_idx_a = get_node_idx(node_a);
        if (distances.find(node_idx_a) == distances.end()) continue;
        
        for (const auto &node_b: all_nodes[target_grid_idx]){
            if (node_b.boundary_identifier.side != Side::EAST) continue;
            NodeIdx node_idx_b = get_node_idx(node_b);
            if (distances[node_idx_a].find(node_idx_b) == distances[node_idx_a].end()) continue;
            long long candidate_distance = distances[node_idx_a][node_idx_b];
            if (result == -1 || result > candidate_distance) {
                result = candidate_distance;
            }
        }
    }

    return {
        .distance = result
    };
}

PuzzleOutput solve_puzzle_part2(const PuzzleInput &input) {
    // edit here...
    return {
        .distance = 42 // Part 2 is free :)
    };
}

void save_puzzle_output(const PuzzleOutput &output, const std::string &path) {
    std::ofstream file(path);

    // edit here...
    file << output.distance << std::endl;
}