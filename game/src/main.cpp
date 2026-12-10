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

#include "resolution.h"
#include "GameState.h"
#include "ControlsScreen.h"
#include "MenuScreen.h"
#include "GameOverScreen.h"
#include "GameLoop.h"

GameplayState GameState;

GameLoop gameloop;
MenuScreen menuScreen;
ControlsScreen controlsScreen;
GameOverScreen gameOverScreen;

Music MenuMusic;
Music GameplayMusic;

RenderTexture2D target;
float Scale;

void GameInit()
{
    GameState = MainMenu;
    
    controlsScreen.Init(&GameState);
    menuScreen.Init(&GameState);
    gameOverScreen.Init(&GameState);
    gameloop.Init(&GameState);

    MenuMusic = LoadMusicStream("resources/audio/MenuMusic.mp3");
    MenuMusic.looping = true;

    //PlayMusicStream(MenuMusic);

    GameplayMusic = LoadMusicStream("resources/audio/GameplayMusic.mp3");
    GameplayMusic.looping = true;

    //PlayMusicStream(GameplayMusic);
}

void GameCleanup()
{
    UnloadRenderTexture(target);
    menuScreen.CleanUp();
    gameloop.CleanUp();
    controlsScreen.CleanUp();
    gameOverScreen.Cleanup();

    UnloadMusicStream(GameplayMusic);
    UnloadMusicStream(MenuMusic);
}

bool GameUpdate()
{
    Scale = MIN((float)GetScreenWidth()/InitialWidth, (float)GetScreenHeight()/InitialHeight);
    
    if (GameState == GameplayLoop)
    {
        UpdateMusicStream(GameplayMusic);
    }else
    {
        UpdateMusicStream(MenuMusic);
    }
    
    switch (GameState)
    {
    case MainMenu:
        menuScreen.Update();
        gameloop.SetLanguage(menuScreen.selected_lang);
        break;
    case GameplayLoop:
        gameloop.Update();
        break;
    case ControlsMenu:
        controlsScreen.Update();
        break;
    case GameOver:
        gameOverScreen.Update();
        break;
    default:
        break;
    }

    return true;
}

void GameDraw()
{
    ClearBackground(BLACK);
    switch (GameState)
    {
    case MainMenu:
        menuScreen.Draw();
        break;
    case GameplayLoop:
        gameloop.Draw();
        break;
    case ControlsMenu:
        controlsScreen.Draw();
        break;
    case GameOver:
        gameOverScreen.Draw();
        break;
    default:
        break;
    }
}

int main(int argc, char const *argv[])
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(InitialWidth, InitialHeight, "Spada - 00");
    SetTargetFPS(60);
    InitAudioDevice();

    target = LoadRenderTexture(InitialWidth,InitialHeight);
    SetTextureFilter(target.texture,TEXTURE_FILTER_POINT);
    Scale = MIN((float)GetScreenWidth()/InitialWidth, (float)GetScreenHeight()/InitialHeight);

    GameInit();

    while (!WindowShouldClose())
    {
        if (!GameUpdate())
        {
            break;
        }
        DrawScaled(target,GameDraw);
    }
    GameCleanup();

    return 0;
}


/*
#include "raylib.h"
#include "raymath.h"
#include <iostream>
#include <string>

#include "gameloop.h"   // an external header in this project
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

#include <vector>

#define SPEED 5

Projectile_Container bullet_container;
Enemy_Container enemy_container;
visualEffects_System effects;
Collectible_Container collectible_container;
Collectible_Behaviour *health_orb;
Collectible_Behaviour *Skill_Drop;

Player * player_ship;
Player_ui * ui;
Level_System *level_system;
Level_ui *l_ui;
CollisionLogic *collision_logic;

Shaky_Camera shaky_camera;
Player_Skill *playerSkill,*Dash_skill;
enemy_data *rot,*dum,*gun,*min;

Texture2D Tex,Dummy_Texture,gunner_texture,mine_texture,bullet_tex,test_tex;

RenderTexture2D target;
float Scale;

//Tests------------
specialProjectile_Shot * test_shot;
//------------------


void GameInit()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(InitialWidth, InitialHeight, "Spada - 00");
    SetTargetFPS(60);
    InitAudioDevice();

    target = LoadRenderTexture(InitialWidth,InitialHeight);
    SetTextureFilter(target.texture,TEXTURE_FILTER_POINT);
    Scale = MIN((float)GetScreenWidth()/InitialWidth, (float)GetScreenHeight()/InitialHeight);

    // load resources
    Tex = LoadTexture("resources/placeholder.png");
    Dummy_Texture = LoadTexture("resources/Angry_Dummy.png");

    dum = new dummy(Dummy_Texture,32,64,10);
    gun = new gunner(Tex,32,32,5,0,&bullet_container);
    enemy_container.add_instance(dum,500, 180);
    enemy_container.add_instance(dum,400,150);
    enemy_container.add_instance(gun,450,200);
    
    player_ship = new Player((Vector2){300,300}, &bullet_container,&effects,&shaky_camera);
    ui = new Player_ui();
    test_shot = new specialProjectile_Shot("resources/PlayerSprites/Power Shot Icon.png",0,50,5,10);
    test_shot->description_id = 0;
    //test_shot->set_ProjData(new Power_Shot_bullet(5,17,(Vector2){32,32},&shaky_camera,&effects));
    test_shot->set_ProjData(new Power_Shot_bullet(5,17,(Vector2){32,32},&shaky_camera,&effects));
    test_shot->set_SoundEffect("resources/audio/power shot.wav");
    test_shot->set_Animation("resources/PlayerSprites/power_shot_sigil.png",32,32,6,10,3);
    player_ship->Skills[0] = test_shot;


    animated_sprite * test_sprite = new animated_sprite(LoadTexture("resources/PlayerSprites/Explosion WIP.png"),128,128,4,4,false);
    

    level_system = new Level_System(player_ship,&enemy_container,&bullet_container,&effects,&collectible_container);
    l_ui = new Level_ui();
    collision_logic = new CollisionLogic(level_system);
}

void GameCleanup()
{
    delete player_ship;
    delete ui;
    delete l_ui;
    delete level_system;
    CloseAudioDevice();
    CloseWindow();
    std::cout << ">> Cleanup sucessfull";
}

bool GameUpdate()
{
    Scale = MIN((float)GetScreenWidth()/InitialWidth, (float)GetScreenHeight()/InitialHeight);

    player_ship->Update();
    
    effects.Update();

    if (!player_ship->Data.timeStopped)
    {
        enemy_container.Update();
        bullet_container.Update();
    }
    shaky_camera.Keep_Shaking_It();

    level_system->Update();
    collision_logic->handle_collision();

    return true;
}

void GameDraw()
{
    ClearBackground(BLACK);
            BeginMode2D(shaky_camera.Data);
                level_system->DrawBackground();

                player_ship->Draw();
                enemy_container.Draw();
                bullet_container.Draw();
                collectible_container.Draw();

                effects.Draw();
                
                level_system->DrawForeground();
                //level_system->Draw();

            EndMode2D();
        ui->DrawPlayer_Ui(player_ship);
        l_ui->DrawLevelUi(level_system->progression);
}

int main()
{
    GameInit();

    while (!WindowShouldClose())
    {
        if (!GameUpdate())
            break;

        //GameDraw();
        DrawScaled(target,GameDraw);
    }
    GameCleanup();

    return 0;
}
*/