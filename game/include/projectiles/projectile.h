#pragma once
#include "raylib.h"
#include "raymath.h"
#include "animation.h"
#include "resolution.h"
#define MAX_PROJECTILES 50
#define DISPLAY_BULLET_HITBOXES false
/*
    Using something Similar to a Fly Weight Pattern
    Each projectile Instance is just a simple struct
    their texture,sounds and other behaviours is by a Behaviour Class
*/
enum affiliation
{
    PLAYER,
    ENEMY
};

struct projectile_instance_data
{
    Rectangle hitbox;
    Vector2 direction;
    bool active;
    int ID;
    float angle;
    affiliation affi; 

    Vector2 getCenter();
};

class projectile_data // Base class interface
{
public:
    affiliation affiliation;
    Vector2 size;
    Texture2D texture;
    Vector2 default_direction;

    float default_angle;
    int speed;
    int damage;
    projectile_data(Texture2D texture,int damage, int speed,Vector2 size);
    projectile_data(int damage,int speed,Vector2 size);
    virtual ~projectile_data();

    virtual void Update(projectile_instance_data* data);
    virtual void On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects);
    virtual void Draw(projectile_instance_data* data);
};

class projectile_Instance
{
public:
    projectile_data *behaviour_data;
    projectile_instance_data data;

    projectile_Instance();
    ~projectile_Instance();

    void Set_Data(projectile_data* behaviour_data);
    void Set_Position(int x_pos,int y_pos);
    void On_Hit_Effect(visualEffects_System * effects);
    void Draw();
    void Update();
};

class Projectile_Container
{
private:
    projectile_Instance instances[MAX_PROJECTILES];
public:
    Projectile_Container();
    ~Projectile_Container();

    projectile_Instance* get_instance(int index);
    projectile_instance_data* get_data(int index);
    projectile_data* get_behaviour_data(int index);
    void add_projectile(projectile_data* data,Vector2 position,int angle,Vector2 direction);
    void add_projectile(projectile_data* data,Vector2 position);
    void add_projectile(projectile_data* data,int x_pos,int y_pos);
    void Update();
    void Draw();    
    void Clear();
};

//Purely visual Effect
//not all of projectiles will use it so i decided to make it a struct outside of the base projectile class
struct trail_effect
{
    animated_sprite trail_sprite;
    int trail_interval;
    int trail_progress[MAX_PROJECTILES];

    void set_trail(const char * texture_dir,int width,int height,int frames,int fps,float interval);
    ~trail_effect();

    void Update(int bullet_speed,projectile_instance_data data, visualEffects_System * effects);
    void Update(int bullet_speed,int bullet_id,Vector2 position, visualEffects_System * effects);
};
