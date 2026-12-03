#include "game.h"
#include <raylib.h>

int main() {
    triad::Game game;

    game.Init();
    while (!WindowShouldClose()) {
        game.Update(GetFrameTime());
        game.Draw();
    }
    game.Close();

    return 0;
}