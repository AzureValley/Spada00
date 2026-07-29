#include "player/player_skills.h"

Dash::Dash(animated_sprite * original_spritesheet,int Sp_Cost,int Credit_Cost) 
{
    this->Sp_Cost = Sp_Cost;
    Cost = Credit_Cost;
    speed_boost = 7;
    Dash_duration.Set_Timer(0.25,false);
    Invul_Duration.Set_Timer(0.75,false);
    active = false;
    this->Icon = LoadTexture("resources/dash_skill_Icon.png");
    this->soundEffect = LoadSound("resources/audio/flaunch.wav");

    this->original_spritesheet = original_spritesheet;
    portal = new animated_sprite(LoadTexture("resources/portal_movement.png"),84,52,7,26,false);
    hyper_boost = new animated_sprite(LoadTexture("resources/hyper_boost.png"),120,52,4,50,false);

    this->description[0] = "Gain a Massive Speed Boost and invulnerability temporarily";
}

Dash::~Dash()
{
    UnloadTexture(this->Icon);
    UnloadSound(this->soundEffect);
}

void Dash::Activate(Player_Data *data,Player_References *references)
{
    if (!active && data->Current_Sp >= Sp_Cost)
    {
        data->Current_Sp -= Sp_Cost;
        active = true;
        speed_boosted = false;
        hyper_boost->Reset();
        portal->Reset();
        Dash_duration.Reset();
        Invul_Duration.Reset();
        data->visible = true;
        data->sprite_sheet = this->hyper_boost;
        data->vul_state = INVICIBLE;
    }
}

void Dash::Update(Player_Data *data,Player_References *references)
{
    if (active)
    {
        if (!hyper_boost->Active() && !speed_boosted)
        {
            speed_boosted = true;
            data->Speed += speed_boost;
            data->sprite_sheet = portal;
            PlaySound(this->soundEffect);
        }else if(!portal->Active())
        {
            data->Speed -= speed_boost;
            references->camera->Shake_It_Baby(2,2);
            active = false;
            data->vul_state = VULNERABLE;
            data->sprite_sheet = original_spritesheet;
            hyper_boost->Reset();
            portal->Reset();
        }
        
    }
}
