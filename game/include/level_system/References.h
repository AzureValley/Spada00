#pragma once
#include "level_system/level_system.h"

struct References
{
    Enemy_Container* enemy_container;
    Projectile_Container* projectile_container;
    Collectible_Container* collectible_container;
    visualEffects_System* effects;
    Player* player_ship;
    Shaky_Camera* camera;

    void Init(Player* player_ship,Enemy_Container* Enemy_Container,Projectile_Container* Projectile_Container,
        visualEffects_System * effects,Collectible_Container *collectible_container);
};