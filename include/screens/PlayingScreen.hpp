#pragma once

#include "app/GameScreen.hpp"
#include "entities/Player.hpp"
#include "world/RoomManager.hpp"
#include <cstddef>

class PlayingScreen : public GameScreen {
  public:
    explicit PlayingScreen(std::size_t levelIndex = 0);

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
