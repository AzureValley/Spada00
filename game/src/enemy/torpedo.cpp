#include "enemy/enemy_data_list.h"
#include "resolution.h"
#include <iostream>

#define TORPEDO_DETECTION_RANGE 200

torpedo::torpedo(int hp,int speed,Player * player_reference) : enemy_data(64,64,hp,speed)
{
    category = SMALL;
    spriteSheet.set_spritesheet(LoadTexture("resources/EnemySprites/Torpedo.png"),64,64,6,10,true);
    spriteSheet.Playing = true;
    this->texture = LoadTexture("resources/EnemySprites/Torpedo_Launch.png");

    player_ptr = player_reference;
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        this->launched[i] = false;
        this->Direction[i] = (Vector2){-1,0};
    }
}

void torpedo::Reset_Direction(int ID)
{
    launched[ID] = false;
    Direction[ID] = (Vector2){-1,0};
}

void torpedo::Update(enemy_instance_data * data)
{
    if (launched[data->ID])
    {
        data->hitbox.x += Direction[data->ID].x * (speed*2);
        data->hitbox.y += Direction[data->ID].y * (speed*2);
    }else
    {
        data->hitbox.x += Direction[data->ID].x * speed;
        Vector2 center = (Vector2){data->hitbox.x + data->hitbox.width/2,data->hitbox.y + data->hitbox.height/2};
        if (CheckCollisionCircleRec(center,(float)TORPEDO_DETECTION_RANGE,player_ptr->Data.hitbox))
        {
            Direction[data->ID] = Vector2Normalize(Vector2Subtract(player_ptr->Data.GetPosition(),center));
            launched[data->ID] = true;
        }
    }

    if (data->hitbox.x <= 0 || (data->hitbox.x + data->hitbox.width) >= (InitialWidth+100) 
       || (data->hitbox.y <= 0 || (data->hitbox.y + data->hitbox.height) >= InitialHeight))
    {
        Reset_Direction(data->ID);
    }
}

void torpedo::Draw(enemy_instance_data data)
{
    if (launched[data.ID])
    {
        Vector2 center = (Vector2){data.hitbox.x + data.hitbox.width/2,data.hitbox.y + data.hitbox.height/2};

        float angle = ((Vector2Angle((Vector2){1,0},Direction[data.ID])*RAD2DEG)+180);
        DrawTexturePro(texture,(Rectangle){0,0,80,64},(Rectangle){center.x,center.y,80,64},(Vector2){data.hitbox.width/2,data.hitbox.height/2},angle,WHITE);
        //DrawRectangleLinesEx(data.hitbox,3,RED);
    }else
    {
        //DrawCircleLinesV((Vector2){data.hitbox.x + data.hitbox.width/2,data.hitbox.y + data.hitbox.height/2},TORPEDO_DETECTION_RANGE,RED);
        enemy_data::Draw(data);
    }
}

void torpedo::Take_Damage(enemy_instance_data * data, int amount)
{
    data->Hp -= amount;
    if (data->Hp <= 0)
    {
        Reset_Direction(data->ID);
    }
    
}

void torpedo::Reset()
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        this->launched[i] = false;
        this->Direction[i] = (Vector2){-1,0};
    }
}
