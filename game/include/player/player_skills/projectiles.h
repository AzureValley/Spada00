#pragma once
#include "player/player_skills.h"

class specialProjectile_Shot : public Player_Skill
{
private:
    animated_sprite * animation;
    int shoot_frame,bullet_pos,anim_pos;
    projectile_data * bullet;
    bool bullet_shot;
    Sound shoot_sound;

    void shoot(Projectile_Container * proj_container,int pos_x,int pos_y);
public:
    specialProjectile_Shot(const char * icon_directory,int bullet_pos,int anim_pos,int Sp_Cost,int Credit_Cost);
    
    void set_ProjData(projectile_data * bullet);
    void set_SoundEffect(const char * sound_dir);
    void set_Animation(const char * texture_dir,int width,int height,int total_frames,float fps,int shoot_frame);
    ~specialProjectile_Shot();

    void Activate(Player_Data *data,Player_References *references);
    void Update(Player_Data *data,Player_References *references);
};

class Power_Shot : public Player_Skill
{
public:
    animated_sprite sigil;
    Power_Shot_bullet * bullet;
    bool activated,bullet_shot;
    Sound shoot_sound,hit_sound;

    void Activate(Player_Data *data,Player_References *references);
    void Update(Player_Data *data,Player_References *references);

    Power_Shot(Shaky_Camera * camera,visualEffects_System * effects, int Sp_Cost, int Credit_Cost);
    ~Power_Shot();
};

class Charge_Shot : public Player_Skill
{
private:
    int charge_state;
    Cooldown charge_time;
    animated_sprite charging[3];
    Charge_shot * shot;
    Sound soundEffect;
public:
    void Activate(Player_Data *data,Player_References *references);
    void onHold(Player_Data *data,Player_References *references);
    void onRelease(Player_Data *data,Player_References *references);
    void Update(Player_Data *data,Player_References *references);
    Charge_Shot(int Sp_Cost,int Credit_Cost);
    ~Charge_Shot();
};