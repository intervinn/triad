#include "menu.h"
#include "game.h"
#include "input.h"
#include "raylib.h"

triad::MenuScreen::MenuScreen(triad::Game& game, triad::Input& input) : m_game(game), m_input(input) {

}

void triad::MenuScreen::OnEnter() {

}

void triad::MenuScreen::Update(float dt) {
    if (m_game.m_input.IsActionPressed(InputAction::Confirm)) {
        m_game.SetScreen(ScreenId::Board);
    }
}

void triad::MenuScreen::Draw() {
    ClearBackground(WHITE);
    BeginDrawing();
    DrawText("aaapp", 100, 100, 25, BLACK);
    EndDrawing();
}