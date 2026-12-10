#include "enemy/enemy_data_list.h"
#define quad_SHOT_TIMER 1.5f

quadShooter::quadShooter(int hp,int speed,Projectile_Container * projContainer) : enemy_data(128,128,hp,speed)
{
    category = MEDIUM;

    projContainer_ptr = projContainer;
    texture = LoadTexture("resources/EnemySprites/quadShooter.png");
    diagonal_texture = LoadTexture("resources/EnemySprites/quadShooter_diagonal.png");
    bullet_texture = LoadTexture("resources/EnemySprites/quadShooterProjectile.png");

    this->bullet = new basic_bullet(bullet_texture,3,7,(Vector2){32,32},(Vector2){0,0});
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        isDiagonal[i] = false;
        shot_timer[i].Set_Timer(quad_SHOT_TIMER,false);
    }
}

quadShooter::~quadShooter()
{
    UnloadTexture(bullet_texture);
    UnloadTexture(diagonal_texture);

    delete bullet;
}

void quadShooter::Update(enemy_instance_data * data)
{
    shot_timer[data->ID].Update();
    if (shot_timer[data->ID].Is_Active())
    {
        Vector2 center = (Vector2){data->hitbox.x+data->hitbox.width/2,data->hitbox.y+data->hitbox.height/2};

        if (isDiagonal[data->ID])
        {
            projContainer_ptr->add_projectile(this->bullet,Vector2Add(center,(Vector2){-32,-32}),135,(Vector2){-0.5,-0.5});
            projContainer_ptr->add_projectile(this->bullet,Vector2Add(center,(Vector2){32,-32}),45,(Vector2){0.5,-0.5});
            projContainer_ptr->add_projectile(this->bullet,Vector2Add(center,(Vector2){-32,32}),-135,(Vector2){-0.5,0.5});
            projContainer_ptr->add_projectile(this->bullet,Vector2Add(center,(Vector2){32,32}),-45,(Vector2){0.5,0.5});

            isDiagonal[data->ID] = false;
        }else
        {
            projContainer_ptr->add_projectile(this->bullet,Vector2Add(center,(Vector2){-50,0}),180,(Vector2){-1.0,0});
            projContainer_ptr->add_projectile(this->bullet,Vector2Add(center,(Vector2){50,0}),0,(Vector2){1.5,0});
            projContainer_ptr->add_projectile(this->bullet,Vector2Add(center,(Vector2){0,50}),-90,(Vector2){0,1.0});
            projContainer_ptr->add_projectile(this->bullet,Vector2Add(center,(Vector2){0,-50}),90,(Vector2){0,-1.0});

            isDiagonal[data->ID] = true;
        }

        shot_timer[data->ID].Reset();
    }
    
    data->hitbox.x -= speed;
}

void quadShooter::Draw(enemy_instance_data data)
{
    if (isDiagonal[data.ID])
    {
        DrawTexture(diagonal_texture,data.hitbox.x,data.hitbox.y,data.color);
    }else
    {
        enemy_data::Draw(data);
    }
}

