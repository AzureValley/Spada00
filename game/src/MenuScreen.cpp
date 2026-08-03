#include "MenuScreen.h"

void MenuScreen::Init(GameplayState * GameState)
{
    gameState_ptr = GameState;
    animation_started = false;

    Station.set_spritesheet(LoadTexture("resources/StarterMenuStation.png"),256,240,19,9,false);
    Station.set_position(InitialWidth/2,320);
    StationRing.set_spritesheet(LoadTexture("resources/StationRing.png"),256,240,2,12,true);
    StationRing.set_position(InitialWidth/2,320);
}

void MenuScreen::Draw()
{
    Station.Draw();
    StationRing.Draw();
}

void MenuScreen::Update()
{
    StationRing.Update();
    Station.Update();
    if (IsKeyPressed(KEY_SPACE))
    {
        Station.Reset();
        animation_started = true;
    }
    
    if (animation_started)
    {
        if (!Station.Active())
        {
            *gameState_ptr = GameplayLoop;
            Station.Reset();
            Station.current_frame = Station.max_frames; //to make it default to drawing the first frame when inactive
        }
        
    }
}

