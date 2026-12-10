#include "player/player_skills/miscelaneous.h"

Deflect::Deflect(int Sp_Cost, int Credit_Cost)
{
    this->Sp_Cost = Sp_Cost;
    this->Cost = Credit_Cost;

    timer.Set_Timer(1.0,false);

    this->Icon = LoadTexture("resources/PlayerSprites/Reflect_Barrier_Icon.png");
    animation.set_spritesheet(LoadTexture("resources/PlayerSprites/Reflect_Barrier.png"),128,128,6,10,true);
}

void Deflect::Activate(Player_Data *data,Player_References *references)
{
    if (data->Current_Sp >= Sp_Cost)
    {
        data->vul_state = INVICIBLE;
        data->can_shoot = false;
        references->effects->add(&this->animation);
    }
    
}

void Deflect::onHold(Player_Data *data,Player_References *references)
{
    if (data->Current_Sp >= Sp_Cost)
    {
        projectile_instance_data *aux;
        for (int i = 0; i < MAX_PROJECTILES; i++)
        {
            aux = references->bullet_container->get_data(i);
            if (aux->affi == ENEMY && CheckCollisionRecs(aux->hitbox,data->hitbox))
            {
                aux->affi = PLAYER;
                aux->direction = {1,0};
                aux->angle = 0;
            }
        }
        //Draining sp per_second
        timer.Update();
        if (timer.Is_Active())
        {
            data->Current_Sp -= Sp_Cost;
            timer.Reset();
        }
        
        animation.set_position(data->GetPosition().x,data->GetPosition().y);
    }else if (animation.Playing)
    {
        onRelease(data,references);//Forces On Release logic if player doesn't have enough Sp
    }
}

void Deflect::onRelease(Player_Data *data,Player_References *references)
{
    data->vul_state = VULNERABLE;
    data->visible = true; //to stop a bug with the invul frames logic
    data->can_shoot = true;
    animation.Playing = false;
    timer.Reset();
}

Deflect::~Deflect()
{
    UnloadTexture(Icon);
    //UnloadSound(sound_effect);
}
