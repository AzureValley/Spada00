#include "timer.h"

Cooldown::Cooldown(){
    this->Max_Time = 0;
    this->Remaining_Time = 0;
}

void  Cooldown::Set_Timer(float time, bool active)
{
    this->Max_Time = time;
    if (active)
    {
        this->Remaining_Time = 0;
    }else
    {
        this->Remaining_Time = time;
    }
}

Cooldown::Cooldown(float time, bool active)
{
    this->Set_Timer(time,active);
}

bool Cooldown::Is_Active()
{
    if (this->Remaining_Time <= 0)
    {
        return true;
    }
    return false;
}

void Cooldown::Update()
{
    if (!this->Is_Active())
    {
        this->Remaining_Time -= GetFrameTime();
    }
}

void Cooldown::Reset()
{
    if (this->Is_Active())
    {
        this->Remaining_Time = Max_Time;
    }
}
