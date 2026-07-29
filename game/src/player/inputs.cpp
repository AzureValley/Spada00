#include "player/inputs.h"

bool up()
{
    if (IsKeyDown(UP_kb) || IsGamepadButtonDown(0,UP_gp))
    {
        return 1;
    }
    return 0;
}

bool down()
{
    if (IsKeyDown(DOWN_kb) || IsGamepadButtonDown(0,DOWN_gp))
    {
        return 1;
    }
    return 0;
}
bool left()
{
    if (IsKeyDown(LEFT_kb) || IsGamepadButtonDown(0,LEFT_gp))
    {
        return 1;
    }
    return 0;
}
bool right()
{
    if (IsKeyDown(RIGHT_kb) || IsGamepadButtonDown(0,RIGHT_gp))
    {
        return 1;
    }
    return 0;
}

float horizontal()
{
    if (IsKeyDown(RIGHT_kb) || IsGamepadButtonDown(0,RIGHT_gp))
    {
        return 1.0;
    }else if (IsKeyDown(LEFT_kb) || IsGamepadButtonDown(0,LEFT_gp))
    {
        return -1.0;
    }
    return 0;
}

float vertical()
{
    if (IsKeyDown(UP_kb) || IsGamepadButtonDown(0,UP_gp))
    {
        return 1.0;
    }else if (IsKeyDown(DOWN_kb) || IsGamepadButtonDown(0,DOWN_gp))
    {
        return -1.0;
    }
    return 0;
}

Vector2 Movement_Direction()
{
    Vector2 result = {0,0};

    //Keyboard and Analog buttons movement
    result.x = horizontal();
    result.y = vertical();

    //JoystickMovement
    //Sometimes the controler is not perfectly at 0,0
    //We Create something called a "Deadzone" to counter act these imperfections
    float aux = GetGamepadAxisMovement(0,LEFT_RIGHT_JOYSTICK);
    if (aux > joystick_deadzone || aux < -joystick_deadzone)
    {
        result.x = aux;
    }
    aux = GetGamepadAxisMovement(0,UP_DOWN_JOYSTICK);
    if (aux > joystick_deadzone || aux < -joystick_deadzone)
    {
        result.y = -aux;
    }

    return Vector2Normalize(result);
}

bool shooting()
{
    if (IsKeyDown(SHOOT_kb) || GetGamepadAxisMovement(0,SHOOT_gp) > 0.2f)
    {
        return 1;
    }
    
    return 0;
}



bool skill_pressed(int skillSlot)
{
    if (IsKeyPressed(SKILL_kb[skillSlot]) || IsGamepadButtonPressed(0,SKILL_gp[skillSlot]))
    {
        return 1;
    }
    return 0;
}

bool skill_down(int skillSlot)
{
    if (IsKeyDown(SKILL_kb[skillSlot]) || IsGamepadButtonDown(0,SKILL_gp[skillSlot]))
    {
        return 1;
    }
    return 0;
}

bool skill_released(int skillSlot)
{
    if (IsKeyReleased(SKILL_kb[skillSlot]) || IsGamepadButtonReleased(0,SKILL_gp[skillSlot]))
    {
        return 1;
    }
    return 0;
}

