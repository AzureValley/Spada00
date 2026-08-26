#include "raylib.h"
#include "GameState.h"
#include "UI/button.h"

struct GameOverScreen
{
    GameplayState * GameState_ptr;

    Texture2D GameOverTitle,ReturnGameplay,ReturnGameplay_selec,ReturnMenu,ReturnMenu_selec;
    Button Gameplay,Menu;

    void ReturnToMainMenu();
    void ReturnToGameplay();

    void Init(GameplayState * GameState_ptr);
    void Draw();
    void Update();
    void Cleanup();
};
