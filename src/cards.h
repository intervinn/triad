#pragma once

#include "game.h"
#include <raylib.h>

namespace triad {
    enum class CardColor {
        Blue,
        Red
    };

    struct Card {
        Vector2 position;
        CardColor color;

        void Draw();
    };

    class BoardScreen : public triad::Screen {
    public:
        BoardScreen();
        void OnEnter() override;
        void Update(float dt) override;
        void Draw() override;
    };
}