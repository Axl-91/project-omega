#include "Config.hpp"
#include "app/GameScreen.hpp"
#include "raylib.h"
#include "screens/MainMenuScreen.hpp"
#include "screens/PauseScreen.hpp"
#include "screens/PlayingScreen.hpp"
#include "world/RoomManager.hpp"
#include <cmath>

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

// TODO: We need another way to read our first level
// TODO: startingPosition should come from the level
PlayingScreen::PlayingScreen()
    : roomManager("assets/levels/level1.json"),
      player(roomManager.GetCurrentLevel().GetSpawnPoint(),
             Config::PLAYER_SPEED, MAROON) {
    player.Respawn(
        roomManager.GetCurrentLevel().GetSpawnPoint());
}

void PlayingScreen::UpdateDeathEffect(float deltaTime) {
    deathTimer -= deltaTime;

    // Respawn at the darkest point so the teleport is
    // hidden by the fade.
    if (!respawned &&
        deathTimer <= Config::DEATH_DURATION / 2.0f) {
        player.Respawn(
            roomManager.GetCurrentLevel().GetSpawnPoint());
        respawned = true;
    }

    if (deathTimer < 0.0f)
        deathTimer = 0.0f;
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
            result.nextScreen =
                std::make_unique<MainMenuScreen>();
            return result;
        }

        bool hitHazard = TouchesAny(player.GetBounds(),
                                    level.GetHazardTiles());
        bool fellOut =
            player.GetPosition().y > Config::VIRTUAL_HEIGHT;
        if (hitHazard || fellOut) {
            deathTimer = Config::DEATH_DURATION;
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
            1.0f - deathTimer / Config::DEATH_DURATION;
        float darkness =
            1.0f - fabsf(2.0f * progress - 1.0f);
        DrawRectangle(0, 0, Config::VIRTUAL_WIDTH,
                      Config::VIRTUAL_HEIGHT,
                      Fade(BLACK, darkness));
    }
}
