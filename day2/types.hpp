#pragma once

#include <string>
#include <cstdint>
#include <vector>
#include <cassert>

struct PuzzleInput {
    // edit here...
    std::string program;
};

struct PuzzleOutput {
    // edit here...
    uint64_t distance;
};

enum class Waypoint { R, O, Y, G, B, V };

inline Waypoint waypoint_from_char(char c) {
    if (c == 'r') return Waypoint::R;
    if (c == 'o') return Waypoint::O;
    if (c == 'y') return Waypoint::Y;
    if (c == 'g') return Waypoint::G;
    if (c == 'b') return Waypoint::B;
    if (c == 'v') return Waypoint::V;
    assert(false);
    return Waypoint::R;
}

inline int waypoint_offset(Waypoint w) {
    if (w == Waypoint::R) return 0;
    if (w == Waypoint::O) return 1;
    if (w == Waypoint::Y) return 2;
    if (w == Waypoint::G) return 3;
    if (w == Waypoint::B) return 4;
    /* if (w == Waypoint::V) */ return 5;
}

const std::vector<Waypoint> waypoints_ordered = {
    Waypoint::R,
    Waypoint::O,
    Waypoint::Y,
    Waypoint::G,
    Waypoint::B,
    Waypoint::V,
};