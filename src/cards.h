#pragma once

#include "game.h"
#include "input.h"
#include <array>
#include <raylib.h>

namespace triad {
    enum class CardColor {
        Blue,
        Red
    };

    struct Card {
        CardColor color;
        Rectangle sprite;

        void Draw(Vector2 position);
    };

    class CardDeck {
    public:
        Card GetCurrent();
        void Next();
        void Draw();
    private:
        std::array<Card, 5> cards = {};
    };

    class BoardScreen : public triad::Screen {
    public:
        BoardScreen(Input& input);
        void OnEnter() override;
        void Update(float dt) override;
        void Draw() override;

    private:
        Input& input;
    };
}