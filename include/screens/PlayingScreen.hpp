#pragma once

#include "app/GameScreen.hpp"
#include "entities/Player.hpp"
#include "world/RoomManager.hpp"

class PlayingScreen : public GameScreen {
  public:
    PlayingScreen();

    ScreenResult Update(float deltaTime) override;
    void Draw() const override;

  private:
    RoomManager roomManager;
    Player player;

    /**
     * @brief Advances the death effect, respawning the
     * player at its darkest point.
     */
    void UpdateDeathEffect(float deltaTime);

    bool IsDying() const { return deathTimer > 0.0f; }

    float deathTimer = 0.0f;
    bool respawned = false;
};
