#pragma once
#include "raylib.h"
#include "raymath.h"
#include "animation.h"
#include <functional>
#define DISPLAY_HITBOXES false
#define MAX_ENEMIES 25



enum status
{
    ACTIVE,
    DEFEATED,
    OUT_OF_BOUNDS
};

//Struct to hold data unique to each Instance
struct enemy_instance_data
{
    int Hp;
    Rectangle hitbox;
    Sprite_Instance sprite_instance; //in case the enemy is animated
    int ID;
};
//Base class: Used to hold data such as Size, Texture, Behaviour, etc.
class enemy_data
{
public:
    Texture2D texture;
    animated_sprite spriteSheet;
    Vector2 size;
    int Max_Hp, speed, collision_damage, credit_reward;
    enemy_data(Texture2D texture, int hitbox_width, int hitbox_height, int hp, int speed);
    ~enemy_data();

    virtual void Draw(enemy_instance_data data);
    virtual void Update(enemy_instance_data * data) = 0;
    virtual void Take_Damage(enemy_instance_data * data, int amount);
};
//Holds the Instance of each individual enemy alongside their own health pool and hitbox
class enemy_instance
{
private:
    //status current_status;
    enemy_data* behaviour_data;
public:
    enemy_instance_data data;
    enemy_instance();
    ~enemy_instance();

    status get_status();
    void set_data(enemy_data *behaviour_data);
    enemy_instance_data* get_data();
    enemy_data* get_behaviour_data();
    Rectangle Get_Hitbox();
    Vector2 Get_Position();
    void set_position(Vector2 position);
    void Take_Damage(int amount);
    void Remove();
    void Draw();
    void Update();
};

class Enemy_Container
{
private:
    enemy_instance instances[MAX_ENEMIES];
    //Whenever an Enemy dies the player should get rewarded with credits and level progression
    //i do not wanna add a direct dependency on the player class so another thing shall define how an enemy death behaves
    std::function<void (int)> enemyDeath_Callback;
public:
    Enemy_Container();
    ~Enemy_Container();

    enemy_instance* get_instance(int index);
    enemy_instance_data* get_instance_data(int index);
    enemy_data* get_enemy_behaviour(int index);
    int add_instance(enemy_data *data, int x_pos, int y_pos); //return the index which this enemy was spawned in
    void set_DeathCallback(std::function<void (int)> callBack_func);

    void dealDamage(int enemy_id,int amount);
    void Update();
    void Draw();
    void Clear();
};

