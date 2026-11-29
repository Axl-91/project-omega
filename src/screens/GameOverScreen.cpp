#include "screens/GameOverScreen.hpp"

#include <cmath>
#include <memory>

#include "Config.hpp"
#include "raylib.h"
#include "screens/MainMenuScreen.hpp"

namespace {
    constexpr int TITLE_SIZE = 40;
    constexpr int SUBTITLE_SIZE = 12;
    constexpr int HINT_SIZE = 12;
    constexpr int CONFETTI_COUNT = 28;

    const Color BACKGROUND = {20, 24, 48, 255};

    // Draws text horizontally centered on the virtual
    // screen.
    void DrawCentered(const char *text, int y, int fontSize,
                      Color color) {
        int width = MeasureText(text, fontSize);
        DrawText(text, (Config::VIRTUAL_WIDTH - width) / 2,
                 y, fontSize, color);
    }

    // Confetti is a pure function of time, so it needs no
    // state: each piece falls at its own speed and sways a
    // little.
    void DrawConfetti(float time) {
        const float width =
            static_cast<float>(Config::VIRTUAL_WIDTH);
        const float height =
            static_cast<float>(Config::VIRTUAL_HEIGHT);

        for (int i = 0; i < CONFETTI_COUNT; i++) {
            float x = std::fmod(i * 53.0f, width) +
                      std::sin(time * 2.0f + i) * 6.0f;
            float speed = 30.0f + (i % 5) * 10.0f;
            float y = std::fmod(time * speed + i * 37.0f,
                                height + 10.0f) -
                      10.0f;
            Color color = ColorFromHSV(
                std::fmod(i * 47.0f, 360.0f), 0.7f, 1.0f);
            DrawRectangle(static_cast<int>(x),
                          static_cast<int>(y), 4, 4, color);
        }
    }
} // namespace

ScreenResult GameOverScreen::Update(float deltaTime) {
    time += deltaTime;

    ScreenResult result;
    if (IsKeyPressed(KEY_ENTER)) {
        result.nextScreen =
            std::make_unique<MainMenuScreen>();
    }
    return result;
}

void GameOverScreen::Draw() const {
    ClearBackground(BACKGROUND);
    DrawConfetti(time);

    // Gentle bob and a golden shimmer on the title.
    int bob =
        static_cast<int>(std::sin(time * 3.0f) * 4.0f);
    float hue = 45.0f + std::sin(time * 2.0f) * 10.0f;
    Color gold = ColorFromHSV(hue, 0.85f, 1.0f);
    int titleY =
        Config::VIRTUAL_HEIGHT / 2 - TITLE_SIZE + bob;

    // Drop shadow first, then the title on top.
    DrawCentered("YOU WIN!", titleY + 2, TITLE_SIZE, BLACK);
    DrawCentered("YOU WIN!", titleY, TITLE_SIZE, gold);

    DrawCentered("You cleared all the levels",
                 Config::VIRTUAL_HEIGHT / 2 + 8,
                 SUBTITLE_SIZE, RAYWHITE);

    // Slow fade in and out for the prompt.
    float alpha =
        0.35f +
        0.65f * (0.5f + 0.5f * std::sin(time * 4.0f));
    DrawCentered("Press ENTER to return to the main menu",
                 Config::VIRTUAL_HEIGHT - HINT_SIZE - 12,
                 HINT_SIZE, Fade(RAYWHITE, alpha));
}
