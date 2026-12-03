#pragma once

#include "game.h"

namespace triad {
    class MenuScreen : public triad::Screen {
    public:
        MenuScreen();
        void OnEnter() override;
        void Update(float dt) override;
        void Draw() override;
    };
}