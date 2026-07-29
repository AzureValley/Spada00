#pragma once
#include "raylib.h" 

struct Cooldown
{
    public:
        float Max_Time,Remaining_Time;
        Cooldown();
        
        void Set_Timer(float time, bool active);
        Cooldown(float time, bool active);

        bool Is_Active();
        void Update();
        void Reset();
};
