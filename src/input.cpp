#include "input.h"
#include "raylib.h"


void triad::Input::Update(float dt) {
    
}

bool triad::Input::IsActionPressed(InputAction action) {
    switch (action) {
        case triad::InputAction::Left:
        return IsKeyPressed(KEY_LEFT) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT);
        case triad::InputAction::Right:
        return IsKeyPressed(KEY_RIGHT) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT);
        case triad::InputAction::Down:
        return IsKeyPressed(KEY_DOWN) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN);
        case triad::InputAction::Up:
        return IsKeyPressed(KEY_UP) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_UP);

        case triad::InputAction::Confirm:
        return IsKeyPressed(KEY_ENTER) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);
        case triad::InputAction::Cancel:
        return IsKeyPressed(KEY_ESCAPE) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT);

        default:
        return false;
    }
}
