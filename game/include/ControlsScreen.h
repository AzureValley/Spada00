#include "raylib.h"
#include "UI/button.h"
#include "GameState.h"

struct ControlsScreen
{
    GameplayState * gameState_ptr;

    Texture2D KeyBoard_Controls,GamePad_Controls;

    Texture2D buttonTexture,buttonTextureSelected;
    Button Return_Button;

    void ReturnTo_MainMenu(); //Callback Function
    
    void Init(GameplayState * gameState_ptr);
    void Draw();
    void Update();
    void CleanUp();
};
