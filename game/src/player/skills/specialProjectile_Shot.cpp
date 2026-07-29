#include "player/player_skills/projectiles.h"

specialProjectile_Shot::specialProjectile_Shot(const char * icon_directory,int bullet_pos,int anim_pos,int Sp_Cost,int Credit_Cost)
{
    this->Icon = LoadTexture(icon_directory);
    this->shoot_frame = 0;
    this->bullet = nullptr;
    this->animation = nullptr;
    this->bullet_pos = bullet_pos;
    this->anim_pos = anim_pos;
    this->Sp_Cost = Sp_Cost;
    this->Cost = Credit_Cost;
}

specialProjectile_Shot::~specialProjectile_Shot()
{
    delete bullet;
    delete animation;
    UnloadSound(shoot_sound);
}

void specialProjectile_Shot::set_ProjData(projectile_data * bullet)
{
    this->bullet = bullet;
}

void specialProjectile_Shot::set_SoundEffect(const char * sound_dir)
{
    this->shoot_sound = LoadSound(sound_dir);
}

void specialProjectile_Shot::set_Animation(const char * texture_dir,int width,int height,int total_frames,float fps,int shoot_frame)
{
    this->animation = new animated_sprite(LoadTexture(texture_dir),width,height,total_frames,fps,false);
    this->shoot_frame = shoot_frame;
}

void specialProjectile_Shot::shoot(Projectile_Container * proj_container,int pos_x,int pos_y)
{
    proj_container->add_projectile(this->bullet,pos_x,pos_y);
    PlaySound(this->shoot_sound);
}

void specialProjectile_Shot::Activate(Player_Data *data,Player_References *references)
{
    if (data->Current_Sp >= Sp_Cost)
    {
        if (animation == nullptr)
        {
            shoot(references->bullet_container,data->GetPosition().x + bullet_pos,data->GetPosition().y);
            data->Current_Sp -= Sp_Cost;
        }else if (!animation->Active())
        {
            bullet_shot = false;
            animation->position.x = data->GetPosition().x + anim_pos;
            animation->position.y = data->GetPosition().y;
            references->effects->add(animation); 
            data->Current_Sp -= Sp_Cost;  
        }
    }
}

void specialProjectile_Shot::Update(Player_Data *data,Player_References *references)
{
    if (animation != nullptr && animation->Playing)
    {
        if (!bullet_shot && animation->current_frame == shoot_frame)
        {
            bullet_shot = true;
            shoot(references->bullet_container,animation->position.x + bullet_pos,animation->position.y);
        }
    }
}