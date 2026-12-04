#include "game.h"
#include "cards.h"
#include "menu.h"
#include <memory>
#include <raylib.h>
#include <stdexcept>

triad::Game::Game() : input() {
    
}

void triad::Game::Init() {
    InitWindow(480, 272, "vstriad");
}

void triad::Game::Update(float dt) {
    input.Update(dt);
    screen->Update(dt);
}

void triad::Game::Draw() {
    screen->Draw();
}

void triad::Game::Close() {
    
}

void triad::Game::SetScreen(triad::ScreenId screen) {
    switch (screen) {
        case triad::ScreenId::Board:
        this->screen = std::make_unique<triad::BoardScreen>(input);
        break;
        case triad::ScreenId::Menu:
        this->screen = std::make_unique<triad::MenuScreen>(input);
        break;
        default:
        throw std::runtime_error("unresolved screen id");
    }
    this->screen->OnEnter();
}