#pragma once
#include "raylib.h"
#include "level_system/level_system.h"
#include "UI/bar_display.h"


#define PROGRESS_BAR_WIDTH 250
#define PROGRESS_BAR_OFFSET 10

class Level_ui
{
private:
    Texture2D DangerCounter,ProgressBar,NumberCounter;
public:
    Level_ui();
    ~Level_ui();

    void DrawDangerCounter(int dangerLevel,int x,int y);
    void DrawProgressBar(float current_level_progress,float next_level,int x,int y);
    void DrawPauseBar(float current_pause_progress,float next_pause,int x, int y);
    void DrawLevelUi(Progression progression);
};

