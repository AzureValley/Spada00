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
    
    Button PlayPortuguese,PlayEnglish;

    void Init(GameplayState * GameState);
    void Draw();
    void Update();

    //CallBack Functions for the buttons
    void StartAnimation();
};
