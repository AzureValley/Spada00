#pragma once
#include "raylib.h"
#include "player/player.h"
#include "UI/bar_display.h"

#define HEALTH_BAR_WIDTH 160
#define HEALTH_BAR_OFFSET 11 //th x position of the filling
#define HEALTH_BAR_GREEN 1
#define HEALTH_BAR_YELLOW 2
#define HEALTH_BAR_RED 3
#define HEALTH_BAR_FOAM 4
#define HEALTH_BAR_BACKGROUND 5

#define SP_BAR_WIDHT 180
#define SP_BAR_OFFSET 40
#define SP_BAR_FILLING 1
#define SP_BAR_FOAM 2

#define FILLING_SPEED 0.004
#define FOAM_SPEED 0.002

class Player_ui
{
private:
    Texture2D bottom_texture;

    Texture2D HpBar_SpriteSheet;
    float hp_filling,hp_foam;
    int current_colour;

    Texture2D SpBar_SpriteSheet;
    //Rectangle sp_filling,sp_foam;
    float sp_filling,sp_foam;

    Texture2D SkillSlot_Frame,SkillSlot_buttons,Cred_Counter,Num_Counter;
public:
    Player_ui();
    ~Player_ui();

    void DrawAltShotAmmo(Shooting_Component * playerShootingComponent,Vector2 position);
    void DrawHpBar(float max_hp,float current_hp,Vector2 position);
    void DrawSpBar(float max_sp,float current_sp,Vector2 position);
    void DrawSkillButton(int skill_num,Vector2 positiion);
    void DrawSkillSlot(Player_Skill * skill,int skill_num,int current_sp,Vector2 position);
    void DrawCreds(int credits,Vector2 position);

    void DrawPlayer_Ui(Player * player);
};