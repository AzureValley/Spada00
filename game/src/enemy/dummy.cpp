#include "enemy/enemy_data_list.h"

dummy::dummy(Texture2D texture, int hitbox_width, int hitbox_height, int hp) 
    : enemy_data(texture,hitbox_width,hitbox_height,hp,0)
{

}

void dummy::Update(enemy_instance_data * data)
{
    
}

