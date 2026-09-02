#include "GameLoop.h"

void GameLoop::Init(GameplayState *GameState)
{
    this->gameState_ptr = GameState;
    enemy_container.setup_deathAnims();

    starter_skill = make_unique<Power_Shot>(&shaky_camera,&effects,5,0);
    starter_skill.get()->description_id = 0;
    
    player_ship = new Player((Vector2){50,250},&bullet_container,&effects,&shaky_camera);
    player_ship->Skills[0] = starter_skill.get();
    ui = new Player_ui();

    level_system = new Level_System(player_ship,&enemy_container,&bullet_container,&effects,&collectible_container);
    l_ui = new Level_ui();

    collision_logic = new CollisionLogic(level_system);

    playerDeathAnim.set_spritesheet(LoadTexture("resources/PlayerDeath.png"),128,128,10,10,false);
    playerDeathSfx = LoadSound("resources/audio/PlayerDeath.wav");
    DeathEffect_Flag = false;

}

void GameLoop::SetLanguage(LANGUAGE current_lang)
{
    level_system->reward.skill_container.Skills_Descriptions.curent_lang = current_lang;
    level_system->shop.shop_menu.descriptions.curent_lang = current_lang;
}

void GameLoop::Update()
{
    player_ship->Update();
   
    if (!player_ship->Data.timeStopped)
    {
        enemy_container.Update();
        bullet_container.Update();
        level_system->Update(); 
    }
    effects.Update();

    shaky_camera.Keep_Shaking_It();
    collision_logic->handle_collision();
    if (player_ship->Data.Current_Hp <= 0)
    {
        if (!DeathEffect_Flag)
        {
            DeathEffect_Flag = true;
            playerDeathAnim.set_position(player_ship->Data.GetPosition().x,player_ship->Data.GetPosition().y);
            effects.add(&playerDeathAnim);
            player_ship->ChangePosition((Vector2){0,-700});
            PlaySound(playerDeathSfx);
        }else
        {
            if (!playerDeathAnim.Active())
            {
                *gameState_ptr = GameOver;
                Reset();
            } 
        }  
    }
}

void GameLoop::Draw()
{
    BeginMode2D(shaky_camera.Data);
        level_system->DrawBackground();

        player_ship->Draw();

        collectible_container.Draw();
        enemy_container.Draw();
        effects.Draw();
        bullet_container.Draw();
        level_system->DrawForeground();
    EndMode2D();
    ui->DrawPlayer_Ui(player_ship);
    l_ui->DrawLevelUi(level_system->progression);
}

void GameLoop::Reset()
{
    player_ship->Reset();
    player_ship->ChangePosition((Vector2){50,250});
    enemy_container.Clear();
    bullet_container.Clear();
    effects.Clear();
    level_system->Reset();

    player_ship->Skills[0] = starter_skill.get();
    DeathEffect_Flag = false;
}

void GameLoop::CleanUp()
{
    delete player_ship;
    delete ui;
    delete level_system;
    delete l_ui;
    delete collision_logic;

    UnloadSound(playerDeathSfx);
}