#pragma once

#include "raylib.h"
#include "raymath.h"
#include "timer.h"
#include "animation.h"
#include "player/player_components.h"
#include "player/player_skills.h"

#define gameplay_height_min 40
#define gameplay_height_max 496

#define basic_shot_button KEY_SPACE
#define skill_1 KEY_Q
#define skill_2 KEY_E
#define skill_3 KEY_R
#define skill_4 KEY_F

class Player 
{
public:
    Player_Data Data;
    Player_References References;
    
    //std::unique_ptr<Player_Skill> Skills[3];
    Player_Skill * Skills[4];

    Player(Vector2 position, Projectile_Container *bullet_container,visualEffects_System * effects,Shaky_Camera * camera);
    Player();
    ~Player();
    
    void Init(Vector2 position, Projectile_Container *bullet_container,visualEffects_System * effects,Shaky_Camera * camera);
    void Check_SkillInput(Player_Skill * skill,int skillslot);
    void ChangePosition(Vector2 new_position);
    Rectangle Get_Hitbox();
    void MovePosition(Vector2 Direction);
    void Take_Damage(int amount);
    void Handle_Input();
    void Draw();
    void Update();
    
    //Upgrade Methods
    void Reset(); // Get Rid of all Upgrades and Skills
};

