#include "Config.hpp"
#include "app/Game.hpp"
#include "app/GameScreen.hpp"
#include "app/Settings.hpp"
#include "raylib.h"
#include "screens/MainMenuScreen.hpp"

namespace {
    const Settings::Values &settings() {
        return Settings::Get();
    }
} // namespace

Game::Game() {
    InitWindow(settings().window.width,
               settings().window.height, "Project Omega");
    SetTargetFPS(settings().fps);

    const Settings::Values &settings = Settings::Get();

    virtualScreen = std::make_unique<VirtualScreen>(
        Config::VIRTUAL_WIDTH, Config::VIRTUAL_HEIGHT);
    currentScreen = std::make_unique<MainMenuScreen>();
}

void Game::RenderFrame() {
    virtualScreen->BeginDrawing();

    ClearBackground(RAYWHITE);
    currentScreen->Draw();

    virtualScreen->EndDrawing();
}

void Game::HandleFullscreenToggle() {
    if (IsKeyPressed(KEY_F11)) {
        if (!IsWindowFullscreen()) {
            int monitor = GetCurrentMonitor();
            SetWindowSize(GetMonitorWidth(monitor),
                          GetMonitorHeight(monitor));
        } else {
            SetWindowSize(settings().window.width,
                          settings().window.height);
        }
        ToggleFullscreen();
    }
}

void Game::Run() {
    while (!WindowShouldClose()) {
        HandleFullscreenToggle();

        ScreenResult result =
            currentScreen->Update(GetFrameTime());

        if (result.quit) {
            break;
        }
        if (result.nextScreen) {
            currentScreen = std::move(result.nextScreen);
        }
        RenderFrame();
    }
    virtualScreen.reset();
    CloseWindow();
}
