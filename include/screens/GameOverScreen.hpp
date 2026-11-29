#pragma once

#include "app/GameScreen.hpp"

class GameOverScreen : public GameScreen {
  public:
    ScreenResult Update(float deltaTime) override;
    void Draw() const override;

  private:
    // Seconds since the screen opened, drives every
    // animation.
    float time = 0.0f;
};
