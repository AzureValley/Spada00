#include "projectiles/enemy_projectiles.h"

basic_bullet::basic_bullet(Texture2D texture,int damage, int speed,Vector2 size,Vector2 direction) 
    : projectile_data(texture,damage,speed,size)
{
    this->direction = Vector2Normalize(direction);
    this->default_direction = {-1,0};
    this->affiliation = ENEMY;
}
