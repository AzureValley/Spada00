#include "player/player_skills/miscelaneous.h"

TimeStop::TimeStop(bool *timeControl_Flag,int Sp_Cost,int Credit_Cost)
{
    this->Sp_Cost = Sp_Cost;
    this->Cost = Credit_Cost;
    Icon = LoadTexture("resources/PlayerSprites/TimeStop_Icon.png");
    TimeStop_Circle.set_spritesheet(LoadTexture("resources/PlayerSprites/Time_Stop_Effect.png"),192,192,6,1,false);
    this->timeControl_Flag = timeControl_Flag;
}

void TimeStop::Activate(Player_Data *data,Player_References *references)
{
    if (!TimeStop_Circle.Active() && data->Current_Sp >= Sp_Cost)
    {
        references->effects->add(&TimeStop_Circle);
        *timeControl_Flag = true;
        data->Current_Sp -= Sp_Cost;
    }
}

void TimeStop::Update(Player_Data *data,Player_References *references)
{
    TimeStop_Circle.set_position(data->GetPosition().x + 5,data->GetPosition().y);
    if (!TimeStop_Circle.Active())
    {
        *timeControl_Flag = false;
    }
}