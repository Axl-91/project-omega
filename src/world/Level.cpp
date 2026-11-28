#include "Config.hpp"
#include "world/Level.hpp"

Level::Level(const std::vector<std::vector<int>> &tileData,
             Vector2 spawnPoint)
    : tiles(tileData), spawnPoint(spawnPoint) {}

void Level::Draw() const {
    for (int row = 0; row < (int)tiles.size(); row++) {
        for (int col = 0; col < (int)tiles[row].size();
             col++) {
            int tile = tiles[row][col];

            Color color;
            if (tile == (int)TileType::Solid) {
                color = DARKGRAY;
            } else if (tile == (int)TileType::Hazard) {
                color = RED;
            } else if (tile == (int)TileType::Goal) {
                color = GREEN;
            } else {
                // empty (or unknown) tile, nothing to draw
                continue;
            }

            DrawRectangle(col * Config::TILE_SIZE,
                          row * Config::TILE_SIZE,
                          Config::TILE_SIZE,
                          Config::TILE_SIZE, color);
        }
    }
}

std::vector<Rectangle> Level::GetSolidTiles() const {
    return GetTileRects(TileType::Solid);
}

std::vector<Rectangle> Level::GetHazardTiles() const {
    return GetTileRects(TileType::Hazard);
}

std::vector<Rectangle> Level::GetGoalTiles() const {
    return GetTileRects(TileType::Goal);
}

std::vector<Rectangle>
Level::GetTileRects(TileType type) const {
    std::vector<Rectangle> rects;

    for (int row = 0; row < (int)tiles.size(); row++) {
        for (int col = 0; col < (int)tiles[row].size();
             col++) {
            if (tiles[row][col] == (int)type) {
                rects.push_back(
                    {(float)(col * Config::TILE_SIZE),
                     (float)(row * Config::TILE_SIZE),
                     (float)Config::TILE_SIZE,
                     (float)Config::TILE_SIZE});
            }
        }
    }

    return rects;
}
