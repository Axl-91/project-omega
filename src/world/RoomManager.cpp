#include "Config.hpp"
#include "Physics.hpp"
#include "world/LevelLoader.hpp"
#include "world/RoomManager.hpp"

RoomManager::RoomManager(const std::string &levelPath)
    : world(LevelLoader::LoadWorld(levelPath)),
      currentRoom(world.start) {}

const Level &RoomManager::GetCurrentLevel() const {
    return world.rooms.at(currentRoom);
}

bool RoomManager::CheckRoomTransition(Player &player) {
    Rectangle bounds = player.GetBounds();
    RoomCoord next = currentRoom;
    Vector2 newPosition;

    // Find which border the player fully crossed. Room
    // coordinates grow upwards while pixels grow downwards,
    // so leaving through the top of the screen means going
    // to the room at y + 1. The player enters the next room
    // 1px inside the opposite border; SetPosition() leaves
    // velocity untouched, so a jump or a fall carries over.
    // The skin on horizontal moves keeps the player from
    // landing flush against the floor.
    if (bounds.x > Config::VIRTUAL_WIDTH) {
        next.x += 1;
        newPosition = {
            1.0f, bounds.y - Physics::COLLISION_EPSILON};
    } else if (bounds.x + bounds.width < 0) {
        next.x -= 1;
        newPosition = {
            Config::VIRTUAL_WIDTH - bounds.width - 1.0f,
            bounds.y - Physics::COLLISION_EPSILON};
    } else if (bounds.y + bounds.height < 0) {
        next.y += 1;
        newPosition = {bounds.x, Config::VIRTUAL_HEIGHT -
                                     bounds.height - 1.0f};
    } else if (bounds.y > Config::VIRTUAL_HEIGHT) {
        next.y -= 1;
        newPosition = {bounds.x, 1.0f};
    } else {
        return false;
    }

    // A border with no room behind it is not a transition.
    if (world.rooms.find(next) == world.rooms.end()) {
        return false;
    }

    currentRoom = next;
    player.SetPosition(newPosition);
    return true;
}
