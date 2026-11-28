#pragma once

#include "app/GameScreen.hpp"
#include <string>
#include <vector>

/**
 * @brief Shows an error message and goes back to the main
 * menu on ENTER.
 */
class ErrorScreen : public GameScreen {
  public:
    /**
     * @brief Builds the screen, word-wrapping `message` to
     * fit the virtual resolution.
     *
     * @param message Text to display.
     *
     * @note Must be created after InitWindow(), since
     * wrapping measures text with the default font.
     */
    explicit ErrorScreen(const std::string &message);

    ScreenResult Update(float deltaTime) override;
    void Draw() const override;

  private:
    int fontSize;
    std::vector<std::string> lines;
};
