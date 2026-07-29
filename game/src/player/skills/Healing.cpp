#include "player/player_skills/healing.h"

Insta_Healing::Insta_Healing(int heal_amount,int Sp_Cost,int Cost)
{
    this->Sp_Cost = Sp_Cost;
    this->Cost = Cost;
    this->Icon = LoadTexture("resources/PlayerSprites/Insta Heal Icon.png");
    this->heal_amount = heal_amount;
    this->healing_anim.set_spritesheet(LoadTexture("resources/PlayerSprites/Instant Heal.png"),128,128,17,15,false);
    this->activated = false;
    this->healed = false;
    this->sound_effect = LoadSound("resources/audio/insta_heal.wav");

    this->description[0] = "Repair the SpaceShip integrity";
}

void Insta_Healing::Activate(Player_Data *data,Player_References *references)
{
    if (!activated && data->Current_Sp >= Sp_Cost && data->Current_Hp < data->Max_Hp)
    {
        this->activated = true;
        data->Current_Sp -= Sp_Cost;
        references->effects->add(&healing_anim);
        PlaySound(sound_effect);
    }
}

void Insta_Healing::Update(Player_Data *data,Player_References *references)
{
    if (activated)
    {
        healing_anim.position = data->GetPosition();
        if (!healed && healing_anim.current_frame == 12)
        {
            data->Increase_Health(heal_amount);
            healed = true;
        }
        if (!healing_anim.Active())
        {
            this->healed = false;
            this->activated = false;
        }
    }
}