#include "CollisionSystem.h"

CollisionLogic::CollisionLogic(Level_System* level_system)
{
    this->level_system = level_system;
    this->enemy_container = level_system->references.enemy_container;
    this->projectile_container = level_system->references.projectile_container;
    this->collectible_container = level_system->references.collectible_container;
    this->player_ship = level_system->references.player_ship;

    health_pickup = make_unique<Health_Orb>(5,(Vector2){32,32});
    
    auto lambda = [this](int enemy_id)
    {
        player_ship->Data.credits += enemy_container->get_instance(enemy_id)->get_behaviour_data()->credit_reward;
        this->level_system->progression.Increase(1);
        if (GetRandomValue(0,100) <= HEALTH_PICKUP_DROP_CHANCE)
        {
            collectible_container->add_Intances(health_pickup.get(),enemy_container->get_instance(enemy_id)->Get_Position());
        }
        
    };
    
    enemy_container->set_DeathCallback(lambda);
}

void CollisionLogic::Reward_Player(Player* player_ship,int amount)
{
    player_ship->Data.credits += amount;
    level_system->progression.Increase(1);
}

void CollisionLogic::projectile_collision()
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        projectile_Instance *Selected_Instance = projectile_container->get_instance(i);
        //checking if a Bullet is valid
        if (!Selected_Instance->data.active)
        {
            continue;
        }
        //Enemy Bullets
        if (Selected_Instance->data.affi == ENEMY)
        {
            if (player_ship->Data.vul_state == VULNERABLE && CheckCollisionRecs(Selected_Instance->data.hitbox,player_ship->Data.hitbox))
            {
                player_ship->Take_Damage(Selected_Instance->behaviour_data->damage);
                Selected_Instance->On_Hit_Effect(level_system->references.effects);
            }
            continue;
        }
        //Player Bullets
        else if (Selected_Instance->data.affi == PLAYER)
        {
            for (int k = 0; k < MAX_ENEMIES; k++)
            {
                enemy_instance *Selected_enemy = enemy_container->get_instance(k);
                if (Selected_enemy->get_status() == ACTIVE && CheckCollisionRecs(Selected_Instance->data.hitbox,Selected_enemy->data.hitbox))
                {
                    Selected_Instance->On_Hit_Effect(level_system->references.effects);
                    //Selected_enemy->Take_Damage(Selected_Instance->behaviour_data->damage);
                    enemy_container->dealDamage(k,Selected_Instance->behaviour_data->damage,level_system->references.effects);
                }
                
            }
        }  
    }
}

void CollisionLogic::player_collision()
{
    //Enemy and player collisions
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        enemy_instance *Selected_enemy = enemy_container->get_instance(i);
        if (Selected_enemy->get_status() == ACTIVE && CheckCollisionRecs(player_ship->Get_Hitbox(),Selected_enemy->Get_Hitbox()) && player_ship->Data.vul_state == VULNERABLE)
        {
            player_ship->Take_Damage(Selected_enemy->get_behaviour_data()->collision_damage);
            Selected_enemy->Take_Damage(Selected_enemy->get_behaviour_data()->Max_Hp);
        }
    }
    //Collectible Collisions
    
    for (int i = 0; i < MAX_COLLECTIBLES; i++)
    {
        Collectible_Instance *Selected_collectible = &collectible_container->Instances[i];
        if (Selected_collectible->active && CheckCollisionRecs(player_ship->Get_Hitbox(),Selected_collectible->Get_Hitbox()))
        {
            Selected_collectible->Player_Interaction(player_ship);
        }
    }
    
}

void CollisionLogic::handle_collision()
{
    projectile_collision();
    player_collision();
}


