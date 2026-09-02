/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

-- Copyright (c) 2020-2024 Jeffery Myers
--
--This software is provided "as-is", without any express or implied warranty. In no event
--will the authors be held liable for any damages arising from the use of this software.

--Permission is granted to anyone to use this software for any purpose, including commercial
--applications, and to alter it and redistribute it freely, subject to the following restrictions:

--  1. The origin of this software must not be misrepresented; you must not claim that you
--  wrote the original software. If you use this software in a product, an acknowledgment
--  in the product documentation would be appreciated but is not required.
--
--  2. Altered source versions must be plainly marked as such, and must not be misrepresented
--  as being the original software.
--
--  3. This notice may not be removed or altered from any source distribution.

*/
#pragma once
#include "raylib.h"
#include "raymath.h"
#include <iostream>
#include <string>

#include "resolution.h"
//#include "lib.h"	// an external header in the static lib project
#include "player/player.h"
#include "player/player_skills.h"
#include "enemy/enemy.h"
#include "enemy/enemy_data_list.h"
#include "enemy/enemy_spawner.h"
#include "animation.h"
#include "projectiles/projectile.h"
#include "projectiles/player_projectiles.h"
#include "collectibles/Behaviours.h"
#include "level_system/level_system.h"
#include "CollisionSystem.h"
#include "UI/button.h"
#include "animation.h"
#include "UI/player_ui.h"
#include "UI/level_ui.h"

#include "GameState.h"

struct GameLoop
{
    GameplayState *gameState_ptr;
    
    Projectile_Container bullet_container;
    visualEffects_System effects;
    Enemy_Container enemy_container;
    Collectible_Container collectible_container;

    unique_ptr<Player_Skill> starter_skill;

    Player * player_ship;
    Player_ui * ui;
    Level_System *level_system;
    Level_ui *l_ui;
    CollisionLogic *collision_logic;

    animated_sprite playerDeathAnim;
    Sound playerDeathSfx;
    bool DeathEffect_Flag;

    Shaky_Camera shaky_camera;

    void Init(GameplayState *GameState);
    void SetLanguage(LANGUAGE current_lang);

    void Update();
    void Draw();
    void Reset();

    void CleanUp();
};

