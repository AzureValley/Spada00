#pragma once
#include "raylib.h"
#include "raymath.h"
#include "animation.h"
#include "projectiles/projectile.h"
#include "enemy/enemy.h"
#include <vector>

/*
    The Way im implementing Explosions is that they are considered a projectile
    This way i don't need to Create an "Explosion Handler"
    thus re-using the projectile Logic
*/

struct Explosion_Instance
{
    bool active;
    int ID;
    Sprite_Instance * anim_data;

    Explosion_Instance();

    void activate(int Instance_ID, Sprite_Instance * anim_data);
    void de_activate();
    bool can_Explode(int activation_frame);
};


class Explosion : public projectile_data
{
protected:
    Enemy_Container * enemy_container;
    visualEffects_System * effects;
    animated_sprite * explosion_Animation;
    float radius;
    int explosion_dmg,activation_frame; //which frame of the explosion animation will deal Damage

    std::vector<Explosion_Instance> explosion_instances;
    
    void Init_Instance(projectile_instance_data* data);
    //void Deactive_Instance(int index);
    virtual void AOE_damage(projectile_instance_data* data);
public:
    //Explosion(Enemy_Container * enemy_container,visualEffects_System * effects,int damage,int radius,animated_sprite * Anim,int activation_frame);
    Explosion(int Max_Explosions,Enemy_Container * enemy_container,visualEffects_System * effects);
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
    Echo_Explosion(int Max_Explosions,Projectile_Container * bullet_container,Enemy_Container * enemy_container,visualEffects_System * effects);
    //Echo_Explosion(Projectile_Container * bullet_container,Enemy_Container * enemy_container,visualEffects_System * effects,int damage,float radius,animated_sprite * Anim,int activation_frame);
    void AOE_damage(projectile_instance_data* data);
};