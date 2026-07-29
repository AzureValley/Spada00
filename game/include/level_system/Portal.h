#pragma once
#include "level_system/level_system.h"
#include "animation.h"

enum Portal_Reward_Type
{
    NONE,
    NEW_SKILL,
    MONEY
};

struct Portal
{
    union
    {
        int money;
        Player_Skill* skill;
    };
    Portal_Reward_Type reward_type;
    Texture2D texture;
    Rectangle hitbox;
    int next_pause;

    Player* player;
    Reward* reward;
    Progression* progression;
    
    void Init(Vector2 position,Player* player, Reward* reward,Progression * progression);
    void Check_Collision();
    void DrawRewardFrame(Vector2 position,Texture2D reward_frame,int x_adjustment,int y_adjustment);
    void Draw(animated_sprite * Sprite,Texture2D reward_frame,int x_adjustment,int y_adjustment);
    void Set_Reward_Money(int amount);
    void Set_Reward_Skill(Player_Skill * skill);
    void Select_Reward(); 
    void UnSelect_Reward();
};