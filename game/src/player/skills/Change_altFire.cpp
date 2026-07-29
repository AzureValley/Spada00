#include "player/player_skills/alt_fire.h"
#include "iostream"

Change_altFire::Change_altFire(Texture2D Icon, int Sp_Cost, int Cost)
{
    this->Icon = Icon;
    this->Sp_Cost = Sp_Cost;
    this->Cost = Cost;
    this->alt_shot = nullptr;
    this->Active = false;

    this->usage = AVAILABLE;
}

void Change_altFire::set_altShot(unsigned int Ammo,float shot_interval, Sound sound_effect)
{
    this->alt_shot = new Alternate_Shooting();
    this->alt_shot->Init(Ammo,shot_interval,sound_effect);
}

void Change_altFire::set_altShot(Alternate_Shooting * alt_shot)
{
    this->alt_shot = alt_shot;
}

void Change_altFire::add_Animation(animated_sprite * sprite, int x, int y)
{
    animation.push_back(sprite);
    anim_position.push_back((Vector2){0,0});
    position_adjustment.push_back((Vector2){x,y});
}

void Change_altFire::play_Animation(visualEffects_System * effects)
{
    for (int i = 0; i < animation.size(); i++)
    {
        effects->add(animation[i],&anim_position[i]);
        //animation[i]->Playing = true;
        //std::cout << "\nPlaying: " << i << " position: " << anim_position[i].y;
    }
}

void Change_altFire::Activate(Player_Data *data,Player_References *references)
{
    if (data->Current_Sp >= Sp_Cost)
    {
        data->Current_Sp -= Sp_Cost;
        if (data->shooting_component.alt_shot == this->alt_shot && this->alt_shot->current_Ammo > 0)
        {
            this->alt_shot->Reload();
            
        this->Active = true;
        }
        else
        {
            if (data->shooting_component.alt_shot != nullptr)
            {
                data->shooting_component.alt_shot->current_Ammo = 0;
            }
            
            data->shooting_component.alt_shot = this->alt_shot;
            this->alt_shot->Reload();
            this->play_Animation(references->effects);
            this->Active = true;
        }
    }
    
}

void Change_altFire::Update(Player_Data *data,Player_References *references)
{
    if (Active)
    {
        for (int i = 0; i < anim_position.size(); i++)
        {
            anim_position[i] = Vector2Add(data->GetPosition(),position_adjustment[i]);
            //std::cout << "\n" << anim_position[i].y;
        }
        

        if (this->alt_shot->current_Ammo <= 0){Deactivate();}
    }
}

void Change_altFire::Deactivate()
{
    this->Active = false;
    
    for (animated_sprite* sprite : animation)
    {
        sprite->Playing = false;
        //std::cout << "ded\n";
    }
}

void Change_altFire::reset()
{
    this->alt_shot->current_Ammo = 0;
    Player_Skill::reset();
    Deactivate();
}

/*
Change_altFire::Change_altFire(Shooting_Action * shooting_action,Texture2D Icon,int ammo,int Sp_Cost,int Cost)
{
    this->shooting_action = shooting_action;
    this->Icon = Icon;
    this->ammo = ammo;
    this->Sp_Cost = Sp_Cost;
    this->Cost = Cost;
}

Change_altFire::Change_altFire(Texture2D Icon,int ammo,int Sp_Cost,int Cost)
{
    this->Icon = Icon;
    this->ammo = ammo;
    this->Sp_Cost = Sp_Cost;
    this->Cost = Cost;
}

void Change_altFire::set_ShootingAction(Shooting_Action * shooting_action)
{
    this->shooting_action = shooting_action;
}

void Change_altFire::add_Animation(animated_sprite * sprite, int x, int y)
{
    animations.push_back(sprite);
    animation_Position.push_back((Vector2){x,y});
}

bool Change_altFire::is_animActive(Player_Data * data)
{
    return (data->shooting_component.alternate_bullet == shooting_action 
        && data->shooting_component.alt_bullet_ammo > 0);

    //return (data->shooting_component.alt_bullet_ammo > 0 && data->shooting_component.alternate_bullet == shooting_action);
}

void Change_altFire::Activate(Player_Data *data,Player_References *references)
{
    data->shooting_component.Insert_altFire(this->shooting_action,this->ammo);
    std::cout << "YOOOOO";
    references->effects->add(animations[0]);
}

void Change_altFire::Update(Player_Data *data,Player_References *references)
{
    
    if (is_animActive(data))
    {
        for (int i = 0; i < animations.size(); i++)
        {
            animations[i]->position = Vector2Add(data->GetPosition(),animation_Position[i]);
        }
    }else
    {
        for (animated_sprite* anim : animations)
        {
            anim->Playing = false;
        }
    }
    
}
*/