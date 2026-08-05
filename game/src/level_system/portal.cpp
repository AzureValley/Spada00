#include "level_system/level_system.h"
#include <iostream>
//---------------------------------------------------------------------------------------------------------
// Portal
//---------------------------------------------------------------------------------------------------------
void Portal::Init(Vector2 position,Player* player, Reward* reward,Progression * progression)
{
    this->player = player;
    this->reward = reward;
    this->progression = progression;
    this->hitbox = (Rectangle){position.x,position.y,32,64};

    next_pause = 3;
    reward_type = NONE;
    money = 0;
}

void Portal::Check_Collision()
{   
    if (CheckCollisionRecs(this->hitbox,player->Data.hitbox))
    {
        if (reward_type == MONEY)
        {
            reward->set_Reward(money);
        }else if (reward_type == NEW_SKILL)
        {
            reward->set_Reward(skill);
            reward_type = NONE;
        }

        //player->ChangePosition((Vector2){300,300});
        
        progression->Set_Next_Pause(3);
        *progression->current_state = SPAWNING_SETUP;
    }
    
}

void Portal::Set_Reward_Money(int amount)
{
    this->reward_type = MONEY;
    this->money = amount;
}

void Portal::Set_Reward_Skill(Player_Skill * skill)
{
    this->reward_type = NEW_SKILL;
    this->skill = skill;
}

void Portal::Select_Reward()
{
    
    UnSelect_Reward();
    Player_Skill * selected_skill = reward->skill_container.randSkill_Select();

    //this->Set_Reward_Money(40);
    if (selected_skill->usage == AVAILABLE)
    {
        selected_skill->usage = SELECTED;
        this->Set_Reward_Skill(selected_skill);
    }else
    {
        this->Set_Reward_Money(selected_skill->Cost);
    }
    
    
    //this->Set_Reward_Skill(reward->skill_container.Availabe_Skills.at(0));
    //std::cout << "--> Heyyy i just saw the same reward!"<< selectedSkill->description_id << "\n";

    
    //this->next_pause = reward->Availabe_Skills[random_number]->Cost/COST_PER_PAUSE;
    //this->next_pause = 1;
}

void Portal::UnSelect_Reward()
{
    if (reward_type == NEW_SKILL && skill->usage == SELECTED)
    {
        skill->usage = AVAILABLE;
    }
}

void Portal::DrawRewardFrame(Vector2 position,Texture2D reward_frame,int x_adjustment,int y_adjustment)
{
    DrawTexture(reward_frame,position.x,position.y,WHITE);
    if (reward_type == NEW_SKILL)
    {
        DrawTexture(skill->Icon,position.x+x_adjustment,position.y+y_adjustment,WHITE);
    }else
    {
        DrawText(TextFormat("%d\nCreds",money),position.x+x_adjustment+2,position.y+y_adjustment+20,20,YELLOW);
    }
    
    
}

void Portal::Draw(animated_sprite * Sprite,Texture2D reward_frame,int x_adjustment,int y_adjustment)
{
    Sprite->Draw((Vector2){hitbox.x+(hitbox.width/2),hitbox.y+(hitbox.height/2)});
    DrawRectangleLinesEx(hitbox,2.0f,RED);
    DrawRewardFrame((Vector2){hitbox.x+50,hitbox.y-10},reward_frame,x_adjustment,y_adjustment);
}
