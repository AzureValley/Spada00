#include "raylib.h"
#include "collectibles/Behaviours.h"

//Health Drop
Health_Orb::Health_Orb(int amount,Vector2 size)
{
    this->texture = LoadTexture("resources/Health_Pickup.png");
    this->health_restore = amount;
    this->size = size;
    this->Movement = (Vector2){-1.0,0};
}

Health_Orb::~Health_Orb(){UnloadTexture(texture);}

void Health_Orb::Draw(Rectangle destination)
{
    DrawTexture(texture,destination.x,destination.y,WHITE);
    //DrawCircle(destination.x + (destination.width/2),destination.y + (destination.height/2),size.x,WHITE);
}

void Health_Orb::Player_Interaction(Player* Player,bool *active)
{
    Player->Data.Increase_Health(health_restore);
    /*
    Player->Data.Current_Hp += this->health_restore;
    if (Player->Data.Current_Hp > Player->Data.Max_Hp)
    {
        Player->Data.Current_Hp = Player->Data.Max_Hp;
    }
    */
    *active = false;
}

Money_Drop::Money_Drop()
{
    this->size = (Vector2){32,32};
    this->amount = 0;
    this->Movement = (Vector2){0,0};
}

Money_Drop::~Money_Drop(){}

void Money_Drop::Set_Amount(int amount)
{
    this->amount = amount;
}

void Money_Drop::Draw(Rectangle destination)
{
    DrawRectangleRec(destination,YELLOW);
}

void Money_Drop::Player_Interaction(Player* Player,bool *active)
{
    Player->Data.credits += this->amount;
    *active = false;
}

//Skill Drop
Skill_Pickup::Skill_Pickup()
{
    this->skill = nullptr;
    this->size = (Vector2){64,64};
    this->Movement = (Vector2){0,0};
}

void Skill_Pickup::set_skill(Player_Skill* skill)
{
    this->skill = skill;
}

void Skill_Pickup::Draw(Rectangle destination)
{
    if (skill != nullptr)
    {
        DrawTexture(skill->Icon,destination.x,destination.y,WHITE);
    }
    DrawRectangleLinesEx(destination,4,RED);
}

void Skill_Pickup::Player_Interaction(Player* Player,bool *active)
{
    for (int i = 0; i < 4; i++)
    {
        if (Player->Skills[i] == nullptr)
        {
            this->skill->usage = OWNED;
            Player->Skills[i] = this->skill;
            *active = false;
            break;
        }
    }
}
