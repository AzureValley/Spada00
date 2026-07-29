#include "player/player_skills.h"

class Dash : public Player_Skill
{
private:
    animated_sprite * portal,* hyper_boost,* original_spritesheet;
    Sound soundEffect;
    int speed_boost;
    bool active,speed_boosted;
    Cooldown Dash_duration;
    Cooldown Invul_Duration;
public:
    void Activate(Player_Data *data,Player_References *references);
    void Update(Player_Data *data,Player_References *references);
    Dash(animated_sprite * original_spritesheet,int Sp_Cost,int Credit_Cost);
    ~Dash();
};

class Battering_Ram : public Player_Skill
{
private:
    
public:
};