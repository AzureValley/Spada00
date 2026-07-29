#include "level_system/level_system.h"
//---------------------------------------------------------------------------------------------------------
// References
//---------------------------------------------------------------------------------------------------------
void References::Init(Player* player_ship,Enemy_Container* Enemy_Container,Projectile_Container* Projectile_Container,
        visualEffects_System * effects,Collectible_Container *collectible_container)
{
    this->player_ship = player_ship;
    camera = player_ship->References.camera;

    this->enemy_container = Enemy_Container;
    this->projectile_container = Projectile_Container;
    this->effects = effects;
    this->collectible_container = collectible_container;
}