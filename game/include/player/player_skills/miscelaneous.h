#pragma once
#include "player/player_skills.h"

class Deflect : public Player_Skill
{
private:
    animated_sprite animation;
    Cooldown timer;

public:
    Deflect(int Sp_Cost, int Credit_Cost);
    ~Deflect();

    void Activate(Player_Data *data,Player_References *references);
    void onHold(Player_Data *data,Player_References *references);
    void onRelease(Player_Data *data,Player_References *references);
};

class TimeStop : public Player_Skill
{
private:
    animated_sprite TimeStop_Circle;
    bool *timeControl_Flag;
public:
    TimeStop(bool *timeControl_Flag,int Sp_Cost,int Credit_Cost);
    //~TimeStop();

    void Activate(Player_Data *data,Player_References *references);
    void Update(Player_Data *data,Player_References *references);
};

