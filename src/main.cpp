#include "app/Game.hpp"
#include "app/Settings.hpp"

int main() {
    Settings::Load("assets/config.json");
    Game game;
    game.Run();
    return 0;
}
