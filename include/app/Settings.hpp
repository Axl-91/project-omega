#pragma once

#include <string>
#include <vector>

/**
 * Game settings that can be tuned without recompiling, read
 * once from a JSON file at startup. Values tied to the
 * shape of the levels (the virtual resolution and the tile
 * size) are not here: they live in Config.hpp.
 */
namespace Settings {

    struct Values {
        struct {
            /// Window size when not in fullscreen, in
            /// pixels.
            int width;
            int height;
        } window;

        int fps;

        struct {
            /// Horizontal speed, in pixels per second.
            float speed;
            /// Hitbox size, in pixels.
            float width;
            float height;
        } player;

        /// Total seconds of the death effect.
        float deathDuration;

        struct {
            /// In pixels per second squared.
            float gravity;
            /// In pixels per second.
            float maxFallSpeed;
            /// Initial upward speed, in pixels per second.
            float jumpForce;
            /// Share of the rising speed kept when SPACE is
            /// released early, from 0 to 1.
            float jumpCutMultiplier;
            /// Seconds the player can still jump after
            /// leaving the ground.
            float coyoteTime;
            /// Fastest fall while sliding down a wall, in
            /// pixels per second. Can't be above
            /// maxFallSpeed.
            float wallSlideSpeed;
        } physics;

        /// Level files, played in this order.
        std::vector<std::string> levels;
    };

    /**
     * @brief Reads the settings file and makes its values
     * available through Get().
     *
     * Comments (// and block comments) are allowed in the
     * file. If loading fails, the previously loaded
     * settings, if any, are left untouched.
     *
     * @param path Path to the JSON file, relative to the
     * executable's working directory.
     *
     * @throws std::runtime_error if the file doesn't exist,
     * is malformed, is missing a field or has a field of
     * the wrong type; if a value is out of range (for
     * example a non-positive window size or FPS); or if the
     * level list is empty.
     */
    void Load(const std::string &path);

    /**
     * @brief The loaded settings.
     *
     * @throws std::logic_error if Load() hasn't succeeded
     * yet.
     */
    const Values &Get();

} // namespace Settings
