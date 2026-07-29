#pragma once
#include "raylib.h"
#include "animation.h"
#include "projectiles/projectile.h"
#include "enemy/enemy.h"
#include "player/player_components.h"
#include "projectiles/explosion.h"


class Player_ProjectileData : public projectile_data
{    
public:
    Sound hitsound;

    Player_ProjectileData(int damage,int speed,Vector2 size,Sound hitsound,int angle,Vector2 direction);
    Player_ProjectileData(int damage,int speed,Vector2 size,Sound hitsound);
    Player_ProjectileData(Texture2D tex,int damage,int speed,Vector2 size,Sound hitsound);
    Player_ProjectileData(int damage,int speed,Vector2 size);
    Player_ProjectileData(Texture2D tex,int damage,int speed,Vector2 size);

    virtual ~Player_ProjectileData();
    virtual void Update(projectile_instance_data* data);
};


class basic_shot : public Player_ProjectileData
{
public:
    Player_Data* player_data;
    animated_sprite small_explosion;
    trail_effect return_trail;
    visualEffects_System * effects;

    //Return Particle Data
    int *sp_generation; //pointer to players sp generation stat
    bool active_flag[MAX_PROJECTILES];
    float ricochet_time[MAX_PROJECTILES];
    Vector2 particle_position[MAX_PROJECTILES];
    Vector2 randomized_position[MAX_PROJECTILES];
    Vector2 testVec;

    basic_shot(int damage,int speed,Player_Data* player_data,int *sp_generation,visualEffects_System * effects);

    void Update(projectile_instance_data* data);
    void On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects); //Override
};

/*
class basic_shot : public Player_ProjectileData
{
public:
    Player_Data* player_data;
    int sp_generation;
    //int *sp,*max_sp,sp_generation;
    animated_sprite small_explosion;
    //basic_shot(int damage,int speed,int *sp,int *max_sp,int sp_generation);
    basic_shot(int damage,int speed,Player_Data* player_data,int sp_generation);

    void On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects); //Overrid
};
*/

class Power_Shot_bullet : public Player_ProjectileData
{
public:
    animated_sprite hitEffect,Trail;
    int trail_interval,trail_progress;
    trail_effect trail_efc;
    Shaky_Camera * camera;
    visualEffects_System * effects;
    //Sound hitsound;

    Power_Shot_bullet(int damage,int speed,Vector2 size,Shaky_Camera * camera,visualEffects_System * effects);
    ~Power_Shot_bullet();
    
    void Update(projectile_instance_data* data);
    void On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects);
};

class Piercing_Shot : public Player_ProjectileData
{
public:
    unsigned int max_penetration;
    unsigned int current_penetration[MAX_PROJECTILES]; 

    Piercing_Shot(const char *sprite_dir,int widht,int height,int damage,int speed,int max_penetration);
    virtual void Update(projectile_instance_data* data);
    void On_Hit_Effect(projectile_instance_data* data,visualEffects_System* effects);
};
//Ulgy Oop stuff i know but a sword wave is just a piercing thingy that also erases enemy projectiles
//This sucks but im too lazy to do it better so...
class Sword_Wave : public Piercing_Shot
{
public:
    trail_effect trail;
    Projectile_Container *bullet_container;
    visualEffects_System * effects;

    Sword_Wave(int damage,int speed,int max_penetration,Projectile_Container *bullet_container,visualEffects_System * effects);
    virtual void Update(projectile_instance_data* data);
};

class Vampire_Shot : public Player_ProjectileData
{
public:
    //Healing = Damage Dealt
    bool player_homing[MAX_PROJECTILES]; // false by default
    Texture2D homing_sprite;
    visualEffects_System * effects;
    trail_effect trail;
    Player_Data *player_data;

    Vampire_Shot(Player_Data* player_data,visualEffects_System * effects,int damage,int speed);
    ~Vampire_Shot();
    void Update(projectile_instance_data* data);
    void On_Hit_Effect(projectile_instance_data* data,visualEffects_System* effects);
    void Draw(projectile_instance_data * data);
};

class Charge_shot : public Player_ProjectileData
{
public:
    int Original_damage,Original_speed;
    int charge_state,penetration;
    Charge_shot(int damage,int speed);
    
    void Change_ChargeState(int state);
    void Draw(projectile_instance_data * data);
    //void Update(projectile_Instance * data);
    void On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects);
};

class full_auto_shot : public Player_ProjectileData
{
public:
    int Deviation[MAX_PROJECTILES];
    animated_sprite hitEffect;

    void Update(projectile_instance_data * data);
    void On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects);
    full_auto_shot(int damage,int speed,Vector2 size,Sound hitsound);
    ~full_auto_shot();
};

class Chaser_Shot : public Player_ProjectileData
{
private:
    trail_effect trail;
    visualEffects_System * effects;
    Enemy_Container * enemy_container;
    enemy_instance * selected_enemy[MAX_PROJECTILES];

    int chase_interval;//the legnth the projectile must travel before chasing
    int initial_movement[MAX_PROJECTILES]; //keep track of movement before chasing down enemies

    void findTarget(projectile_instance_data* data);
    bool validTarget(projectile_instance_data* data);
    void resetInitial_movement(projectile_instance_data* data);
public:
    Chaser_Shot(int damage, int speed, int chase_interval, Enemy_Container * enemy_container,visualEffects_System * effects);
    
    void Update(projectile_instance_data* data);
    void On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects);
};

class Explosive_Missle : public Player_ProjectileData
{
private:
    Explosion * explosion;
    Shaky_Camera * camera;
    visualEffects_System * effects;
    Projectile_Container * bullet_container;

    trail_effect trail;
    Sound hit_sfx;
public:
    Explosive_Missle(int damage,int speed,Shaky_Camera * camera,Projectile_Container * bullet_container,Enemy_Container * enemy_container,visualEffects_System * effects); 
    ~Explosive_Missle();
    void Update(projectile_instance_data* data);
    void On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects);
};

class Echo_Shot : public Player_ProjectileData
{
private:
    Echo_Explosion * echo_explosion;
    visualEffects_System * effects;
    Projectile_Container * bullet_container;

    trail_effect trail;
public:
    Echo_Shot(int damage,int speed,Projectile_Container * bullet_container,Enemy_Container * enemy_container,visualEffects_System * effects);
    void Update(projectile_instance_data* data);
    void On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects);
};

//----------------------------------------------------------------------------------------------------------
// Explosion 
//----------------------------------------------------------------------------------------------------------

/*
#define max_explosions 10 // few numbers since explosion are not something that will happen frequently

class Explosion : public Player_ProjectileData
{
protected:
    Enemy_Container * enemy_container;
    visualEffects_System * effects;
    animated_sprite * explosion_Animation;
    float radius;
    int activation_frame; //which frame of the explosion animation will deal Damage

    int active_instances[max_explosions]; // -1 means there is no active instance there
    Sprite_Instance * anim_instances[max_explosions];
    
    void Init_Instance(projectile_instance_data* data);
    void Deactive_Instance(int index);
    virtual void AOE_damage(projectile_instance_data* data);
public:
    //Explosion(Enemy_Container * enemy_container,visualEffects_System * effects,int damage,int radius,animated_sprite * Anim,int activation_frame);
    Explosion(Enemy_Container * enemy_container,visualEffects_System * effects);
    void Set_ExplosionData(int damage,int radius,int activation_frame);
    void Set_ExplosionAnimation(const char * texture_dir,int width, int height,int total_frames,int fps);
    ~Explosion();

    virtual void Update(projectile_instance_data* data);
    virtual void On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects);
    virtual void Draw(projectile_instance_data* data);
};

class Echo_Explosion : public Explosion
{
private:
    Projectile_Container * bullet_container;
public:
    //Echo_Explosion(Projectile_Container * bullet_container,Enemy_Container * enemy_container,visualEffects_System * effects,int damage,float radius,animated_sprite * Anim,int activation_frame);
    void AOE_damage(projectile_instance_data* data);
};


//Needs Implementation
class Explosive_Missle : public Player_ProjectileData
{
private:
    Explosion * explosion;
    int trail_interval,trail_progress;
    Shaky_Camera * camera;
    visualEffects_System * effects;
    Projectile_Container * bullet_container;

    Sound hit_sfx;
public:
    Explosive_Missle(int damage,int speed,Shaky_Camera * camera,Projectile_Container * bullet_container,Enemy_Container * enemy_container,visualEffects_System * effects); 
    void On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects);
};

*/