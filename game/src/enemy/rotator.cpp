#include "raylib.h"
#include "enemy/enemy_data_list.h"

Rotator::Rotator(Texture2D texture, int hitbox_width, int hitbox_height, int hp, int speed)
 : enemy_data(texture,hitbox_width,hitbox_height,hp,speed)
{
    this->category = SMALL;
    this->collision_damage = 5;
    this->credit_reward = 2;
}

Rotator::~Rotator(){}

void Rotator::Draw(enemy_instance_data data)
{
    DrawTexturePro(
        this->texture,
        (Rectangle){0,0,texture.width,texture.height},
        (Rectangle){data.hitbox.width/2 + data.hitbox.x,data.hitbox.height/2 + data.hitbox.y,data.hitbox.width,data.hitbox.height},
        (Vector2){data.hitbox.width/2,data.hitbox.height/2},
        -(GetTime() * 180),
        data.color
    );
    if (DISPLAY_HITBOXES)
    {
        DrawRectangleLinesEx(data.hitbox,2,RED);
    }
    
}

void Rotator::Update(enemy_instance_data * data)
{
    data->hitbox.x -= speed;
}