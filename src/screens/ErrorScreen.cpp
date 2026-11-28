#include "Config.hpp"
#include "raylib.h"
#include "screens/ErrorScreen.hpp"
#include "screens/MainMenuScreen.hpp"
#include <sstream>

namespace {

    constexpr int MARGIN = 12;

    /**
     * @brief Splits `text` into lines no wider than
     * `maxWidth` pixels.
     *
     * Words are kept whole when possible; a word wider than
     * a full line (a long file path, for instance) is
     * broken by characters instead of overflowing.
     */
    std::vector<std::string>
    WrapText(const std::string &text, int maxWidth,
             int fontSize) {
        std::vector<std::string> lines;
        std::string line;
        std::istringstream words(text);
        std::string word;

        while (words >> word) {
            while (MeasureText(word.c_str(), fontSize) >
                   maxWidth) {
                size_t fit = word.size();
                while (
                    fit > 1 &&
                    MeasureText(word.substr(0, fit).c_str(),
                                fontSize) > maxWidth) {
                    fit--;
                }
                if (!line.empty()) {
                    lines.push_back(line);
                    line.clear();
                }
                lines.push_back(word.substr(0, fit));
                word = word.substr(fit);
            }

            std::string candidate =
                line.empty() ? word : line + " " + word;
            if (MeasureText(candidate.c_str(), fontSize) <=
                maxWidth) {
                line = candidate;
            } else {
                lines.push_back(line);
                line = word;
            }
        }

        if (!line.empty()) {
            lines.push_back(line);
        }
        return lines;
    }

} // namespace

ErrorScreen::ErrorScreen(const std::string &message)
    : fontSize(GetFontDefault().baseSize),
      lines(WrapText(message,
                     Config::VIRTUAL_WIDTH - 2 * MARGIN,
                     fontSize)) {}

ScreenResult ErrorScreen::Update(float deltaTime) {
    ScreenResult result;
    if (IsKeyPressed(KEY_ENTER)) {
        result.nextScreen =
            std::make_unique<MainMenuScreen>();
    }
    return result;
}

void ErrorScreen::Draw() const {
    ClearBackground(BLACK);

    DrawText("ERROR", MARGIN, MARGIN, fontSize * 2, RED);

    int lineHeight = fontSize + 4;
    int y = MARGIN + fontSize * 2 + 8;
    int footerY =
        Config::VIRTUAL_HEIGHT - MARGIN - fontSize;

    for (const std::string &line : lines) {
        if (y + fontSize > footerY - lineHeight) {
            break; // out of room, the full message is also
                   // in the console log
        }
        DrawText(line.c_str(), MARGIN, y, fontSize, WHITE);
        y += lineHeight;
    }

    DrawText("Press ENTER to go back", MARGIN, footerY,
             fontSize, LIGHTGRAY);
}
