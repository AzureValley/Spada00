#include "enemy/enemy_data_list.h"

mine::mine(Texture2D texture, int hitbox_width, int hitbox_height, int hp, int speed,Player* Player_Ship,Enemy_Container* enemy_Container)
    : enemy_data(texture,hitbox_width,hitbox_height,hp,speed)
{
    this->Player_Ship = Player_Ship;
    this->enemy_Container = enemy_Container;
}

void mine::Update(enemy_instance_data * data)
{
    data->hitbox.x -= speed;
}

void mine::Take_Damage(enemy_instance_data * data, int amount)
{
    data->Hp -= amount;
    if (data->Hp <= 0)
    {
        
    }
    
}