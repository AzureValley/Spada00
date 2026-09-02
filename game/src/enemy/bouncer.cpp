#include "enemy/enemy_data_list.h"
#include "resolution.h"

bouncer::bouncer(int hp,int speed) : enemy_data(80,54,hp,speed)
{
    category = MEDIUM;

    this->spriteSheet.set_spritesheet(LoadTexture("resources/EnemySprites/bouncer.png"),80,54,2,8,true);
    this->spriteSheet.Playing = true;

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        movement_direction[i].x = 0.0f;
        movement_direction[i].y = 0.0f;
    }
    
}

void bouncer::Update(enemy_instance_data * data)
{
    if (movement_direction[data->ID].x == 0)
    {
        movement_direction[data->ID].x = -0.5f;

        int rand_num = GetRandomValue(0,1);
        if (rand_num > 0)
        {
            movement_direction[data->ID].y = 0.5f;
        }else
        {
            movement_direction[data->ID].y = -0.5f;
        }
    }

    data->hitbox.x += speed*movement_direction[data->ID].x;
    data->hitbox.y += speed*movement_direction[data->ID].y;

    //checking x Axis
    if (data->hitbox.x <= 0 || (data->hitbox.x + data->hitbox.width) >= (InitialWidth+100))
    {
        movement_direction[data->ID].x = -movement_direction[data->ID].x;
    }
    
    //checking y Axis
    if (data->hitbox.y <= 0 || (data->hitbox.y + data->hitbox.height) >= InitialHeight)
    {
        movement_direction[data->ID].y = -movement_direction[data->ID].y;
    }
    
}

void bouncer::Take_Damage(enemy_instance_data * data, int amount)
{
    enemy_data::Take_Damage(data,amount);
    if (data->Hp < 0)
    {
        movement_direction[data->ID] = (Vector2){0,0};
    }
    
}