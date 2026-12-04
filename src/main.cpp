#include "game.h"
#include <raylib.h>

int main() {
    triad::Game game;

    game.Init();
    game.SetScreen(triad::ScreenId::Menu);
    while (!WindowShouldClose()) {
        game.Update(GetFrameTime());
        game.Draw();
    }
    game.Close();

    return 0;
}