#pragma once

namespace triad {
    enum class InputAction {
        Up,
        Down,
        Left,
        Right,

        Confirm,
        Cancel
    };

    class Input {
    public:
        void Update(float dt);
        bool IsActionPressed(InputAction action);
    };
}