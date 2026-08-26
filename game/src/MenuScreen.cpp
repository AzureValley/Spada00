#include "MenuScreen.h"

void MenuScreen::Init(GameplayState * GameState)
{
    gameState_ptr = GameState;
    animation_started = false;

    gameTitle = LoadTexture("resources/GameTitle.png");
    background = LoadTexture("resources/Starry_BackGround.png");
    IconFrame = LoadTexture("resources/icon_frame.png");

    Station.set_spritesheet(LoadTexture("resources/StarterMenuStation.png"),256,240,19,9,false);
    Station.set_position(InitialWidth/2,340);
    StationRing.set_spritesheet(LoadTexture("resources/StationRing.png"),256,240,2,12,true);
    StationRing.set_position(InitialWidth/2,340);

    brasilFlag = LoadTexture("resources/brasil.png");
    ptButton = LoadTexture("resources/Playbutton_ptbr.png");
    ptButtonSelec = LoadTexture("resources/PlaybuttonSelected_ptbr.png");
    usFlag = LoadTexture("resources/burger.png");
    enButton = LoadTexture("resources/Playbutton_en.png");
    enButtonSelec = LoadTexture("resources/PlaybuttonSelected_en.png");

    PlayPortuguese.Init(ptButton,ptButtonSelec,(Vector2){800,200},std::bind(&MenuScreen::StartGameplay,this,PORTUGUES));
    PlayEnglish.Init(enButton,enButtonSelec,(Vector2){800,320},std::bind(&MenuScreen::StartGameplay,this,ENGLISH));

    controlsIcon = LoadTexture("resources/controlsIcon.png");
    contButton = LoadTexture("resources/contButton.png");
    contButtonSelec = LoadTexture("resources/contButtonSelected.png");
    creditsIcon = LoadTexture("resources/creditsIcon.png");
    credButton = LoadTexture("resources/credButton.png");
    credButtonSelec = LoadTexture("resources/credButtonSelected.png");

    Controls.Init(contButton,contButtonSelec,(Vector2){130,200},std::bind(&MenuScreen::GoToControlsScreen,this));
    Credits.Init(credButton,credButtonSelec,(Vector2){130,320},std::bind(&MenuScreen::GoToCreditsScreen,this));
}

void MenuScreen::DrawIconInFrame(Texture2D Icon, int x,int y)
{
    int x_centered = x - Icon.width/2;
    int y_centred = y - Icon.height/2;

    DrawTexture(this->IconFrame,x_centered,y_centred,WHITE);
    DrawTexture(Icon,x_centered+5,y_centred+5,WHITE);
}

void MenuScreen::Draw()
{
    DrawTexture(background,0,0,WHITE);
    Station.Draw();
    StationRing.Draw();

    if (!animation_started)
    {
        DrawTexture(gameTitle,(InitialWidth/2)-(gameTitle.width/2),25,WHITE);
        PlayPortuguese.Draw();
        //DrawTexture(brasilFlag,740,180,WHITE);
        DrawIconInFrame(brasilFlag,760,228);
        PlayEnglish.Draw();
        //DrawTexture(usFlag,740,260,WHITE);
        DrawIconInFrame(usFlag,760,348);

        Controls.Draw();
        DrawIconInFrame(controlsIcon,290,228);
        Credits.Draw();
        DrawIconInFrame(creditsIcon,290,348);
    }
    
    DrawText("Made With Raylib <3",400,510,20,WHITE);
}

void MenuScreen::Update()
{
    StationRing.Update();
    Station.Update();
    PlayPortuguese.Update();
    PlayEnglish.Update();
    Controls.Update();

    /*
    if (IsKeyPressed(KEY_SPACE))
    {
        Station.Reset();
        animation_started = true;
    }
    */
    if (animation_started)
    {
        if (!Station.Active())
        {
            animation_started = false;
            *gameState_ptr = GameplayLoop;
            Station.Reset();
            Station.current_frame = Station.max_frames; //to make it default to drawing the first frame when inactive
        }
        
    }
}

void MenuScreen::CleanUp()
{
    UnloadTexture(gameTitle);
    UnloadTexture(background);
    UnloadTexture(IconFrame);
    UnloadTexture(brasilFlag);
    UnloadTexture(ptButton);
    UnloadTexture(ptButtonSelec);
    UnloadTexture(usFlag);
    UnloadTexture(enButton);
    UnloadTexture(enButtonSelec);
}

void MenuScreen::StartGameplay(LANGUAGE selected_lang)
{
    Station.Reset();
    this->selected_lang = selected_lang;
    animation_started = true;
}

void MenuScreen::GoToControlsScreen()
{
    *gameState_ptr = ControlsMenu;
}

void MenuScreen::GoToCreditsScreen()
{

}

