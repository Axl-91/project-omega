#include "Config.hpp"
#include "world/LevelLoader.hpp"
#include <array>
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <vector>

namespace LevelLoader {
    namespace {

        constexpr int EXPECTED_COLS =
            Config::VIRTUAL_WIDTH / Config::TILE_SIZE;
        constexpr int EXPECTED_ROWS =
            Config::VIRTUAL_HEIGHT / Config::TILE_SIZE;

        static_assert(Config::VIRTUAL_WIDTH %
                                  Config::TILE_SIZE ==
                              0 &&
                          Config::VIRTUAL_HEIGHT %
                                  Config::TILE_SIZE ==
                              0,
                      "The virtual resolution must be a "
                      "multiple of Config::TILE_SIZE");

        /**
         * @brief Throws if a room's grid doesn't fill the
         * virtual resolution exactly.
         *
         * A mismatch doesn't crash anything, it just draws
         * the room too big or too small and breaks the room
         * transitions, so it's better to fail loudly here.
         */
        void ValidateGrid(
            const std::vector<std::vector<int>> &tiles,
            size_t roomIndex, const std::string &path) {
            if ((int)tiles.size() != EXPECTED_ROWS) {
                throw std::runtime_error(
                    "Rooms Error: Room index " +
                    std::to_string(roomIndex) + " has " +
                    std::to_string(tiles.size()) +
                    " rows, expected " +
                    std::to_string(EXPECTED_ROWS) +
                    " (VIRTUAL_HEIGHT / TILE_SIZE) in " +
                    path);
            }
            for (size_t row = 0; row < tiles.size();
                 row++) {
                if ((int)tiles[row].size() !=
                    EXPECTED_COLS) {
                    throw std::runtime_error(
                        "Rooms Error: Room index " +
                        std::to_string(roomIndex) +
                        ", row index " +
                        std::to_string(row) + " has " +
                        std::to_string(tiles[row].size()) +
                        " columns, expected " +
                        std::to_string(EXPECTED_COLS) +
                        " (VIRTUAL_WIDTH / TILE_SIZE) in " +
                        path);
                }
            }
        }

    } // namespace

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
     * "spawn" field or if a room's grid doesn't match the
     * virtual resolution.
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

                ValidateGrid(tileData, rooms.size(), path);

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
