#include "player/player_skills.h"

Charge_Shot::Charge_Shot(int Sp_Cost,int Credit_Cost)
{
    this->Sp_Cost = Sp_Cost;
    this->Cost = Credit_Cost;
    charge_time.Set_Timer(1.5,false);
    this->soundEffect = LoadSound("resources/audio/rlaunch.wav");
    this->Icon = LoadTexture("resources/PlayerSprites/Charge_Shot_Icon.png");
    charging[0].set_spritesheet(LoadTexture("resources/PlayerSprites/Charge_Shot_Windup.png"),64,64,8,10,true);
    charging[1].set_spritesheet(LoadTexture("resources/PlayerSprites/Charge_Shot_Windup2.png"),64,64,8,12,true);
    charging[2].set_spritesheet(LoadTexture("resources/PlayerSprites/Charge_Shot_Windup3.png"),64,64,4,10,true);
    charge_state = 1;
    shot = new Charge_shot(2,5);

    this->description[0] = "Hold to build up Potency, then release for a devasting projectile";
}

Charge_Shot::~Charge_Shot()
{
    UnloadTexture(this->Icon);
    delete shot;
    std::cout << ">> Charge Shot Cleanup \n";
}

void Charge_Shot::Activate(Player_Data *data,Player_References *references)
{
    if (data->Current_Sp >= Sp_Cost)
    {
        references->effects->add(&charging[0]);
        data->can_shoot = false;
    }
    
}

void Charge_Shot::onHold(Player_Data *data,Player_References *references)
{
    if (data->Current_Sp >= Sp_Cost)
    {
        if (charge_time.Is_Active() && charge_state < 3)
        {
            charge_state++;
            charge_time.Reset();
            if (charge_state == 2)
            {
                charging[0].Playing = false;
                //charging[1].Playing = true;
                references->effects->add(&charging[1]);
            }
            else if(charge_state == 3)
            {
                charging[1].Playing = false;
                //charging[2].Playing = true;
                references->effects->add(&charging[2]);
            }
        }
        charge_time.Update();
        charging[charge_state - 1].position = data->GetPosition();
        charging[charge_state - 1].position.x += 64;
    }
    
}

void Charge_Shot::onRelease(Player_Data *data,Player_References *references)
{
    if (charge_state > 1)
    {
        data->Current_Sp -= Sp_Cost;
        shot->Change_ChargeState(charge_state);
        references->bullet_container->add_projectile(shot,data->GetPosition().x + 64,data->GetPosition().y);
        PlaySound(this->soundEffect);
        if (charge_state >= 3){references->camera->Shake_It_Baby(5,3);}
    }
    
    for (int i = 0; i < 3; i++){charging[i].Playing = false;}
    
    charge_time.Reset();
    data->can_shoot = true;
    charge_state = 1;
}

void Charge_Shot::Update(Player_Data *data,Player_References *references){}