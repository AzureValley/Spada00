#include "level_system/level_system.h"
#include <iostream>
//---------------------------------------------------------------------------------------------------------
// Skill Container
//---------------------------------------------------------------------------------------------------------
void Skill_Container::Init_Decriptions()
{
    Skills_Descriptions.text[ENGLISH] = 
    {
        "Concentrated Energy shot with decent damage", //0
        "Move quickly while being temporarily Invulnerable", //1
        "Hold the skill button then Release for a Devastating Shot", //2
        "Quickly Repair your ship", //3
        "Hold to become invulnerable and reflect projectiles", //4
        "Freeze time, only your ship can move for 6 seconds", //5
        "Fire a Powerfull Piercing Shot", //6
        "Fire a Deadly Explosive Missle", //7
        "Fire an Explosive Shot,Enemies killed by it causes another explosion", //8
        "A projectile that repairs the ship when it hits an enemy", //9
        "Sword Wave that destroys enemy projectiles", //10
        "Replaces basic shot, Shoot massive waves of bullets", //11
        "Replaces basic shot, Shoot Homing Projectiles", //12
        "Replaces basic shot, Shoot waves of bullets in a spreading pattern" //13
    };

    Skills_Descriptions.text[PORTUGUES] = 
    {
        "Tiro Concentrado de Energia", //0
        "Mova Rapidamente enquanto fica invulneravél", //1
        "Segure o botão, solte para um desparo poderoso", //2
        "Rapidamente Reparé a nave", //3
        "Reflita projeteis inimigos contra eles", //4
        "Congele o Tempo, Apenas Sua nave pode se Mover por 6 segundos", //5
        "Dispare uma lança de Energia perfurante", //6
        "Dispare um missil explosivo", //7
        "Um tiro explosivo, inimigos mortes causam outra explosão", // 8
        "Um Projetil que Rouba Vida", //9
        "Onda de Energia que Destroi projéteis inimigos", //10
        "Substitui o tiro basico com tiros freneticos", //11
        "Substitui o tiro basico com tiros que perseguem inimigos", //12
        "Substitui o tiro basico com tiros em varias direções" //13
    };
}

void Skill_Container::Init(References references)
{
    Init_Decriptions();
    
    this->add_skill(new Dash(references.player_ship->Data.sprite_sheet,3,30),1);
    this->add_skill(new Charge_Shot(10,50),2);
    this->add_skill(new Insta_Healing(15,10,50),3);
    this->add_skill(new Deflect(4,30),4);
    this->add_skill(new TimeStop(&references.player_ship->Data.timeStopped,35,90),5);
    
    specialProjectile_Shot * lance = new specialProjectile_Shot("resources/PlayerSprites/Piercing_Lance_Icon.png",80,100,15,30);
    lance->set_ProjData(new Piercing_Shot("resources/PlayerSprites/Piercing_Lance.png",80,32,5,18,5));
    lance->set_Animation("resources/PlayerSprites/Ballista.png",128,128,15,15,8);
    lance->set_SoundEffect("resources/audio/slimeball.wav");
    this->add_skill(lance,6);
    
    specialProjectile_Shot * missle = new specialProjectile_Shot("resources/PlayerSprites/Explosive_Missle_Icon.png",32,100,20,70);
    missle->set_ProjData(new Explosive_Missle(20,10,references.camera,references.projectile_container,references.enemy_container,references.effects));
    missle->set_Animation("resources/PlayerSprites/missle shot anim.png",128,128,14,15,7);
    missle->set_SoundEffect("resources/audio/iceball.wav");
    this->add_skill(missle,7);
    
    specialProjectile_Shot * echo = new specialProjectile_Shot("resources/PlayerSprites/Echo_Shot_Icon.png",60,100,15,80);
    echo->set_ProjData(new Echo_Shot(10,12,references.projectile_container,references.enemy_container,references.effects));
    echo->set_Animation("resources/PlayerSprites/Echo Blaster.png",128,128,17,17,8);
    echo->set_SoundEffect("resources/audio/power shot.wav");
    this->add_skill(echo,8);

    specialProjectile_Shot * vamp = new specialProjectile_Shot("resources/PlayerSprites/Vampire_Shot_Icon.png",10,60,15,80);
    vamp->set_ProjData(new Vampire_Shot(&references.player_ship->Data,references.effects,7,10));
    vamp->set_Animation("resources/PlayerSprites/Vampire_Shot_Sigil.png",64,64,7,10,5);
    vamp->set_SoundEffect("resources/audio/power shot.wav");
    this->add_skill(vamp,9);

    specialProjectile_Shot * sword = new specialProjectile_Shot("resources/PlayerSprites/Sword_Wave_Icon.png",50,0,25,80);
    sword->set_ProjData(new Sword_Wave(6,12,6,references.projectile_container,references.effects));
    sword->set_Animation("resources/PlayerSprites/Sword_Wave_Anim.png",160,160,7,12,4);
    sword->set_SoundEffect("resources/audio/slimeball.wav");
    this->add_skill(sword,10);
}


void Skill_Container::add_skill(Player_Skill * skill, int description_id)
{
    skill->description_id = description_id;
    skill->usage = AVAILABLE;
    this->Availabe_Skills.push_back(skill);
}

const char * Skill_Container::get_skillDescription(Player_Skill * skill)
{
    return Skills_Descriptions.Get_text(skill->description_id);
}

void Skill_Container::Reset()
{
    for (Player_Skill* skill : this->Availabe_Skills){skill->reset();}
}

Player_Skill* Skill_Container::randSkill_Select()
{
    int randNum = GetRandomValue(0,Availabe_Skills.size()-1);
    return Availabe_Skills[randNum];
}

Skill_Container::~Skill_Container()
{
    for (Player_Skill* skill : this->Availabe_Skills){delete skill;}
    //cout << "test\n\n";
}
//---------------------------------------------------------------------------------------------------------
// Altfire Container
//---------------------------------------------------------------------------------------------------------
void AltFire_Container::Init(Skill_Container* skill_container,References references)
{
    //Full Auto
    Change_altFire * fullAuto = new Change_altFire(LoadTexture("resources/PlayerSprites/Full_Auto_Icon.png"),30,40);
    Deviating_Alternate_Shooting *fullAuto_altShot = new Deviating_Alternate_Shooting();
    altFire_sound.push_back(LoadSound("resources/audio/vulcan.wav"));
    fullAuto_altShot->Init(60,0.1,altFire_sound.back());
    fullAuto_altShot->set_DeviationRange(-15,15);

    //Creating the bullet it will shoot
    altFire_textures.push_back(LoadTexture("resources/PlayerSprites/Vulcan_Proj.png"));
    altFire_bullets.push_back(new Player_ProjectileData(altFire_textures.back(),1,12,(Vector2){16,16}));
    fullAuto_altShot->add_bullet(altFire_bullets.back(),60,0);
    fullAuto_altShot->add_bullet(altFire_bullets.back(),60,0);
    fullAuto->set_altShot(fullAuto_altShot);

    altFire_animations.push_back(new animated_sprite(LoadTexture("resources/PlayerSprites/Vulcan_Machinegun.png"),128,52,2,8,true));
    fullAuto->add_Animation(altFire_animations.back(),28,0);
    
    skill_container->add_skill(fullAuto,11);

    //Chaser Shot
    Change_altFire * chaserShot = new Change_altFire(LoadTexture("resources/PlayerSprites/Chaser_Shot_Icon.png"),25,50);
    altFire_sound.push_back(LoadSound("resources/audio/Chaser_Shot.wav"));
    chaserShot->set_altShot(40,0.50,altFire_sound.back());
    altFire_bullets.push_back(new Chaser_Shot(1,10,100,references.enemy_container,references.effects));
    chaserShot->alt_shot->add_bullet(altFire_bullets.back(),-15,45);
    chaserShot->alt_shot->add_bullet(altFire_bullets.back(),-15,-45);

    altFire_animations.push_back(new animated_sprite(LoadTexture("resources/PlayerSprites/Chaser_Node.png"),48,32,10,12,true));
    chaserShot->add_Animation(altFire_animations.back(),-15,45);
    chaserShot->add_Animation(altFire_animations.back(),-15,-45);

    skill_container->add_skill(chaserShot,12);

    //SpreadShot
    Change_altFire * spreadShot = new Change_altFire(LoadTexture("resources/PlayerSprites/SpreadShot_Icon.png"),30,50);
    spreadShot->set_altShot(20,0.25,altFire_sound.back());
    altFire_bullets.push_back(new Player_ProjectileData(LoadTexture("resources/PlayerSprites/Spread_Shot_Projectile.png"),1,10,Vector2{32,16},altFire_sound.back()));
    spreadShot->alt_shot->add_bullet(altFire_bullets.back(),0,20,70);
    spreadShot->alt_shot->add_bullet(altFire_bullets.back(),0,20,-70);
    spreadShot->alt_shot->add_bullet(altFire_bullets.back(),20,10,70);
    spreadShot->alt_shot->add_bullet(altFire_bullets.back(),-20,10,70);
    spreadShot->alt_shot->add_bullet(altFire_bullets.back(),20,10,-70);
    spreadShot->alt_shot->add_bullet(altFire_bullets.back(),-20,10,-70);

    altFire_animations.push_back(new animated_sprite(LoadTexture("resources/PlayerSprites/Spread_Shot_Node.png"),64,64,5,15,true));
    spreadShot->add_Animation(altFire_animations.back(),20,70);
    spreadShot->add_Animation(altFire_animations.back(),20,-70);

    skill_container->add_skill(spreadShot,13);
}

AltFire_Container::~AltFire_Container()
{
    for (projectile_data* proj : altFire_bullets)
    {
        delete proj;
    }
    for (animated_sprite* sprites : altFire_animations)
    {
        delete sprites;
    }
    for (Texture2D texture : altFire_textures)
    {
        UnloadTexture(texture);
    }
    
    for (Sound sound : altFire_sound)
    {
        UnloadSound(sound);
    }
    //cout << "test ets\n\n";
}
//---------------------------------------------------------------------------------------------------------
// Reward
//---------------------------------------------------------------------------------------------------------
Reward::Reward()
{
    Selected_Reward = nullptr;
}
Reward::~Reward(){}
void Reward::set_Reward(int amount)
{
    if (skill_pickup.skill != nullptr && skill_pickup.skill->usage == SELECTED)
    {
        skill_pickup.skill->usage = AVAILABLE;
    }

    this->money.Set_Amount(amount);
    this->Selected_Reward = &this->money;
}

void Reward::set_Reward(Player_Skill* skill)
{
    //before selecting the new skill, see if the player obtained the previous one
    // if not, it means the player ignored it and let it be able to be selected again
    if (skill_pickup.skill != nullptr && skill_pickup.skill->usage == SELECTED)
    {
        skill_pickup.skill->usage = AVAILABLE;
    }
    
    skill_pickup.set_skill(skill);
    this->Selected_Reward = &this->skill_pickup;
}

Collectible_Behaviour * Reward::Retrieve_Reward()
{   
    return this->Selected_Reward;
}

void Reward::Init(References references)
{
    this->skill_container.Init(references);
    this->altfires.Init(&skill_container,references);
}

void Reward::Reset()
{
    for (int i = 0; i < skill_container.Availabe_Skills.size(); i++)
    {
        skill_container.Availabe_Skills[i]->usage = AVAILABLE;
    }
    Selected_Reward = nullptr;
}