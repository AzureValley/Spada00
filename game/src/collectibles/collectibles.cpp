#include "collectibles/collectibles.h"


Collectible_Behaviour::Collectible_Behaviour()
{
    Movement = (Vector2){0,0};
}

Collectible_Behaviour::~Collectible_Behaviour(){}

//Default Drawing Method for behaviours
void Collectible_Behaviour::Draw(Rectangle destination)
{
    DrawTexture(this->texture,destination.x,destination.y,WHITE);
}

//Instance Methods
void Collectible_Instance::Player_Interaction(Player* Player)
{
    this->behaviour->Player_Interaction(Player,&this->active);
    //this->active = false;
}

Collectible_Instance::Collectible_Instance()
{
    this->active = false;
    this->behaviour = nullptr;
    this->hitbox = Rectangle{0,0,0,0};
}

Collectible_Instance::~Collectible_Instance(){}

Rectangle Collectible_Instance::Get_Hitbox()
{
    return this->hitbox;
}

void Collectible_Instance::Set_Position(Vector2 position)
{
    this->hitbox.x = (position.x - (hitbox.width/2));
    this->hitbox.y = (position.y - (hitbox.height/2));
}

void Collectible_Instance::Move(Vector2 position)
{
    this->hitbox.x += position.x;
    this->hitbox.y += position.y;
}

void Collectible_Instance::Set_Behaviour(Collectible_Behaviour* behaviour)
{
    this->behaviour = behaviour;
    this->hitbox.width = behaviour->size.x;
    this->hitbox.height = behaviour->size.y;
}

void Collectible_Instance::Draw()
{
    this->behaviour->Draw(hitbox);
}
//Container Methods
int Collectible_Container::add_Intances(Collectible_Behaviour* Behaviour,Vector2 Position)
{
    for (int i = 0; i < MAX_COLLECTIBLES; i++)
    {
        if (!Instances[i].active)
        {
            Instances[i].active = true;
            Instances[i].Set_Behaviour(Behaviour);
            Instances[i].Set_Position(Position);
            return i;
        }   
    }
    return -1;   
}

void Collectible_Container::Draw()
{
    for (int i = 0; i < MAX_COLLECTIBLES; i++)
    {
        if (Instances[i].active)
        {
            Instances[i].Draw();
            Instances[i].Move(Instances[i].behaviour->Movement);
        }
    }
}

void Collectible_Container::Clear()
{
    for (int i = 0; i < MAX_COLLECTIBLES; i++)
    {
        Instances[i].active = false;
    }
    
}