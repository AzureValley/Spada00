#include "ControlsScreen.h"

void ControlsScreen::ReturnTo_MainMenu()
{
    *gameState_ptr = MainMenu;
}

void ControlsScreen::Init(GameplayState * gameState_ptr)
{
    this->gameState_ptr = gameState_ptr;

    KeyBoard_Controls = LoadTexture("resources/Controls_Keyboard.png");
    GamePad_Controls = LoadTexture("resources/Controls_Gamepad.png");

    buttonTexture = LoadTexture("resources/Return_Button.png");
    buttonTextureSelected = LoadTexture("resources/Return_Button_Selected.png");
    Return_Button.Init(buttonTexture,buttonTextureSelected,(Vector2){400,480},std::bind(&ControlsScreen::ReturnTo_MainMenu,this));
}

void ControlsScreen::Draw()
{
    DrawTexture(KeyBoard_Controls,20,20,WHITE);
    DrawTexture(GamePad_Controls,510,20,WHITE);
    Return_Button.Draw();
}

void ControlsScreen::Update(){Return_Button.Update();}

void ControlsScreen::CleanUp()
{
    UnloadTexture(KeyBoard_Controls);
    UnloadTexture(GamePad_Controls);
    UnloadTexture(buttonTexture);
    UnloadTexture(buttonTextureSelected);
}