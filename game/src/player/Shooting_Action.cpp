#include "player/Shooting_Action.h"


float randomFloat(float min, float max)
{
    return ((max - min) * ((float)rand() / RAND_MAX)) + min;
}
//--------------------------------------------------------------------------------------------------------------------
// Basic Shooting
//--------------------------------------------------------------------------------------------------------------------
Basic_Shooting::Basic_Shooting(){}
Basic_Shooting::Basic_Shooting(float shot_interval, Sound sound_effect)
{
    this->Init(shot_interval,sound_effect);
}

void Basic_Shooting::Init(float shot_interval, Sound sound_effect)
{
    this->shot_interval.Set_Timer(shot_interval,true);
    this->sound_effect = sound_effect;
}

void Basic_Shooting::add_bullet(projectile_data * bullet, int x_pos, int y_pos)
{
    bullets.push_back(bullet);
    position_adjustment.push_back((Vector2){x_pos,y_pos});
    angle_adjustment.push_back(0); //Defaults to zero
}

void Basic_Shooting::add_bullet(projectile_data * bullet,int angle, int x_pos, int y_pos)
{
    bullets.push_back(bullet);
    position_adjustment.push_back((Vector2){x_pos,y_pos});
    angle_adjustment.push_back(angle);
}

bool Basic_Shooting::shoot(Projectile_Container * bullet_container,Vector2 position)
{
    if (shot_interval.Is_Active())
    {
        for (int i = 0; i < bullets.size(); i++)
        {
            bullet_container->add_projectile(bullets[i],Vector2Add(position_adjustment[i],position),angle_adjustment[i],Vector2Rotate((Vector2){1,0},-angle_adjustment[i]*DEG2RAD));

        }
        SetSoundPitch(this->sound_effect,randomFloat(0.8,1.2));
        //printf("%f",randomFloat(0.8,1.2));
        PlaySound(this->sound_effect);
        shot_interval.Reset();
        return true;
    }
    return false;
}

//--------------------------------------------------------------------------------------------------------------------
// Alternate Shooting
//--------------------------------------------------------------------------------------------------------------------
Alternate_Shooting::Alternate_Shooting(){}
bool Alternate_Shooting::canShoot()
{
    return (current_Ammo > 0 && shot_interval.Is_Active());
}

void Alternate_Shooting::Init(unsigned int Ammo,float shot_interval,Sound sound_effect)
{
    Basic_Shooting::Init(shot_interval,sound_effect);
    this->Ammo = Ammo;
    this->current_Ammo = Ammo;
    this->standby = false;
}

bool Alternate_Shooting::shoot(Projectile_Container * bullet_container,Vector2 position)
{
    if (standby){/*Just do nothing LMAO*/}
    else if(Basic_Shooting::shoot(bullet_container,position))
    {
        current_Ammo--;
        return true;
    }
    return false;
}

void Alternate_Shooting::Reload(){current_Ammo = Ammo;}

//--------------------------------------------------------------------------------------------------------------------
// Deviating Alternate Shooting
//--------------------------------------------------------------------------------------------------------------------
void Deviating_Alternate_Shooting::set_DeviationRange(int min,int max)
{
    this->Min_deviation = min;
    this->Max_deviation = max;
}

bool Deviating_Alternate_Shooting::shoot(Projectile_Container * bullet_container,Vector2 position)
{
    for (int i = 0; i < angle_adjustment.size(); i++)
    {
        angle_adjustment[i] = GetRandomValue(Min_deviation,Max_deviation);
    }
    Alternate_Shooting::shoot(bullet_container,position);

    return false;
}
//--------------------------------------------------------------------------------------------------------------------
// Shooting Component
//--------------------------------------------------------------------------------------------------------------------

Shooting_Component::Shooting_Component()
{
    this->alt_shot = nullptr;
}

void Shooting_Component::Update_Timers()
{
    this->basic_shot.shot_interval.Update();
    if (alt_shot != nullptr)
    {
        this->alt_shot->shot_interval.Update();
    }
    
}

void Shooting_Component::shoot(Projectile_Container * bullet_container, Vector2 position)
{
    if (alt_shot == nullptr || alt_shot->current_Ammo <= 0)
    {
        basic_shot.shoot(bullet_container,position);
    }else
    {
        alt_shot->shoot(bullet_container,position);
    }
    
}

//Base class
/*
Shooting_Action::~Shooting_Action()
{
    delete bullet;
}

void Shooting_Action::update()
{
    this->shot_interval.Update();
}

Basic_Shot::Basic_Shot(){}
Basic_Shot::Basic_Shot(projectile_data * bullet, float shot_interval, Sound sound_effect, Vector2 position_adjustment)
{
    this->Init(bullet,shot_interval,sound_effect,position_adjustment);
}
Basic_Shot::Basic_Shot(float shot_interval, Sound sound_effect, Vector2 position_adjustment)
{
    this->Init(nullptr,shot_interval,sound_effect,position_adjustment);
}

//Basic Shot
void Basic_Shot::Init(projectile_data * bullet, float shot_interval, Sound sound_effect, Vector2 position_adjustment)
{
    this->bullet = bullet;
    this->shot_interval.Set_Timer(shot_interval,true);
    this->sound_effect = sound_effect;
    this->position_adjustment = position_adjustment;
}

bool Basic_Shot::shoot(Projectile_Container * bullet_container,Vector2 position)
{
    if (shot_interval.Is_Active())
    {
        Vector2 true_position = Vector2Add(position,position_adjustment);
        bullet_container->add_projectile(bullet,true_position.x,true_position.y);
        PlaySound(sound_effect);
        shot_interval.Reset();

        return true;
    }
    return false;
}

Shooting_Component::Shooting_Component()
{
    this->alternate_bullet = nullptr;
    this->alt_bullet_ammo = 0;
}

void Shooting_Component::shoot(Projectile_Container * bullet_container,Vector2 position)
{
    if (alt_bullet_ammo <= 0)
    {
        default_bullet.shoot(bullet_container,position);
    }else
    {
        if (alternate_bullet->shoot(bullet_container,position))
        {
            alt_bullet_ammo--;
        }
        
    }
}

void Shooting_Component::Update()
{
    if (alt_bullet_ammo <= 0)
    {
        default_bullet.update();
    }else
    {
        alternate_bullet->update();
    }
}

void Shooting_Component::Insert_altFire(Shooting_Action * shooting_action,int ammo)
{
    this->alternate_bullet = shooting_action;
    this->alt_bullet_ammo = ammo;
}
*/