#include "raylib.h"
#include "raymath.h"
#include "projectiles/projectile.h"

Vector2 projectile_instance_data::getCenter()
{
    return (Vector2){hitbox.x+(hitbox.width/2),hitbox.y+(hitbox.height/2)};
}
//-------------------------------------------------------------------------------------------------------
//Projectile Player_Data methods
//-------------------------------------------------------------------------------------------------------
projectile_data::projectile_data(Texture2D texture,int damage, int speed,Vector2 size)
{
    this->texture = texture;
    this->damage = damage;
    this->speed = speed;
    this->size = size;
    default_angle = 0;
}

projectile_data::projectile_data(int damage,int speed,Vector2 size)
{
    this->damage = damage;
    this->speed = speed;
    this->size = size; 
    default_angle = 0;
}

projectile_data::~projectile_data()
{
    //UnloadTexture(this->texture);
    printf("\n > Base Class unload");
}

void projectile_data::Update(projectile_instance_data* data)
{
    data->hitbox.x += this->speed*data->direction.x;
    data->hitbox.y -= this->speed*data->direction.y;
    /*
    if ((data->hitbox.x + data->hitbox.width) < 0 || data->hitbox.x > (GetScreenWidth() + 200))
    {
        data->active = false;
    }
    */
    if (!CheckCollisionRecs(data->hitbox,(Rectangle){0,0,InitialWidth,InitialHeight}))
    {
        data->active = false;
    }
    
}

void projectile_data::On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects)
{
    data->active = false;
}

void projectile_data::Draw(projectile_instance_data* data)
{
    //DrawTexture(this->texture,data->hitbox.x,data->hitbox.y,WHITE);
    //DrawTextureEx(this->texture,(Vector2){data->hitbox.x,data->hitbox.y},data->angle,1,WHITE);
    DrawTexturePro(texture,
        (Rectangle){0,0,data->hitbox.width,data->hitbox.height},
        (Rectangle){data->hitbox.width/2 + data->hitbox.x,data->hitbox.height/2 + data->hitbox.y,data->hitbox.width,data->hitbox.height},
        (Vector2){data->hitbox.width/2,data->hitbox.height/2},
        data->angle,
        WHITE);
    if (DISPLAY_BULLET_HITBOXES == true)
    {
        DrawRectangleLinesEx(data->hitbox,1,RED);
    }
}
//-------------------------------------------------------------------------------------------------------
//Projectile Instance methods
//-------------------------------------------------------------------------------------------------------
projectile_Instance::projectile_Instance()
{
    data.active = false;
    behaviour_data = nullptr;
}

projectile_Instance::~projectile_Instance(){}

void projectile_Instance::Set_Data(projectile_data* behaviour_data)
{
    this->behaviour_data = behaviour_data;
    this->data.hitbox.width = behaviour_data->size.x;
    this->data.hitbox.height = behaviour_data->size.y;
    this->data.direction = behaviour_data->default_direction;
    this->data.angle = behaviour_data->default_angle;
    this->data.affi = behaviour_data->affiliation;
}

void projectile_Instance::Set_Position(int x_pos,int y_pos)
{
    this->data.hitbox.x = x_pos - (data.hitbox.width/2);
    this->data.hitbox.y = y_pos - (data.hitbox.height/2);
}

void projectile_Instance::On_Hit_Effect(visualEffects_System * effects){
    behaviour_data->On_Hit_Effect(&data,effects);
}

void projectile_Instance::Draw()
{
    behaviour_data->Draw(&data);
}

void projectile_Instance::Update()
{
    behaviour_data->Update(&data);
}
//-------------------------------------------------------------------------------------------------------
//Projectile Container Methods
//-------------------------------------------------------------------------------------------------------
Projectile_Container::Projectile_Container()
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        this->instances[i].data.ID = i;
    }
}

Projectile_Container::~Projectile_Container(){}

projectile_Instance* Projectile_Container::get_instance(int index)
{
    return &instances[index];
}

projectile_instance_data* Projectile_Container::get_data(int index)
{
    return &instances[index].data;
}

projectile_data* Projectile_Container::get_behaviour_data(int index)
{
    return instances[index].behaviour_data;
}

void Projectile_Container::add_projectile(projectile_data* data, Vector2 position)
{
    this->add_projectile(data,position.x,position.y);
}

void Projectile_Container::add_projectile(projectile_data* data,int x_pos,int y_pos)
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        if (!this->instances[i].data.active)
        {
            instances[i].Set_Data(data);
            instances[i].Set_Position(x_pos,y_pos);
            instances[i].data.active = true;
            instances[i].data.affi = data->affiliation;
            break;
        }
    }
}

void Projectile_Container::add_projectile(projectile_data* data,Vector2 position,int angle,Vector2 direction)
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        if (!this->instances[i].data.active)
        {
            instances[i].Set_Data(data);
            instances[i].Set_Position(position.x,position.y);
            instances[i].data.angle = angle;
            instances[i].data.direction = direction;
            instances[i].data.affi = data->affiliation;
            instances[i].data.active = true;
            break;
        }
    }
}

void Projectile_Container::Draw()
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        if (instances[i].data.active)
        {
            instances[i].Draw();
        }
    }
}

void Projectile_Container::Clear()
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        instances[i].data.active = false;
    }
}

void Projectile_Container::Update()
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        if (instances[i].data.active)
        {
            instances[i].Update();
        }
    }
}
//-------------------------------------------------------------------------------------------------------
//Trail Effect Methods
//-------------------------------------------------------------------------------------------------------
void trail_effect::set_trail(const char * texture_dir,int width,int height,int frames,int fps,float interval)
{
    this->trail_sprite.set_spritesheet(LoadTexture(texture_dir),width,height,frames,fps,false);
    this->trail_interval = interval;
    std::fill_n(trail_progress,MAX_PROJECTILES,0);
    
}

trail_effect::~trail_effect()
{
    //this->trail_sprite.~animated_sprite();
}

void trail_effect::Update(int bullet_speed,projectile_instance_data data, visualEffects_System * effects)
{
    if (trail_progress[data.ID] < trail_interval)
    {
        trail_progress[data.ID] += bullet_speed;
    }else
    {
        effects->add(&trail_sprite,data.getCenter());
        //effects->add(&trail_sprite,(Vector2){data.hitbox.x,data.hitbox.y});
        trail_progress[data.ID] = 0;
    }
}

void trail_effect::Update(int bullet_speed,int bullet_id,Vector2 position, visualEffects_System * effects)
{
    if (trail_progress[bullet_id] < trail_interval)
    {
        trail_progress[bullet_id] += bullet_speed;
    }else
    {
        effects->add(&trail_sprite,position);
        trail_progress[bullet_id] = 0;
    }
}
