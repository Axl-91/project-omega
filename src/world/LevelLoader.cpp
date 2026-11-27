#include "Config.hpp"
#include "world/LevelLoader.hpp"
#include <array>
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <vector>

namespace LevelLoader {
    /**
     * @brief Loads all rooms from a level file in JSON
     * format.
     *
     * @param path Path to the JSON file, relative to the
     * executable's working directory.
     *
     * @return The loaded rooms, in the same order they
     * appear in the file.
     *
     * @throws std::runtime_error if the file doesn't exist,
     * is malformed, or is missing the expected "rooms"
     * field, or if a room is missing its "tiles" or
     * "spawn" field.
     */
    std::vector<Level> LoadRooms(const std::string &path) {
        std::ifstream file(path);
        if (!file.is_open()) {
            throw std::runtime_error("Can't open file: " +
                                     path);
        }

        nlohmann::json data;
        file >> data;

        if (!data.contains("rooms")) {
            throw std::runtime_error(
                "Rooms Error: There's no room key" + path);
        }
        if (!data.at("rooms").is_array()) {
            throw std::runtime_error(
                "Rooms Error: Room is not an array" + path);
        }

        std::vector<Level> rooms;
        try {
            for (const auto &roomJson : data.at("rooms")) {
                auto tileData =
                    roomJson.at("tiles")
                        .get<std::vector<
                            std::vector<int>>>();

                // "spawn" is [col, row] in tile
                // coordinates, converted here to pixels.
                auto spawnTile =
                    roomJson.at("spawn")
                        .get<std::array<int, 2>>();

                Vector2 spawnPoint = {
                    (spawnTile[0] + 0.5f) *
                        Config::TILE_SIZE,
                    (float)((spawnTile[1] + 1) *
                            Config::TILE_SIZE)};

                rooms.emplace_back(tileData, spawnPoint);
            }
        } catch (const nlohmann::json::exception &e) {
            throw std::runtime_error(
                "Rooms Error: Invalid room in " + path +
                ": " + e.what());
        }

        if (rooms.empty()) {
            throw std::runtime_error(
                "Rooms Error: There are no rooms: " + path);
        }
        return rooms;
    }

} // namespace LevelLoader
