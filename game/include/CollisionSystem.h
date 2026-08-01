#pragma once
#include "raylib.h"
#include "player/player.h"
#include "enemy/enemy.h"
#include "projectiles/projectile.h"
#include "collectibles/collectibles.h"
#include "level_system/level_system.h"
#include <functional>

#define HEALTH_PICKUP_DROP_CHANCE 10

//Will Make collision check between game objects and apply game logic to them
//this is not a good way of implementing, it's serviceble for small games like this
//but for more flexibility using an Event System is a better way to implement Comunication 
struct CollisionLogic
{
    //References
    Level_System* level_system;

    Enemy_Container* enemy_container;
    Projectile_Container* projectile_container;
    Collectible_Container* collectible_container;
    Player* player_ship;

    //Health Pickup the enemies have a chance to drop
    unique_ptr<Health_Orb> health_pickup;

    CollisionLogic(Level_System* level_system);
    //~CollisionLogic();
    void Reward_Player(Player* player_ship, int amount); //fetch enemy credit reward

    void projectile_collision(); //checks when the bullets collide and apply it's logic
    void player_collision(); //check when the player collides with an enemy or collectible
    void handle_collision(); //simply calls the two previous functions
};
