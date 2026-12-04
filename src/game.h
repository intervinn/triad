#pragma once

#include "input.h"
#include <memory>

namespace triad {
    enum class ScreenId {
        Menu,
        Board,
    };

    class Screen {
    public:
        virtual ~Screen() = default;
        virtual void Update(float dt) = 0;
        virtual void Draw() = 0;

        virtual void OnEnter() = 0;
    };
    
    class Game {
    public:
        Game();
        void Init();
        void Update(float dt);
        void Draw();
        void Close();

        void SetScreen(ScreenId screen);
    private:
        bool isRunning = false;
        std::unique_ptr<Screen> screen;

        Input input;
    };
}