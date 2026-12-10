#include "enemy/enemy_data_list.h"
#define Gunner_shot_cooldown 2


gunner::gunner(Texture2D texture, int hitbox_width, int hitbox_height, int hp,int speed,Projectile_Container * bullet_container)
    : enemy_data(texture,hitbox_width,hitbox_height,hp,speed)
{
    this->category = MEDIUM;
    spriteSheet.set_spritesheet(LoadTexture("resources/EnemySprites/Gunner.png"),128,60,4,6,true);
    spriteSheet.Playing = true;
    gunner_shot_tex = LoadTexture("resources/EnemySprites/Gunner_Projectile.png");
    gunner_shot = new basic_bullet(gunner_shot_tex,3,
        3 + speed,
        (Vector2){gunner_shot_tex.width,gunner_shot_tex.height}
        , (Vector2){-1,0});
    this->bullet_container = bullet_container;
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        this->shot_timer[i].Set_Timer(Gunner_shot_cooldown,false);
    }
}

gunner::~gunner(){
    UnloadTexture(gunner_shot_tex);
    delete gunner_shot;
}

void gunner::Update(enemy_instance_data * data)
{
    data->hitbox.x -= speed;
    shot_timer[data->ID].Update();
    //spriteSheet.Update();
    if (shot_timer[data->ID].Is_Active())
    {
        bullet_container->add_projectile(gunner_shot,
            data->hitbox.x,
            data->hitbox.y+(data->hitbox.height/2));
        
        shot_timer[data->ID].Reset();
    }
}


/*
void gunner::Draw(enemy_instance_data data)
{
    spriteSheet.Draw((Vector2){data.hitbox.x+(data.hitbox.width/2),data.hitbox.y+(data.hitbox.height/2)});
}
*/