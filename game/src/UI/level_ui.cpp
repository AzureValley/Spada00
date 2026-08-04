#include "UI/level_ui.h"

Level_ui::Level_ui()
{
    this->DangerCounter = LoadTexture("resources/Ui_Sprites/Danger_Level_Counter.png");
    this->ProgressBar = LoadTexture("resources/Ui_Sprites/Progress_Bar.png");
    this->NumberCounter = LoadTexture("resources/Ui_Sprites/Number_Display_Frame.png");
}

Level_ui::~Level_ui()
{
    printf("Level Ui Textures Unloaded sucessfully\n");
    UnloadTexture(DangerCounter);
    UnloadTexture(ProgressBar);
    UnloadTexture(NumberCounter);
}

void Level_ui::DrawDangerCounter(int dangerLevel,int x,int y)
{
    DrawTexture(DangerCounter,x,y,WHITE);
    DrawText(TextFormat("%d", dangerLevel),x+25,y+2,20,WHITE);
}

void Level_ui::DrawProgressBar(float current_level_progress,float next_level,int x,int y)
{
    float new_size = current_level_progress/next_level;
    DrawBarShadow(ProgressBar,PROGRESS_BAR_WIDTH,ProgressBar.height,PROGRESS_BAR_OFFSET,1,(Vector2){x,y},DARKBROWN);
    DrawBarSegment(ProgressBar,1,PROGRESS_BAR_WIDTH,ProgressBar.height,PROGRESS_BAR_OFFSET,new_size,(Vector2){x,y});
    DrawBarSegment(ProgressBar,0,PROGRESS_BAR_WIDTH,ProgressBar.height,0,1.0,(Vector2){x,y});
    
    DrawTexture(NumberCounter,x-NumberCounter.width,y,WHITE);
    DrawText(TextFormat("%d/%d",(int)current_level_progress,(int)next_level),x-NumberCounter.width+13,y+10,18,WHITE);
}

void Level_ui::DrawPauseBar(float current_pause_progress,float next_pause,int x, int y)
{
    float new_size = current_pause_progress/next_pause;
    DrawBarShadow(ProgressBar,PROGRESS_BAR_WIDTH,ProgressBar.height,PROGRESS_BAR_OFFSET,2,(Vector2){x,y},DARKBROWN);
    DrawBarSegment(ProgressBar,2,PROGRESS_BAR_WIDTH,ProgressBar.height,PROGRESS_BAR_OFFSET,new_size,(Vector2){x,y});
    DrawBarSegment(ProgressBar,0,PROGRESS_BAR_WIDTH,ProgressBar.height,0,1.0f,(Vector2){x,y});
    
    DrawTexture(NumberCounter,x-NumberCounter.width,y,WHITE);
    DrawText(TextFormat("%d/%d",(int)current_pause_progress,(int)next_pause),x-NumberCounter.width+10,y+7,20,WHITE);
}

void Level_ui::DrawLevelUi(Progression progression)
{
    DrawRectangleGradientV(0,0,GetScreenWidth(),gameplay_height_min,BLACK,GRAY);
    DrawLineEx((Vector2){0,gameplay_height_min},(Vector2){GetScreenWidth(),gameplay_height_min},3,WHITE);

    DrawDangerCounter(progression.dificulty_level,40,0);
    DrawProgressBar((float)progression.current_progress,(float)progression.next_level_progress,220,5);
    DrawPauseBar((float)progression.current_pause_progress,(float)progression.pause,620,5);
}