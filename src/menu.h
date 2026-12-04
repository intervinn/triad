#pragma once

#include "game.h"
#include "input.h"

namespace triad {
    class MenuScreen : public triad::Screen {
    public:
        MenuScreen(Input& input);
        void OnEnter() override;
        void Update(float dt) override;
        void Draw() override;
    private:
        Input& input;
    };
}