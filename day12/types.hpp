#pragma once

#include <unordered_map>
#include <vector>


using RoomName = char;
using RoomID = int;

enum Cell {
    EMPTY,
    BLOCKED
};

struct Room {
    std::vector<std::vector<RoomID>> recursive;
    std::vector<std::vector<Cell>> mundane;
};

const char STARTING_ROOM_NAME = 'T';
const int REQUIRED_DEPTH = 9;

struct PuzzleInput {
    // edit here...
    
    std::unordered_map<RoomName, RoomID> room_name_to_id;
    
    // indexed by room id
    std::vector<Room> rooms;
};

struct PuzzleOutput {
    // edit here...
    long long distance;
};