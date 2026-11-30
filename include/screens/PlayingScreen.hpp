#pragma once

#include "app/GameScreen.hpp"
#include "entities/Player.hpp"
#include "world/RoomManager.hpp"
#include <cstddef>

class PlayingScreen : public GameScreen {
  public:
    explicit PlayingScreen(std::size_t levelIndex = 0);

    /**
     * @brief Creates the screen that plays the level at
     * `levelIndex` of the settings' level list, or an
     * ErrorScreen if that level can't be loaded.
     *
     * Use this instead of constructing a PlayingScreen
     * directly: loading a level can fail, and the failure
     * should end up on screen instead of crashing the game.
     */
    static std::unique_ptr<GameScreen>
    Create(std::size_t levelIndex);

    ScreenResult Update(float deltaTime) override;
    void Draw() const override;

  private:
    RoomManager roomManager;
    Player player;
    std::size_t levelIndex;

    /**
     * @brief Advances the death effect, respawning the
     * player at its darkest point.
     */
    void UpdateDeathEffect(float deltaTime);

    bool IsDying() const { return deathTimer > 0.0f; }

    float deathTimer = 0.0f;
    bool respawned = false;
};
