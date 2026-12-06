#include "game.h"
#include "cards.h"
#include "menu.h"
#include <memory>
#include <raylib.h>
#include <stdexcept>

triad::Game::Game() : m_input() {
    
}

void triad::Game::Init() {
    m_width = 480;
    m_height = 272;

    InitWindow(m_width, m_height, "vstriad");

    m_atlas = LoadTexture("./resources/atlas.png");
}

void triad::Game::Update(float dt) {
    m_input.Update(dt);
    m_screen->Update(dt);
}

void triad::Game::Draw() {
    m_screen->Draw();
}

void triad::Game::Close() {
    
}

void triad::Game::SetScreen(triad::ScreenId screen) {
    switch (screen) {
        case triad::ScreenId::Board:
        m_screen = std::make_unique<triad::BoardScreen>(*this, m_input);
        break;
        case triad::ScreenId::Menu:
        m_screen = std::make_unique<triad::MenuScreen>(*this, m_input);
        break;
        default:
        throw std::runtime_error("unresolved screen id");
    }
    m_screen->OnEnter();
}

triad::Tween::Tween(float* out, float start, float dest, float duration, GetTimeFn getTime, EaseFn ease)
    : current(out), start(start), dest(dest), duration(duration), getTime(getTime), ease(ease), finish([](Tween&){}), going(false) {
}

triad::Tween::Tween(float* out, float start, float dest, float duration, GetTimeFn getTime, EaseFn ease, EaseFinishCb cb)
    : current(out), start(start), dest(dest), duration(duration), getTime(getTime), ease(ease), finish(cb), going(false) {
}

triad::Tween::Tween()
    : going(false) {
}

triad::Tweener::Tweener() {
    m_pool.reserve(64);
}

void triad::Tweener::Update(float dt) {
    for (auto& t : m_pool) {
        if (!t.going) continue;
        t.clock += t.getTime();
        if (t.clock > t.duration) {
            t.going = false;
            t.finish(t);
        }

        float c = t.dest - t.start;
        *(t.current) = t.ease(t.clock, t.start, c, t.duration);
    }
}

void triad::Tweener::Add(triad::Tween tween) {
    for (int i = 0; i < m_pool.size(); i++) {
        if (!m_pool[i].going) {
            m_pool[i] = tween;
            return;
        }
    }
}

void triad::Tweener::Add(Vector2 *out, Vector2 start, Vector2 dest, float duration, GetTimeFn getTime, EaseFn ease) {
    Add({&(out->x), start.x, dest.x, duration, getTime, ease});
    Add({&(out->y), start.y, dest.y, duration, getTime, ease});
}

void triad::Tweener::Add(Vector2 *out, Vector2 start, Vector2 dest, float duration, GetTimeFn getTime, EaseFn ease, EaseFinishCb finish) {
    Add({&(out->x), start.x, dest.x, duration, getTime, ease, finish});
    Add({&(out->y), start.y, dest.y, duration, getTime, ease, finish});
}