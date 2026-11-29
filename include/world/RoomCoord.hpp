#pragma once

#include <tuple>

/**
 * @brief Position of a room in the world grid.
 *
 * `x` grows to the right and `y` grows upwards, with y = 0
 * being the main floor. This is the opposite of tile rows
 * and pixels, where y grows downwards, so any conversion
 * between the two should happen in one place.
 */
struct RoomCoord {
    int x = 0;
    int y = 0;

    bool operator==(const RoomCoord &other) const {
        return x == other.x && y == other.y;
    }

    // Lets RoomCoord be used as a std::map key.
    bool operator<(const RoomCoord &other) const {
        return std::tie(y, x) < std::tie(other.y, other.x);
    }
};
