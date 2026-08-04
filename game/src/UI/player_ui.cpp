#include "UI/player_ui.h"


Player_ui::Player_ui()
{
    this->bottom_texture = LoadTexture("resources/Ui_Sprites/Lower_Half.png");

    this->HpBar_SpriteSheet = LoadTexture("resources/Ui_Sprites/Health_Bar.png");
    hp_filling = 1.0;
    hp_foam = 1.0;

    this->SpBar_SpriteSheet = LoadTexture("resources/Ui_Sprites/Energy_Bar.png");
    sp_filling = 0.0;
    sp_foam = 0.0;

    this->SkillSlot_Frame = LoadTexture("resources/Ui_Sprites/SkillSlot_Frame.png");
    this->SkillSlot_buttons = LoadTexture("resources/Ui_Sprites/buttons.png");
    this->Cred_Counter = LoadTexture("resources/Ui_Sprites/Cred_Counter.png");
    this->Num_Counter = LoadTexture("resources/Ui_Sprites/Number_Display_Frame.png");
}

Player_ui::~Player_ui()
{
    UnloadTexture(this->bottom_texture);
    UnloadTexture(this->HpBar_SpriteSheet);
    UnloadTexture(this->SpBar_SpriteSheet);
    UnloadTexture(this->SkillSlot_Frame);
    UnloadTexture(this->SkillSlot_buttons);
}

void Player_ui::DrawAltShotAmmo(Shooting_Component * playerShootingComponent,Vector2 position)
{
    if (playerShootingComponent->alt_shot != nullptr && playerShootingComponent->alt_shot->current_Ammo > 0)
    {
        DrawTexture(Num_Counter,position.x,position.y,WHITE);
        DrawText(TextFormat("%d/%d",playerShootingComponent->alt_shot->current_Ammo,playerShootingComponent->alt_shot->Ammo)
        ,position.x+5,position.y+5,18,WHITE);
    }
    
}

void Player_ui::DrawHpBar(float max_hp,float current_hp,Vector2 position)
{
    DrawBarShadow(HpBar_SpriteSheet,HEALTH_BAR_WIDTH,HpBar_SpriteSheet.height,HEALTH_BAR_OFFSET,1,(Vector2Add(position,(Vector2){10,7})),BLACK);
    DrawBarShadow(HpBar_SpriteSheet,HEALTH_BAR_WIDTH,HpBar_SpriteSheet.height,HEALTH_BAR_OFFSET,current_colour,position,DARKBROWN);
    float new_width = current_hp/max_hp;

    if (hp_filling >= new_width)
    {
        hp_filling = new_width;
    }else 
    {
        hp_filling += FILLING_SPEED;
    }

    //Changin the colour of the healthbar
    if (current_hp/max_hp < 0.3)
    {
        current_colour = HEALTH_BAR_RED;
    } else if (current_hp/max_hp < 0.6)
    {
        current_colour = HEALTH_BAR_YELLOW;
    }else
    {
        current_colour = HEALTH_BAR_GREEN;
    }
    
    if (hp_foam <= new_width)
    {
        hp_foam = new_width;
    }else
    {
        hp_foam -= FOAM_SPEED;
    }
    DrawBarSegment(HpBar_SpriteSheet,HEALTH_BAR_FOAM,HEALTH_BAR_WIDTH,HpBar_SpriteSheet.height,HEALTH_BAR_OFFSET,hp_foam,position);
    DrawBarSegment(HpBar_SpriteSheet,current_colour,HEALTH_BAR_WIDTH,HpBar_SpriteSheet.height,HEALTH_BAR_OFFSET,hp_filling,position);
    //Hp bar frame
    DrawBarSegment(HpBar_SpriteSheet,0,HEALTH_BAR_WIDTH,HpBar_SpriteSheet.height,0,1.0f,position);
    DrawText(TextFormat("%.0f",current_hp),position.x+14,position.y+4,20,WHITE);
}

void Player_ui::DrawSpBar(float max_sp,float current_sp,Vector2 position)
{
    //float new_width = (SP_BAR_WIDHT-SP_BAR_OFFSET)*(current_sp/max_sp);
    float new_size = current_sp/max_sp;

    if (sp_filling < new_size)
    {
        sp_filling += 0.002;
    }else if (sp_filling > new_size)
    {
        sp_filling = new_size;
    }
    
    if (sp_foam < new_size)
    {
        sp_foam = new_size;
    }else if(sp_foam > new_size)
    {
        sp_foam -= 0.002;
    }

    DrawBarShadow(SpBar_SpriteSheet,SP_BAR_WIDHT,SpBar_SpriteSheet.height,SP_BAR_OFFSET,1,(Vector2Add(position,(Vector2){10,7})),BLACK);
    DrawBarShadow(SpBar_SpriteSheet,SP_BAR_WIDHT,SpBar_SpriteSheet.height,SP_BAR_OFFSET,1,position,DARKBROWN);

    DrawBarSegment(SpBar_SpriteSheet,2,SP_BAR_WIDHT,SpBar_SpriteSheet.height,SP_BAR_OFFSET,sp_foam,position);
    DrawBarSegment(SpBar_SpriteSheet,1,SP_BAR_WIDHT,SpBar_SpriteSheet.height,SP_BAR_OFFSET,sp_filling,position);

    DrawBarSegment(SpBar_SpriteSheet,0,SP_BAR_WIDHT,SpBar_SpriteSheet.height,0,1.0,position);
    DrawText(TextFormat("%.0f",current_sp),position.x+6,position.y+25,17,WHITE);
}

void Player_ui::DrawSkillButton(int skill_num,Vector2 position)
{
    if (IsGamepadAvailable(0))
    {
        Rectangle src = (Rectangle){0,0,32,32};
        Rectangle dest = (Rectangle){position.x,position.y,32,32};

        if (TextFindIndex(GetGamepadName(0),"playstation") > 0)
        {
            src.y = src.height;
        }
        src.x = src.width * skill_num;
        DrawTexturePro(SkillSlot_buttons,src,dest,(Vector2){0,0},0,WHITE);
    }else //Defaults to keyboard buttons
    {
        char key[2];
        switch (skill_num)
        {
        case 0:
            key[0] = 'Q';
            break;
        case 1:
            key[0] = 'E';
            break;
        case 2:
            key[0] = 'F';
            break;
        case 3:
            key[0] = 'R';
        default:
            break;
        }

        DrawText(key,position.x+6,position.y+3,30,WHITE);
    }
    
}

void Player_ui::DrawSkillSlot(Player_Skill * skill,int skill_num,int current_sp,Vector2 position)
{
    Rectangle src = (Rectangle){0,0,120,70};
    Rectangle dest = (Rectangle){position.x,position.y,120,70};
    if (skill != nullptr)
    {
        if (current_sp >= skill->Sp_Cost)
        {
            src.x = src.width;
        }
        DrawTexturePro(SkillSlot_Frame,src,dest,(Vector2){0,0},0,WHITE);
        DrawTexture(skill->Icon,position.x+38,position.y+2,WHITE);
        DrawText(TextFormat("%d",skill->Sp_Cost),position.x+7,position.y+36,20,WHITE);
    }else
    {
        DrawTexturePro(SkillSlot_Frame,src,dest,(Vector2){0,0},0,WHITE);
    }
    DrawSkillButton(skill_num,(Vector2){position.x+4,position.y+2});
}

void Player_ui::DrawCreds(int credits,Vector2 position)
{
    DrawTexture(Cred_Counter,position.x,position.y,WHITE);
    DrawText(TextFormat("%d",credits),position.x+30,position.y+10,20,WHITE);
}

void Player_ui::DrawPlayer_Ui(Player *player)
{
    //DrawTexture(bottom_texture,0,gameplay_height_max,WHITE);
    DrawRectangleGradientV(0,gameplay_height_max,GetScreenWidth(),GetScreenHeight()-gameplay_height_max,GRAY,BLACK);
    DrawLineEx((Vector2){0,gameplay_height_max},(Vector2){GetScreenWidth(),gameplay_height_max},3,WHITE);

    DrawSpBar(player->Data.Max_Sp,player->Data.Current_Sp,(Vector2){200,502});
    DrawHpBar(player->Data.Max_Hp,player->Data.Current_Hp,(Vector2){20,502});
    
    DrawCreds(player->Data.credits,(Vector2){430,576-32});
    DrawAltShotAmmo(&player->Data.shooting_component,(Vector2){0,GetScreenHeight()-gameplay_height_max-32});

    int current_sp = player->Data.Current_Sp;
    DrawSkillSlot(player->Skills[0],0,current_sp,(Vector2){510,505});
    DrawSkillSlot(player->Skills[1],1,current_sp,(Vector2){640,505});
    DrawSkillSlot(player->Skills[2],2,current_sp,(Vector2){770,505});
    DrawSkillSlot(player->Skills[3],3,current_sp,(Vector2){900,505});
}