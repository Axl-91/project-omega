#pragma once

#include "world/RoomCoord.hpp"
#include <map>
#include <string>
#include <vector>

/**
 * Checks on the raw data of a level file. They run while
 * the file is being loaded, so a bad level fails with a
 * clear message instead of misbehaving in game.
 */
namespace LevelValidator {

    /** The tiles of a room, indexed as grid[row][col]. */
    using Grid = std::vector<std::vector<int>>;

    /**
     * @brief Throws if a room's grid doesn't fill the
     * virtual resolution exactly.
     *
     * A mismatch doesn't crash anything, it just draws the
     * room too big or too small and breaks the room
     * transitions, so it's better to fail loudly here.
     *
     * @param tiles The room's grid.
     * @param roomIndex Position of the room in the file,
     * only used in the error message.
     * @param path Level file, only used in the error
     * message.
     *
     * @throws std::runtime_error if the grid has the wrong
     * number of rows or any row has the wrong number of
     * columns.
     */
    void ValidateGrid(const Grid &tiles, size_t roomIndex,
                      const std::string &path);

    /**
     * @brief Throws if the openings between rooms don't
     * make sense.
     *
     * Two neighboring rooms must have the same openings on
     * their shared border, otherwise the player would cross
     * into a wall. A border with an opening but no room
     * behind it is also an error, except the bottom one:
     * there it is a pit, and falling out of the room is a
     * death.
     *
     * A tile counts as an opening when it is not solid.
     * Corner tiles belong to both borders they touch.
     *
     * @param grids Every room's grid, by position. Each
     * grid must already have passed ValidateGrid().
     * @param path Level file, only used in the error
     * message.
     *
     * @throws std::runtime_error on the first misaligned or
     * dangling opening.
     */
    void ValidateConnections(
        const std::map<RoomCoord, Grid> &grids,
        const std::string &path);

} // namespace LevelValidator
