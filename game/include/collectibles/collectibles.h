#pragma once
#include "raylib.h"
#include "player/player.h"
#define MAX_COLLECTIBLES 20

class Collectible_Behaviour
{
public:
    Texture2D texture;
    Vector2 size;
    Vector2 Movement; // defaults to (0,0)

    virtual void Player_Interaction(Player* Player,bool *active) = 0;

    Collectible_Behaviour();
    ~Collectible_Behaviour();

    virtual void Draw(Rectangle destination);
};

class Collectible_Instance
{
protected:
    Rectangle hitbox;
public:
    Collectible_Behaviour* behaviour;
    bool active;
    virtual void Player_Interaction(Player* Player);

    Collectible_Instance();
    ~Collectible_Instance();

    Rectangle Get_Hitbox();
    void Set_Position(Vector2 position);
    void Move(Vector2 position);
    void Set_Behaviour(Collectible_Behaviour* behaviour);
    void Draw();
};

struct Collectible_Container
{
    Collectible_Instance Instances[MAX_COLLECTIBLES];
    
    int add_Intances(Collectible_Behaviour* Behaviour,Vector2 Position);
    void Draw();
    void Clear();
};


