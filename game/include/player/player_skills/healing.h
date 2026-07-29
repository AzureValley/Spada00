#pragma once
#include "player/player_skills.h"

class Insta_Healing : public Player_Skill
{
public:
    int heal_amount;
    bool activated,healed;
    animated_sprite healing_anim;
    Sound sound_effect;

    Insta_Healing(int heal_amount,int Sp_Cost, int Cost);

    void Activate(Player_Data *data,Player_References *references);
    void Update(Player_Data *data,Player_References *references);
};

class Channeled_Healing : public Player_Skill
{
public:
    int heal_amount;
    animated_sprite healing_anim;
    Cooldown heal_tick;

    void onHold(Player_Data *data,Player_References *references);
    void onRelease(Player_Data *data,Player_References *references);
};
