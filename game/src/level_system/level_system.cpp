#include "level_system/level_system.h"
#include "raymath.h"
#include <iostream>
//---------------------------------------------------------------------------------------------------------
// Level System
//---------------------------------------------------------------------------------------------------------
Level_System::Level_System(Player* player_ship,
        Enemy_Container* Enemy_Container,
        Projectile_Container* Projectile_Container,
        visualEffects_System* effects,
        Collectible_Container *collectible_container)
{
    this->current_state = PAUSE_SETUP;
    //References setup
    background.init(0,gameplay_height_min);
    references.Init(player_ship,Enemy_Container,Projectile_Container,effects,collectible_container);
    progression.Init(&current_state);

    PortalAnimation.set_spritesheet(LoadTexture("resources/Portal.png"),64,128,8,10.0f,true);
    RewardFrameTexture = LoadTexture("resources/Portal_Reward_Frame.png");
    transitionTimer.Set_Timer(2.0f,false);
    warpSound = LoadSound("resources/audio/warp.wav");

    reward.Init(references);

    Portal_A.Init((Vector2){870,150},player_ship,&reward,&progression);
    Portal_B.Init((Vector2){870,320},player_ship,&reward,&progression);
    shop.Init((Vector2){400,300},player_ship,&reward);
    //Portal_A.Set_Reward(200);
    //Portal_B.Set_Reward(Temp_skill);
    
    enemy_spawner.Init(player_ship,Enemy_Container,Projectile_Container,effects);

    enemy_spawner.DeclareEnemySpawns();
    //this->Enemy_Spawner = new enemy_spawner(player_ship,Enemy_Container,Projectile_Container,effects);
}

Level_System::~Level_System()
{
    UnloadTexture(RewardFrameTexture);
    UnloadSound(warpSound);
    std::cout << ">> Level System: Cleanup complete \n";
}

void Level_System::Update()
{
    //PortalAnimation.Update();
    background.Update();

    switch (current_state)
    {
    case PAUSE_SETUP: // a piece of code that i want to run just once before going to pause state
        shop.shop_menu.ResetSkillSellers();
        Portal_A.Select_Reward();
        Portal_B.Select_Reward();
        
        references.enemy_container->Clear();
        //these abominations below are for testing....
        if (reward.Selected_Reward != nullptr)
        {
            references.collectible_container->add_Intances(reward.Retrieve_Reward(),(Vector2){400,260});
        }
        current_state = PAUSE;
    case PAUSE:
        PortalAnimation.Update();
        Portal_A.Check_Collision();
        Portal_B.Check_Collision();
        shop.Update();
        break;
    case SPAWNING_SETUP:
        if (transitionTimer.Remaining_Time == transitionTimer.Max_Time)
        {
            PlaySound(warpSound);
            references.collectible_container->Clear();
            references.player_ship->ChangePosition((Vector2){-500,0});
            //references.player_ship->Data.visible = false;
            references.player_ship->Data.can_move = false;
            references.player_ship->Data.can_shoot = false;
        }
        
        transitionTimer.Update();
        background.speedUp(0.4);

        if (transitionTimer.Is_Active())
        {
            //references.collectible_container->Clear();
            current_state = SPAWNING; 
            transitionTimer.Reset();
            background.resetSpeed();
            references.player_ship->ChangePosition((Vector2){50,270});
            //references.player_ship->Data.visible = true;
            references.player_ship->Data.can_move = true;
            references.player_ship->Data.can_shoot = true;
        }
        break;
    case SPAWNING:
        //Enemy_Spawner->Spawn(progression.dificulty_level);    
        enemy_spawner.Spawn(progression.dificulty_level);
        break;
    case BOSFIGHT_SETUP:

    case BOSFIGHT:

        break;
    default:
        break;
    }
}

void Level_System::Draw()
{
    if (current_state == PAUSE)
    {
        //Portal_A.Draw();
        //Portal_B.Draw();
        shop.Draw();
    }
}

void Level_System::DrawBackground()
{
    background.Draw();
    if (current_state == PAUSE)
    {
        Portal_A.Draw(&PortalAnimation,RewardFrameTexture,16,10);
        Portal_B.Draw(&PortalAnimation,RewardFrameTexture,16,10);

        shop.DrawBackground();
    }
}

void Level_System::DrawForeground()
{
    if (current_state == PAUSE)
    {
        shop.DrawForeground();
    }
}

void Level_System::Reset()
{
    this->current_state = PAUSE_SETUP;

    reward.Reset();
    shop.Reset();
    progression.Reset();
}


