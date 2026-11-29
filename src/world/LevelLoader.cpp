#include "Config.hpp"
#include "world/LevelLoader.hpp"
#include "world/LevelValidator.hpp"
#include <array>
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace LevelLoader {

    /**
     * @brief Loads all rooms from a level file in JSON
     * format.
     *
     * @param path Path to the JSON file, relative to the
     * executable's working directory.
     *
     * @return The rooms by position, and the position of
     * the room where the player starts.
     *
     * @throws std::runtime_error if the file doesn't exist,
     * is malformed, or is missing the expected "rooms" or
     * "start" fields; if a room is missing its "pos",
     * "tiles" or "spawn"; if two rooms share a position; if
     * a room's grid doesn't match the virtual resolution;
     * if the openings between neighboring rooms don't line
     * up; or if "start" doesn't point to an existing room.
     */
    World LoadWorld(const std::string &path) {
        std::ifstream file(path);
        if (!file.is_open()) {
            throw std::runtime_error("Can't open file: " +
                                     path);
        }

        nlohmann::json data;
        file >> data;

        if (!data.contains("rooms")) {
            throw std::runtime_error(
                "Rooms Error: There's no room key: " +
                path);
        }
        if (!data.at("rooms").is_array()) {
            throw std::runtime_error(
                "Rooms Error: Room is not an array: " +
                path);
        }
        if (!data.contains("start")) {
            throw std::runtime_error(
                "Rooms Error: There's no start key: " +
                path);
        }

        World world;
        std::map<RoomCoord, LevelValidator::Grid> grids;
        try {
            auto start =
                data.at("start").get<std::array<int, 2>>();
            world.start = {start[0], start[1]};

            for (const auto &roomJson : data.at("rooms")) {
                auto pos = roomJson.at("pos")
                               .get<std::array<int, 2>>();
                RoomCoord coord = {pos[0], pos[1]};

                auto tileData =
                    roomJson.at("tiles")
                        .get<LevelValidator::Grid>();
                LevelValidator::ValidateGrid(
                    tileData, world.rooms.size(), path);

                auto spawnTile =
                    roomJson.at("spawn")
                        .get<std::array<int, 2>>();
                Vector2 spawnPoint = {
                    (spawnTile[0] + 0.5f) *
                        Config::TILE_SIZE,
                    (float)((spawnTile[1] + 1) *
                            Config::TILE_SIZE)};

                bool inserted =
                    world.rooms
                        .emplace(coord, Level(tileData,
                                              spawnPoint))
                        .second;
                if (!inserted) {
                    throw std::runtime_error(
                        "Rooms Error: There are two rooms "
                        "at position [" +
                        std::to_string(coord.x) + ", " +
                        std::to_string(coord.y) + "] in " +
                        path);
                }
                grids.emplace(coord, std::move(tileData));
            }
        } catch (const nlohmann::json::exception &e) {
            throw std::runtime_error(
                "Rooms Error: Invalid level data in " +
                path + ": " + e.what());
        }

        if (world.rooms.empty()) {
            throw std::runtime_error(
                "Rooms Error: There are no rooms: " + path);
        }
        if (world.rooms.find(world.start) ==
            world.rooms.end()) {
            throw std::runtime_error(
                "Rooms Error: The start position [" +
                std::to_string(world.start.x) + ", " +
                std::to_string(world.start.y) +
                "] has no room in " + path);
        }
        LevelValidator::ValidateConnections(grids, path);
        return world;
    }

} // namespace LevelLoader
