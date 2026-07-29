#pragma once
#include <iostream>
#include <string>
#include "raylib.h"
#include "player/player_components.h"
#include "projectiles/player_projectiles.h"


//i do not want repeated skills to show up, os this enum will help me
typedef enum
{
    AVAILABLE, // can be chosen
    SELECTED, // the shop or portal is selecting this reward
    OWNED // the player has this skill
}
Usage;

class Player_Skill
{
public:
    Texture2D Icon;
    int description_id; // An Id for the lookup Table
    std::string description[2];
    int Cost,Sp_Cost;
    Usage usage;

    virtual void Activate(Player_Data *data,Player_References *references);
    virtual void onHold(Player_Data *data,Player_References *references);
    virtual void onRelease(Player_Data *data,Player_References *references);
    virtual void Update(Player_Data *data,Player_References *references);

    virtual void reset();
    //Player_Skill();
    virtual ~Player_Skill();
};

#include "player/player_skills/projectiles.h"
#include "player/player_skills/alt_fire.h"
#include "player/player_skills/healing.h"
#include "player/player_skills/mobility.h"
#include "player/player_skills/miscelaneous.h"


