#pragma once
#include "raylib.h"
#include "timer.h"
//#include "projectiles/player_projectiles.h"
#include "projectiles/projectile.h"
#include <vector>
#include <random>

//A Function to randomize Float Numbers
float randomFloat(float min,float max);

//New Class
class Basic_Shooting
{
public:
    std::vector<projectile_data *> bullets;
    std::vector<Vector2> position_adjustment;
    std::vector<int> angle_adjustment;

    Cooldown shot_interval;
    Sound sound_effect;

    Basic_Shooting();
    Basic_Shooting(float shot_interval, Sound sound_effect);
    //~Basic_Shooting();

    void Init(float shot_interval, Sound sound_effect);
    void add_bullet(projectile_data * bullet, int x_pos, int y_pos);
    void add_bullet(projectile_data * bullet,int angle, int x_pos, int y_pos);

    //virtual void Updated();
    virtual bool shoot(Projectile_Container * bullet_container,Vector2 position);
};

class Alternate_Shooting : public Basic_Shooting
{
public:
    bool standby;
    unsigned int Ammo,current_Ammo;

    Alternate_Shooting();
    bool canShoot();

    void Init(unsigned int Ammo,float shot_interval, Sound sound_effect);
    virtual bool shoot(Projectile_Container * bullet_container,Vector2 position);
    void Reload();
};

class Deviating_Alternate_Shooting : public Alternate_Shooting
{
public:
    int Max_deviation,Min_deviation;

    void set_DeviationRange(int min,int max);
    bool shoot(Projectile_Container * bullet_container,Vector2 position);
};

struct Shooting_Component
{
    Basic_Shooting basic_shot;
    Alternate_Shooting * alt_shot;

    Shooting_Component();
    void Update_Timers();
    void shoot(Projectile_Container * bullet_container,Vector2 position);
};


//Base Class Old
/*
class Shooting_Action
{
public:
    Cooldown shot_interval;
    projectile_data * bullet;

    //Shooting_Action();
    ~Shooting_Action();
    
    virtual void update();
    virtual bool shoot(Projectile_Container * bullet_container,Vector2 position) = 0;
};

class Basic_Shot : public Shooting_Action
{
public:
    Basic_Shot();
    Basic_Shot(projectile_data * bullet, float shot_interval, Sound sound_effect, Vector2 position_adjustment);
    Basic_Shot(float shot_interval, Sound sound_effect, Vector2 position_adjustment);
    //~Basic_Shot();
    Vector2 position_adjustment;
    Sound sound_effect;
    
    void Init(projectile_data * bullet, float shot_interval, Sound sound_effect, Vector2 position_adjustment);
    bool shoot(Projectile_Container * bullet_container,Vector2 position);
};


class Shooting_Component
{
public:
    Basic_Shot default_bullet;
    Shooting_Action * alternate_bullet;
    int alt_bullet_ammo;

    Shooting_Component();

    void shoot(Projectile_Container * bullet_container,Vector2 position);
    void Update();
    void Insert_altFire(Shooting_Action * shooting_action,int ammo);
};
*/