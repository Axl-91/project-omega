#pragma once

#include "Level.hpp"
#include "RoomCoord.hpp"
#include <map>
#include <string>

/**
 * @brief Everything loaded from a level file: the rooms by
 * position and the room where the player starts.
 */
struct World {
    std::map<RoomCoord, Level> rooms;
    RoomCoord start;
};

namespace LevelLoader {
    World LoadWorld(const std::string &path);
}
