#pragma once
#include "player/player_skills.h"
#include "player/Shooting_Action.h"
#include <vector>

class Change_altFire : public Player_Skill
{
public:
    bool Active,Initial_Animation;
    Alternate_Shooting * alt_shot;
    std::vector<animated_sprite *> Initial_animation;
    std::vector<animated_sprite *> animation;
    std::vector<Vector2> anim_position;
    std::vector<Vector2> position_adjustment;

    Change_altFire(Texture2D Icon, int Sp_Cost, int Cost);
    void set_altShot(unsigned int Ammo,float shot_interval, Sound sound_effect);
    void set_altShot(Alternate_Shooting * alt_shot);
    
    void Activate(Player_Data *data,Player_References *references);
    void Update(Player_Data *data,Player_References *references);
    void reset();

    //Internal methods
    void add_Animation(animated_sprite * sprite, int x, int y);
    void play_Animation(visualEffects_System * effects);
    void Deactivate();
};

