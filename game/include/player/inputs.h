#pragma once
#include "raylib.h"
#include "raymath.h"

//Keyboard Controls
#define UP_kb KEY_W
#define DOWN_kb KEY_S
#define LEFT_kb KEY_A
#define RIGHT_kb KEY_D
#define SHOOT_kb KEY_SPACE

const int SKILL_kb[]
{
    KEY_Q, //skill 0
    KEY_E, //skill 1
    KEY_F, //skill 2
    KEY_R  //skill 3
};

//GamePad Controls
#define UP_DOWN_JOYSTICK GAMEPAD_AXIS_LEFT_Y
#define LEFT_RIGHT_JOYSTICK GAMEPAD_AXIS_LEFT_X
#define joystick_deadzone 0.1

#define UP_gp GAMEPAD_BUTTON_LEFT_FACE_UP
#define DOWN_gp GAMEPAD_BUTTON_LEFT_FACE_DOWN
#define LEFT_gp GAMEPAD_BUTTON_LEFT_FACE_LEFT
#define RIGHT_gp GAMEPAD_BUTTON_LEFT_FACE_RIGHT
#define SHOOT_gp GAMEPAD_AXIS_RIGHT_TRIGGER

const int SKILL_gp[]
{
    GAMEPAD_BUTTON_RIGHT_FACE_LEFT,
    GAMEPAD_BUTTON_RIGHT_FACE_UP,
    GAMEPAD_BUTTON_RIGHT_FACE_DOWN,
    GAMEPAD_BUTTON_RIGHT_FACE_RIGHT
};

bool up();
bool down();
bool left();
bool right();
bool shooting();

float horizontal();
float vertical();

Vector2 Movement_Direction();

bool skill_pressed(int skillSlot);
bool skill_down(int skillSlot);
bool skill_released(int skillSlot);