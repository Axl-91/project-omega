#include "app/Settings.hpp"
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace Settings {
    namespace {

        Values current{};
        bool loaded = false;

        void RequirePositive(double value,
                             const std::string &name,
                             const std::string &path) {
            if (value <= 0) {
                throw std::runtime_error(
                    "Settings Error: '" + name +
                    "' must be greater than 0 in " + path);
            }
        }

        // Checks everything that parsing alone can't catch,
        // like a typo that turns gravity negative.
        void Validate(const Values &v,
                      const std::string &path) {
            RequirePositive(v.window.width, "window.width",
                            path);
            RequirePositive(v.window.height,
                            "window.height", path);
            RequirePositive(v.fps, "fps", path);
            RequirePositive(v.player.speed, "player.speed",
                            path);
            RequirePositive(v.player.width, "player.width",
                            path);
            RequirePositive(v.player.height,
                            "player.height", path);
            RequirePositive(v.deathDuration,
                            "deathDuration", path);
            RequirePositive(v.physics.gravity,
                            "physics.gravity", path);
            RequirePositive(v.physics.maxFallSpeed,
                            "physics.maxFallSpeed", path);
            RequirePositive(v.physics.jumpForce,
                            "physics.jumpForce", path);
            RequirePositive(v.physics.wallSlideSpeed,
                            "physics.wallSlideSpeed", path);

            if (v.physics.wallSlideSpeed >
                v.physics.maxFallSpeed) {
                throw std::runtime_error(
                    "Settings Error: "
                    "'physics.wallSlideSpeed' can't be "
                    "greater than 'physics.maxFallSpeed' "
                    "in " +
                    path);
            }

            if (v.physics.jumpCutMultiplier < 0 ||
                v.physics.jumpCutMultiplier > 1) {
                throw std::runtime_error(
                    "Settings Error: "
                    "'physics.jumpCutMultiplier' must be "
                    "between 0 and 1 in " +
                    path);
            }
            if (v.physics.coyoteTime < 0) {
                throw std::runtime_error(
                    "Settings Error: 'physics.coyoteTime' "
                    "can't be negative "
                    "in " +
                    path);
            }

            if (v.levels.empty()) {
                throw std::runtime_error(
                    "Settings Error: 'levels' has no "
                    "levels in " +
                    path);
            }
            for (const std::string &level : v.levels) {
                if (level.empty()) {
                    throw std::runtime_error(
                        "Settings Error: 'levels' has an "
                        "empty path in " +
                        path);
                }
            }
        }

    } // namespace

    void Load(const std::string &path) {
        std::ifstream file(path);
        if (!file.is_open()) {
            throw std::runtime_error("Can't open file: " +
                                     path);
        }

        Values values{};
        try {
            // The last argument lets the file have
            // comments.
            nlohmann::json data = nlohmann::json::parse(
                file, nullptr, true, true);

            const auto &window = data.at("window");
            values.window.width =
                window.at("width").get<int>();
            values.window.height =
                window.at("height").get<int>();

            values.fps = data.at("fps").get<int>();

            const auto &player = data.at("player");
            values.player.speed =
                player.at("speed").get<float>();
            values.player.width =
                player.at("width").get<float>();
            values.player.height =
                player.at("height").get<float>();

            values.deathDuration =
                data.at("deathDuration").get<float>();

            const auto &physics = data.at("physics");
            values.physics.gravity =
                physics.at("gravity").get<float>();
            values.physics.maxFallSpeed =
                physics.at("maxFallSpeed").get<float>();
            values.physics.jumpForce =
                physics.at("jumpForce").get<float>();
            values.physics.jumpCutMultiplier =
                physics.at("jumpCutMultiplier")
                    .get<float>();
            values.physics.coyoteTime =
                physics.at("coyoteTime").get<float>();
            values.physics.wallSlideSpeed =
                physics.at("wallSlideSpeed").get<float>();

            values.levels =
                data.at("levels")
                    .get<std::vector<std::string>>();
        } catch (const nlohmann::json::exception &e) {
            throw std::runtime_error(
                "Settings Error: Invalid settings in " +
                path + ": " + e.what());
        }

        Validate(values, path);

        current = std::move(values);
        loaded = true;
    }

    const Values &Get() {
        if (!loaded) {
            throw std::logic_error(
                "Settings::Get() called before "
                "Settings::Load()");
        }
        return current;
    }

} // namespace Settings
