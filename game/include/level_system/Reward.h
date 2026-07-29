#pragma once
#include "level_system/level_system.h"
#include "Text_LookUp_table.h"

struct Skill_Container
{
    std::vector<Player_Skill*> Availabe_Skills;
    
    LookUp_Table Skills_Descriptions;
    //std::vector<int> Skill_Cost; // Will delete soon

    void Init_Decriptions();
    void add_skill(Player_Skill * skill, int description_id);
    void Init(References reference);

    const char * get_skillDescription(Player_Skill * skill);
    void Reset();
    Player_Skill* randSkill_Select();

    ~Skill_Container();
};

//Unlike Other skills, Alt fires are just diferent instances of a same class
//So istead of simply creating, we "Build" them
//Like SubWay sandwhiches
struct AltFire_Container
{
public:
    std::vector<projectile_data*> altFire_bullets;
    std::vector<animated_sprite*> altFire_animations;
    std::vector<Texture2D> altFire_textures;
    std::vector<Sound> altFire_sound;

    //void Init(std::vector<Player_Skill*> *Skills, References references);
    void Init(Skill_Container* skill_container,References references);
    ~AltFire_Container();
};

struct Reward 
{
    Skill_Container skill_container;
    AltFire_Container altfires;

    Skill_Pickup skill_pickup; 
    Money_Drop money;
    Collectible_Behaviour * Selected_Reward;

    Reward();
    ~Reward();
    
    void Init(References references);
    //void Reset();
    
    void set_Reward(int amount);
    void set_Reward(Player_Skill* Skill);

    Collectible_Behaviour * Retrieve_Reward();
};