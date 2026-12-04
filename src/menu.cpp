#include "menu.h"
#include "input.h"
#include "raylib.h"

triad::MenuScreen::MenuScreen(triad::Input& input) : input(input) {

}

void triad::MenuScreen::OnEnter() {

}

void triad::MenuScreen::Update(float dt) {

}

void triad::MenuScreen::Draw() {
    ClearBackground(WHITE);
    BeginDrawing();
    DrawText("aaapp", 100, 100, 25, BLACK);
    EndDrawing();
}