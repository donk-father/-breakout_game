#include "game.h"

int main() {
    Game game;
    game.LoadConfig("config.json");
    game.Init();

    while (!game.ShouldClose()) {
        game.Update();
        game.Draw();
    }

    return 0;
}