#pragma once

#include "entities/Player.hpp"
#include "world/Level.hpp"
#include "world/LevelLoader.hpp"
#include "world/RoomCoord.hpp"
#include <string>

class RoomManager {
  public:
    explicit RoomManager(const std::string &levelPath);

    const Level &GetCurrentLevel() const;

    /**
     * @brief Checks whether the player fully left the
     * current room through any of its four borders and, if
     * there is a room beyond it, switches to that room.
     *
     * On a transition, repositions `player` just inside the
     * opposite border of the new room (side effect on the
     * argument), keeping its position along the border it
     * crossed.
     *
     * @return true if a room change happened this frame.
     */
    bool CheckRoomTransition(Player &player);

  private:
  private:
    World world;
    RoomCoord currentRoom;
};
