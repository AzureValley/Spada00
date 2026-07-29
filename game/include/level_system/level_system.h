#pragma once
#include <vector>
#include <functional>
#include "enemy/enemy_data_list.h"
#include "enemy/enemy_spawner.h"
#include "collectibles/collectibles.h"
#include "collectibles/Behaviours.h"
#include "animation.h"
#include "UI/button.h"
#include "timer.h"

//System Compontents
#include "level_system/ParallaxBackground.h"
#include "level_system/References.h"
#include "level_system/Reward.h"
#include "level_system/Progression.h"

//System Entities
#include "level_system/Portal.h"
#include "level_system/Workshop.h"
#include "resolution.h"

#define MAX_LEVEL 10
#define NEXT_LEVEL_INCREASE 0
#define STARTER_REQUIREMENT 5
#define COST_PER_PAUSE 20

struct Level_System
{
    //System Components
    level_State current_state;
    ParallaxBackground background;
    Reward reward;
    Progression progression;
    References references;
    //System Specific Enitities
    //Entities that are exclusive for the level system, not a flexible way of implementing...
    animated_sprite PortalAnimation;
    Texture2D RewardFrameTexture;
    Portal Portal_A,Portal_B;
    Cooldown transitionTimer;
    Sound warpSound;

    Workshop shop;

    int Boss_Index;

    Enemy_Spawner enemy_spawner;
    Level_System(Player* player_ship,
        Enemy_Container* Enemy_Container,
        Projectile_Container* Projectile_Container,
        visualEffects_System* effects,
        Collectible_Container *collectible_container);
    ~Level_System();

    void Update();
    void Draw();
    void DrawBackground(); // to be Drawn before the player
    void DrawForeground(); // tobe Drawn After the player

    void Reset();
};
