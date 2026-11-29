#pragma once

namespace Config {
    // Virtual Screen representation
    // for the logic of the game
    constexpr int VIRTUAL_WIDTH = 320;
    constexpr int VIRTUAL_HEIGHT = 240;

    // Size for the window screen
    // that will be displayed
    constexpr int WINDOW_WIDTH = 1024;
    constexpr int WINDOW_HEIGHT = 768;

    constexpr int FPS = 60;

    static const int TILE_SIZE = 16;
    static const char *INIT_LEVEL =
        "assets/levels/level1.json";

    constexpr float PLAYER_SPEED = 150.0f;
    constexpr float PLAYER_WIDTH = 16.0f;
    constexpr float PLAYER_HEIGHT = 22.0f;

    // total seconds of the death effect
    constexpr float DEATH_DURATION = 0.3f;
} // namespace Config
