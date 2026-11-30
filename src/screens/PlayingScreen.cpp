#include "Config.hpp"
#include "app/GameScreen.hpp"
#include "app/Settings.hpp"
#include "raylib.h"
#include "screens/ErrorScreen.hpp"
#include "screens/GameOverScreen.hpp"
#include "screens/MainMenuScreen.hpp"
#include "screens/PauseScreen.hpp"
#include "screens/PlayingScreen.hpp"
#include "world/RoomManager.hpp"
#include <cmath>
#include <cstddef>

namespace {
    const Settings::Values &settings() {
        return Settings::Get();
    }
} // namespace

static void DrawControlsHint() {
    const char *hintsStr =
        "Use A/D to move, SPACE to jump, P to pause";
    int hintsFontSize = GetFontDefault().baseSize;
    int titleWidth = MeasureText(hintsStr, hintsFontSize);

    int posX = (Config::VIRTUAL_WIDTH - titleWidth) / 2,
        posY = (Config::TILE_SIZE - hintsFontSize) / 2;

    DrawText(hintsStr, posX, posY, hintsFontSize, WHITE);
}

static bool
TouchesAny(const Rectangle &rect,
           const std::vector<Rectangle> &tiles) {
    for (const Rectangle &tile : tiles) {
        if (CheckCollisionRecs(rect, tile))
            return true;
    }
    return false;
}

PlayingScreen::PlayingScreen(std::size_t levelIndex)
    : levelIndex(levelIndex),
      roomManager(settings().levels.at(levelIndex)),
      player(roomManager.GetCurrentLevel().GetSpawnPoint(),
             settings().player.speed, MAROON) {
    player.Respawn(
        roomManager.GetCurrentLevel().GetSpawnPoint());
}

void PlayingScreen::UpdateDeathEffect(float deltaTime) {
    deathTimer -= deltaTime;

    // Respawn at the darkest point so the teleport is
    // hidden by the fade.
    if (!respawned &&
        deathTimer <= settings().deathDuration / 2.0f) {
        player.Respawn(
            roomManager.GetCurrentLevel().GetSpawnPoint());
        respawned = true;
    }

    if (deathTimer < 0.0f)
        deathTimer = 0.0f;
}

std::unique_ptr<GameScreen>
PlayingScreen::Create(std::size_t levelIndex) {
    try {
        return std::make_unique<PlayingScreen>(levelIndex);
    } catch (const std::exception &e) {
        TraceLog(LOG_ERROR, "Could not load level %zu: %s",
                 levelIndex + 1, e.what());
        return std::make_unique<ErrorScreen>(e.what());
    }
}

ScreenResult PlayingScreen::Update(float deltaTime) {
    if (IsDying()) {
        UpdateDeathEffect(deltaTime);
    } else {
        player.Update(deltaTime,
                      roomManager.GetCurrentLevel());
        roomManager.CheckRoomTransition(player);

        const Level &level = roomManager.GetCurrentLevel();

        // Goal is checked before hazards
        if (TouchesAny(player.GetBounds(),
                       level.GetGoalTiles())) {
            ScreenResult result;
            if (levelIndex + 1 < settings().levels.size()) {
                result.nextScreen =
                    PlayingScreen::Create(levelIndex + 1);
            } else {
                result.nextScreen =
                    std::make_unique<GameOverScreen>();
            }
            return result;
        }

        bool hitHazard = TouchesAny(player.GetBounds(),
                                    level.GetHazardTiles());
        bool fellOut =
            player.GetPosition().y > Config::VIRTUAL_HEIGHT;
        if (hitHazard || fellOut) {
            deathTimer = settings().deathDuration;
            respawned = false;
        }
    }

    if (IsKeyPressed(KEY_P)) {
        ScreenResult result;
        // On pause, we move our own state into a new
        // PlayingScreen instance so it survives after this
        // object is destroyed, PauseScreen takes ownership
        // of it and hands it back unchanged when unpausing
        auto movedSelf = std::make_unique<PlayingScreen>(
            std::move(*this));
        result.nextScreen = std::make_unique<PauseScreen>(
            std::move(movedSelf));
        return result;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        ScreenResult result;
        result.nextScreen =
            std::make_unique<MainMenuScreen>();
        return result;
    }

    return {};
}

void PlayingScreen::Draw() const {
    roomManager.GetCurrentLevel().Draw();
    player.Draw();
    DrawControlsHint();

    if (IsDying()) {
        // Progress goes 0 -> 1 over the effect; darkness
        // peaks at 0.5 and fades back out.
        float progress =
            1.0f - deathTimer / settings().deathDuration;
        float darkness =
            1.0f - fabsf(2.0f * progress - 1.0f);
        DrawRectangle(0, 0, Config::VIRTUAL_WIDTH,
                      Config::VIRTUAL_HEIGHT,
                      Fade(BLACK, darkness));
    }
}
