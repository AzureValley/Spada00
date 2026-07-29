#pragma once
#include "raylib.h"
#include "animation.h"
#include "timer.h"
#include "player/Shooting_Action.h"

#define MAX_HP 20
#define MAX_SP 50
#define SPEED 5

#define INVUL_TIME 1.50
#define FLASHING_INTERVAL 0.15

#define basic_shot_firerate 0.30

#define MAX_UPGRADES 3

//#include "enemy/enemy.h"
//the smaller chunks that when combined will form our beloved player
typedef enum 
{
    VULNERABLE,
    HURT,
    INVICIBLE
} Vulnerability_State;

struct Player_Data
{
    animated_sprite * sprite_sheet; //Certain skills will have special animations,a pointer let me swap it
    
    projectile_data * basic_bullet;
    Shooting_Component shooting_component;
    
    Rectangle hitbox;
    Cooldown Invul_Timer,Flashing_Timer;
    Sound hit_sound,shoot_sound;

    int Max_Hp,Current_Hp;
    int Max_Sp,Current_Sp,Sp_Regen;
    int Speed;
    int credits;

    Vulnerability_State vul_state;
    bool visible,can_move,can_shoot,timeStopped;

    //Player_Data();
    ~Player_Data();
    void Init();
    //Vector2 GetBulletSpawnPoint();
    Vector2 GetPosition();
    void Increase_Sp(int amount);
    void Increase_Health(int amount);
    void Decrease_Health(int amount, bool hurt);
    void Reset();
};

struct Player_References
{
    Projectile_Container *bullet_container;
    visualEffects_System *effects;
    Shaky_Camera * camera;

    ~Player_References();
};