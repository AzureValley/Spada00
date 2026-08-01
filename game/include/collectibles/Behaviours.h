#pragma once
#include "raylib.h"
#include "collectibles/collectibles.h"
//#include "player/player.h"
#include "player/player_skills.h"

class Health_Orb : public Collectible_Behaviour
{
public:
    int health_restore;
    Health_Orb(int amount,Vector2 size);
    ~Health_Orb();

    void Draw(Rectangle destination);
    void Player_Interaction(Player* Player,bool *active);
};

class Money_Drop : public Collectible_Behaviour
{
public:
    Texture2D texture;
    int amount;

    Money_Drop();
    ~Money_Drop();

    void Set_Amount(int amount);
    void Draw(Rectangle destination);
    void Player_Interaction(Player* Player,bool *active);
};

class Skill_Pickup : public Collectible_Behaviour
{
public:
    Player_Skill *skill;
    Skill_Pickup();

    void set_skill(Player_Skill *skill);
    void Draw(Rectangle destination);
    void Player_Interaction(Player* Player,bool *active);
};

