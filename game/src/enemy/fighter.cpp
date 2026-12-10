#include "enemy/enemy_data_list.h"

#define idle_timer 1.7f
#define X_position_min 600
#define X_position_max 950

#define Y_position_min 90
#define Y_position_max 440

/*
    this enemies moves to the Randomly generate position then moves towards it,
    After reaching the destination, it will shot two projectiles
    then idle for a moment before generating a new destiny
*/

Vector2 random_position(int x_min,int x_max,int y_min,int y_max)
{
    Vector2 result;
    result.x = GetRandomValue(x_min,x_max);
    result.y = GetRandomValue(y_min,y_max);
    return result;
}

Fighter::Fighter(int hp,int speed,Projectile_Container * projContainer) : enemy_data(118,64,hp,speed)
{
    this->projContainer_ptr = projContainer;
    this->category = MEDIUM;

    bullet_texture = LoadTexture("resources/EnemySprites/small_enemy_projectile.png");
    this->bullet = new basic_bullet(bullet_texture,2,5,(Vector2){32,16},(Vector2){-1,0});

    this->spriteSheet.set_spritesheet(LoadTexture("resources/EnemySprites/Fighter.png"),118,64,4,8,true);
    this->spriteSheet.Playing = true;

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        timer[i].Set_Timer(idle_timer,true);
    }
    

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        target_position[i].x = 700;
        target_position[i].y = 300;
    }
    
}

void Fighter::Update(enemy_instance_data * data)
{
    if (timer[data->ID].Is_Active())
    {
        if (data->hitbox.x == target_position[data->ID].x && data->hitbox.y == target_position[data->ID].y)
        {
            timer[data->ID].Reset();
            target_position[data->ID] = random_position(X_position_min,X_position_max,Y_position_min,Y_position_max);
            projContainer_ptr->add_projectile(bullet,(Vector2){data->hitbox.x+8,data->hitbox.y+14},180,(Vector2){-1,0});
            projContainer_ptr->add_projectile(bullet,(Vector2){data->hitbox.x+8,data->hitbox.y+48},180,(Vector2){-1,0});
        }
        else
        {
            Vector2 aux = Vector2MoveTowards((Vector2){data->hitbox.x,data->hitbox.y},target_position[data->ID],speed);
            data->hitbox.x = aux.x;
            data->hitbox.y = aux.y;
        } 
    }

    timer[data->ID].Update();
    
}

