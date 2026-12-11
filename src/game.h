#pragma once

#include "input.h"
#include "raylib.h"
#include <functional>
#include <memory>

namespace triad {
    struct Tween;

    using GetTimeFn = std::function<float()>;
    using EaseFn = std::function<float(float, float, float, float)>;
    using EaseFinishCb = std::function<void(Tween& t)>;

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

    struct Tween {
        Tween(float* out, float start, float dest, float duration, GetTimeFn getTime, EaseFn ease);
        Tween(float* out, float start, float dest, float duration, GetTimeFn getTime, EaseFn ease, EaseFinishCb cb);

        Tween(const Tween& other) = default;
        Tween();

        float* current;
        float dest;
        float start;

        GetTimeFn getTime;
        EaseFinishCb finish;
        EaseFn ease;

        float clock = 0;
        float duration;
        bool going;
    };

    class Tweener {
    public:
        Tweener();
        void Update(float dt);

        void Add(Tween tween);
        void Add(Vector2 *out, Vector2 start, Vector2 dest, float duration, GetTimeFn getTime, EaseFn ease);
        void Add(Vector2 *out, Vector2 start, Vector2 dest, float duration, GetTimeFn getTime, EaseFn ease, EaseFinishCb finish);
    private:
        std::vector<Tween> m_pool;
    };

    class Timer {
    public:
        Timer() = default;
    };
    
    class Game {
    public:
        Game();
        void Init();
        void Update(float dt);
        void Draw();
        void Close();

        void SetScreen(ScreenId screen);

        Texture2D m_atlas;

        Input m_input;
        int m_width;
        int m_height;
    private:
        bool m_isRunning = false;
        std::unique_ptr<Screen> m_screen;
    };
}