#include "GameOverScreen.h"

void GameOverScreen::ReturnToMainMenu(){*GameState_ptr = MainMenu;}

void GameOverScreen::ReturnToGameplay(){*GameState_ptr = GameplayLoop;}

void GameOverScreen::Init(GameplayState * GameState_ptr)
{
    this->GameState_ptr = GameState_ptr;

    GameOverTitle = LoadTexture("resources/GameOverTitle.png");
    ReturnGameplay = LoadTexture("resources/ReturnToGameplay.png");
    ReturnGameplay_selec = LoadTexture("resources/ReturnToGameplaySelected.png");
    ReturnMenu = LoadTexture("resources/ReturnToMenu.png");
    ReturnMenu_selec = LoadTexture("resources/ReturnToMenuSelected.png");

    Gameplay.Init(ReturnGameplay,ReturnGameplay_selec,Vector2{250,450},std::bind(&GameOverScreen::ReturnToGameplay,this));
    Menu.Init(ReturnMenu,ReturnMenu_selec,Vector2{500,450},std::bind(&GameOverScreen::ReturnToMainMenu,this));
}

void GameOverScreen::Draw()
{
    DrawTexture(GameOverTitle,20,50,WHITE);
    Gameplay.Draw();
    Menu.Draw();
}

void GameOverScreen::Update()
{
    //Updating the buttons
    Gameplay.Update();
    Menu.Update();
}

void GameOverScreen::Cleanup()
{
    UnloadTexture(GameOverTitle);
    UnloadTexture(ReturnGameplay);
    UnloadTexture(ReturnGameplay_selec);
    UnloadTexture(ReturnMenu);
    UnloadTexture(ReturnMenu_selec);
}