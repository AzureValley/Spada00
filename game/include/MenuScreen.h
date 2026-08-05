#include "raylib.h"
#include "UI/button.h"
#include "resolution.h"
#include "GameState.h"
#include "Text_lookUp_table.h"
#include "animation.h"

struct MenuScreen
{
    GameplayState * gameState_ptr;

    LANGUAGE selected_lang;
    bool animation_started;
    animated_sprite Station,StationRing;
    Texture2D background,gameTitle,IconFrame;
    
    Button PlayPortuguese,PlayEnglish;
    Texture2D brasilFlag,ptButton,ptButtonSelec,usFlag,enButton,enButtonSelec;

    Button Controls,Credits;
    Texture2D controlsIcon,contButton,contButtonSelec,creditsIcon,credButton,credButtonSelec;

    void Init(GameplayState * GameState);
    void DrawIconInFrame(Texture2D Icon,int x,int y);
    void Draw();
    void Update();
    void CleanUp();

    //CallBack Functions for the buttons
    void StartGameplay(LANGUAGE selected_lang);
    void GoToControlsScreen();
    void GoToCreditsScreen();
};
