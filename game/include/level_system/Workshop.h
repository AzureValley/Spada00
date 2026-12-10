#pragma once
#include "level_system/level_system.h"
#include "Text_lookUp_table.h"
#include "raymath.h"
#include <list>

#define MAX_UPGRADES 3
#define HP_INCREASE 20
#define SP_REGEN_INCREASE 1
#define SPEED_INCREASE 1
#define BASE_UPGRADE_COST 50
#define UPGGRADE_COST_INCREASE 50

#define ReRoll_Cost 25

struct Text_Box
{
    const char * current_text;
    int frames_counter;
    Vector2 position;
    Rectangle box;


    void InitTextbox(int x_pos,int y_pos,int width,int height,int left_offset,int right_offset,int up_offset);
    void SetText(const char * new_text);
    void Draw(Texture2D Texture);
    void Update();
};

enum skill_holder_status
{
    DEFAULT,
    DRAGGED,
    RELEASED
};

struct Skill_Holder
{
    skill_holder_status status;
    Player_Skill ** skill; // Double pointer 
    Rectangle collision;
    Vector2 original_position;

    void Set(int pos_x,int pos_y, Player_Skill ** skill);
    void Swap_Skills(Skill_Holder * sk_hldr);
    int Sell_Skill();
    void Reset_Position();
    void Update(Text_Box * textBox,Skill_Container * skills);
    void DrawFrameTexture(Texture Frame,int x_adjustment,int y_adjustment);
    void Draw();
};

struct Skill_Seller
{
    Player_Skill * skill;
    Rectangle collision;
    Button sell_Button;
    Reward * reward;

    void Draw(Texture2D texture);
    void Set(int x,int y,int width,int height);
    void Select_Skill(Reward * reward);
    void Reroll_Skill(Reward * reward);
    void Reset_Skill(Reward * reward);
};

struct Upgrade_System
{
    Player * player;

    Texture2D hp_icon,sp_icon,speed_icon;
    int hp,sp,speed; //How many upgrades it executed;

    ~Upgrade_System();

    void Init(Player * player);
    void DrawUpgradeDisplay(Texture2D texture,int currentUpgrades,int x,int y);
    void Draw(int x,int y);
    void Reset();

    int getUpgradeCost(int total_upgrades);
    void UpgradeHp();
    void UpgradeSpRegen();
    void UpgradeSpeed();
};

//a Monolith, but i still love him
struct Workshop_Menu
{
    LookUp_Table descriptions;
    Text_Box text_box;

    Player * player;
    Reward * reward;

    bool active;
    std::vector<Button*> buttons;
    std::vector<Texture2D> buttons_texture;
    Rectangle Background,SellZone;
    Texture2D SellZone_Closed,Sellzone_Open;
    Vector2 cursor_x,cursor_y,Virtual_Mouse;
    
    Upgrade_System upgrade_system;
    Skill_Holder skill_holder[4];
    Texture2D SkillHolderFrame,SkillSellerFrame,TextBoxFrame;
    
    Player_Skill * skills[2];

    //Workshop_Menu();
    ~Workshop_Menu();

    void Init_Descriptions();

    void DrawCursorLaser();

    void DrawSkillSeller(int index,int x_pos,int y_po,int x_adjustment,int y_adjustment,Text_Box *textBox);
    void Draw();
    void UpdateCursorLaser();
    void Update();
    void ResetSkillSellers();
    void Init(Player * player,Reward * reward,int x,int y, int witdh, int height);
    Player_Skill* Select_Skill(Reward * reward);
    
    //Callback Methods for the buttons
    void ReRollSkillSellers();
    void Add_Skill(int skill_index);
    void close_menu();
    void Reset();
};

struct Workshop
{
    bool interacted;
    Vector2 position;
    animated_sprite foreground;
    Texture2D background;
    Rectangle hitbox;
    Workshop_Menu shop_menu;

    Player* player;
    Reward* reward;

    void Init(Vector2 position,Player * player, Reward * reward);
    void Draw();
    void DrawBackground();
    void DrawForeground();
    void Update();
    void Reset();
};