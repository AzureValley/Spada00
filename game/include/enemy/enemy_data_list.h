#pragma once
#include "raylib.h"
#include "enemy/enemy.h"
#include "player/player.h"
#include "projectiles/enemy_projectiles.h"
#include "projectiles/explosion.h"


class Rotator : public enemy_data
{
private:

public:
    Rotator(Texture2D texture, int hitbox_width, int hitbox_height, int hp, int speed);
    ~Rotator();

    void Draw(enemy_instance_data data);
    void Update(enemy_instance_data * data);
};

class mine : public enemy_data
{
private:
    Player* Player_Ship;
    Enemy_Container* enemy_Container;

public:
    mine(Texture2D texture, int hitbox_width, int hitbox_height, int hp, int speed,Player* Player_Ship,Enemy_Container* enemy_Container);
    //~mine();

    void Update(enemy_instance_data * data);
    void Take_Damage(enemy_instance_data * data, int amount);
};


class gunner : public enemy_data
{
private:
    //animated_sprite spriteSheet;
    Texture2D gunner_shot_tex;
    projectile_data *gunner_shot;
    Projectile_Container * bullet_container;
    Cooldown shot_timer[MAX_ENEMIES];
public:
    gunner(Texture2D texture, int hitbox_width, int hitbox_height, int hp, int speed,
        Projectile_Container * bullet_container);

    ~gunner();

    void Update(enemy_instance_data * data);
    //void Draw(enemy_instance_data data);
};

class bouncer : public enemy_data
{
private:
    Vector2 movement_direction[MAX_ENEMIES];
public:
    bouncer(int hp,int speed);

    void Update(enemy_instance_data * data);
    void Take_Damage(enemy_instance_data * data, int amount);
};

class barricade : public enemy_data
{
private:

public:
    barricade(int hp,int speed);
    void Update(enemy_instance_data * data);
};

class torpedo : public enemy_data
{
private:
    bool launched[MAX_ENEMIES];
    Vector2 Direction[MAX_ENEMIES];
    Player * player_ptr;

    void Reset_Direction(int ID);
public:
    torpedo(int hp,int speed,Player * player_reference);
    void Update(enemy_instance_data * data);
    void Draw(enemy_instance_data data);
    void Take_Damage(enemy_instance_data * data, int amount);
    void Reset();
};

class quadShooter : public enemy_data
{
private:
    Projectile_Container * projContainer_ptr;
    projectile_data * bullet;
    Texture2D diagonal_texture,bullet_texture;
    Cooldown shot_timer[MAX_ENEMIES];
    bool isDiagonal[MAX_ENEMIES];
public:
    quadShooter(int hp,int speed,Projectile_Container * projContainer);
    ~quadShooter();

    void Update(enemy_instance_data * data);
    void Draw(enemy_instance_data data);
};

class Fighter : public enemy_data
{
private:
    Projectile_Container * projContainer_ptr;
    Texture2D bullet_texture;
    projectile_data * bullet;
    Cooldown timer[MAX_ENEMIES];
    Vector2 target_position[MAX_ENEMIES];
public:
    Fighter(int hp,int speed,Projectile_Container * projContainer);
    void Update(enemy_instance_data * data);
};

class dummy : public enemy_data
{
private:
    
public:
    dummy(Texture2D texture, int hitbox_width, int hitbox_height, int hp);
    //~dummy();

    void Update(enemy_instance_data * data);
};
