#include "enemy/enemy_data_list.h"

barricade::barricade(int hp,int speed) : enemy_data(32,128,hp,speed)
{
    this->category = MEDIUM;
    this->spriteSheet.set_spritesheet(LoadTexture("resources/EnemySprites/barricade.png"),32,128,2,8,true);
    spriteSheet.Playing = true;
}

void barricade::Update(enemy_instance_data * data)
{
    data->hitbox.x -= speed;
    
}