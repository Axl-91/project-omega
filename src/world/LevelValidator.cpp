#include "Config.hpp"
#include "world/LevelValidator.hpp"
#include "world/TileType.hpp"
#include <stdexcept>

namespace LevelValidator {
    namespace {

        constexpr int EXPECTED_COLS =
            Config::VIRTUAL_WIDTH / Config::TILE_SIZE;
        constexpr int EXPECTED_ROWS =
            Config::VIRTUAL_HEIGHT / Config::TILE_SIZE;

        static_assert(
            Config::VIRTUAL_WIDTH % Config::TILE_SIZE ==
                    0 &&
                Config::VIRTUAL_HEIGHT %
                        Config::TILE_SIZE ==
                    0,
            "The virtual resolution must be a multiple of "
            "Config::TILE_SIZE");

        enum class Side { Left, Right, Top, Bottom };

        // The room touching the given border. Room
        // coordinates grow upwards, so the room above (Top)
        // is at y + 1.
        RoomCoord Neighbor(RoomCoord coord, Side side) {
            switch (side) {
            case Side::Left:
                return {coord.x - 1, coord.y};
            case Side::Right:
                return {coord.x + 1, coord.y};
            case Side::Top:
                return {coord.x, coord.y + 1};
            case Side::Bottom:
                return {coord.x, coord.y - 1};
            }
            return coord; // unreachable
        }

        Side Opposite(Side side) {
            switch (side) {
            case Side::Left:
                return Side::Right;
            case Side::Right:
                return Side::Left;
            case Side::Top:
                return Side::Bottom;
            case Side::Bottom:
                return Side::Top;
            }
            return side; // unreachable
        }

        // Tiles along a border: one per row for left/right,
        // one per column for top/bottom.
        int BorderLength(Side side) {
            return (side == Side::Left ||
                    side == Side::Right)
                       ? EXPECTED_ROWS
                       : EXPECTED_COLS;
        }

        // The i-th tile along a border, counting from the
        // top (left/right borders) or from the left
        // (top/bottom borders).
        int BorderTile(const Grid &grid, Side side, int i) {
            switch (side) {
            case Side::Left:
                return grid[i][0];
            case Side::Right:
                return grid[i][EXPECTED_COLS - 1];
            case Side::Top:
                return grid[0][i];
            case Side::Bottom:
                return grid[EXPECTED_ROWS - 1][i];
            }
            return (int)TileType::Solid; // unreachable
        }

        bool IsOpen(int tile) {
            return (tile != (int)TileType::Solid) &&
                   (tile != (int)TileType::Hazard);
        }

        const char *SideName(Side side) {
            switch (side) {
            case Side::Left:
                return "left";
            case Side::Right:
                return "right";
            case Side::Top:
                return "top";
            case Side::Bottom:
                return "bottom";
            }
            return "";
        }

        const char *IndexName(Side side) {
            return (side == Side::Left ||
                    side == Side::Right)
                       ? "row index "
                       : "column index ";
        }

        std::string CoordText(RoomCoord coord) {
            return "[" + std::to_string(coord.x) + ", " +
                   std::to_string(coord.y) + "]";
        }

    } // namespace

    void ValidateGrid(const Grid &tiles, size_t roomIndex,
                      const std::string &path) {
        if ((int)tiles.size() != EXPECTED_ROWS) {
            throw std::runtime_error(
                "Rooms Error: Room index " +
                std::to_string(roomIndex) + " has " +
                std::to_string(tiles.size()) +
                " rows, expected " +
                std::to_string(EXPECTED_ROWS) +
                " (VIRTUAL_HEIGHT / TILE_SIZE) in " + path);
        }
        for (size_t row = 0; row < tiles.size(); row++) {
            if ((int)tiles[row].size() != EXPECTED_COLS) {
                throw std::runtime_error(
                    "Rooms Error: Room index " +
                    std::to_string(roomIndex) +
                    ", row index " + std::to_string(row) +
                    " has " +
                    std::to_string(tiles[row].size()) +
                    " columns, expected " +
                    std::to_string(EXPECTED_COLS) +
                    " (VIRTUAL_WIDTH / TILE_SIZE) in " +
                    path);
            }
        }
    }

    void ValidateConnections(
        const std::map<RoomCoord, Grid> &grids,
        const std::string &path) {
        for (const auto &[coord, grid] : grids) {
            for (Side side : {Side::Left, Side::Right,
                              Side::Top, Side::Bottom}) {
                RoomCoord neighborCoord =
                    Neighbor(coord, side);
                auto neighbor = grids.find(neighborCoord);

                for (int i = 0; i < BorderLength(side);
                     i++) {
                    bool open =
                        IsOpen(BorderTile(grid, side, i));

                    if (neighbor == grids.end()) {
                        // Nothing beyond this border. The
                        // bottom is exempt: an opening
                        // there is a pit.
                        if (open && side != Side::Bottom) {
                            throw std::runtime_error(
                                "Rooms Error: Room " +
                                CoordText(coord) +
                                " has an opening on its " +
                                SideName(side) +
                                " border at " +
                                IndexName(side) +
                                std::to_string(i) +
                                " but there is no room "
                                "at " +
                                CoordText(neighborCoord) +
                                " in " + path);
                        }
                    } else if (open !=
                               IsOpen(BorderTile(
                                   neighbor->second,
                                   Opposite(side), i))) {
                        throw std::runtime_error(
                            "Rooms Error: Rooms " +
                            CoordText(coord) + " and " +
                            CoordText(neighborCoord) +
                            " don't line up on their "
                            "shared border at " +
                            IndexName(side) +
                            std::to_string(i) +
                            ": one has an opening and the "
                            "other a wall "
                            "in " +
                            path);
                    }
                }
            }
        }
    }

} // namespace LevelValidator
