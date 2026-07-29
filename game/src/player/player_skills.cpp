#include "player/player_skills.h"

void Player_Skill::Activate(Player_Data *Data,Player_References *References){}
void Player_Skill::onHold(Player_Data *Data,Player_References *References){}
void Player_Skill::onRelease(Player_Data *Data,Player_References *References){}
void Player_Skill::Update(Player_Data *Data,Player_References *References){}
void Player_Skill::reset(){this->usage = AVAILABLE;}

Player_Skill::~Player_Skill()
{
    UnloadTexture(this->Icon);
    std::cout << ">>> Unloaded Texture \n";
}

