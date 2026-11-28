#pragma once

#include "TileType.hpp"
#include "raylib.h"
#include <vector>

class Level {
  public:
    /**
     * @brief Builds a room from a grid of tile IDs.
     *
     * @param tileData Grid of TileType values, indexed as
     * tileData[row][col].
     * @param spawnPoint Top-left position, in pixels, where
     * the player (re)appears in this room.
     */
    Level(const std::vector<std::vector<int>> &tileData,
          Vector2 spawnPoint);

    void Draw() const;
    std::vector<Rectangle> GetSolidTiles() const;
    std::vector<Rectangle> GetHazardTiles() const;
    std::vector<Rectangle> GetGoalTiles() const;

    /** @brief Top-left position, in pixels, where the
     * player (re)spawns. */
    Vector2 GetSpawnPoint() const { return spawnPoint; }

  private:
    std::vector<Rectangle>
    GetTileRects(TileType type) const;

    std::vector<std::vector<int>> tiles;
    Vector2 spawnPoint;
};
