#include "player/player_skills.h"

Power_Shot::Power_Shot(Shaky_Camera * camera,visualEffects_System * effects,int Sp_Cost, int Credit_Cost)
{
    
    Icon = LoadTexture("resources/PlayerSprites/Power Shot Icon.png");
    sigil.set_spritesheet(LoadTexture("resources/PlayerSprites/power_shot_sigil.png"),32,32,6,10,false);
    shoot_sound = LoadSound("resources/audio/power shot.wav");
    //hit_sound = LoadSound("resources/audio/medium_hit_sound.wav");
    bullet = new Power_Shot_bullet(5,17,(Vector2){32,32},camera,effects);

    this->description[0] = "A powerful Single Shot";

    this->Sp_Cost = Sp_Cost;
    this->Cost = Credit_Cost;
    activated = false;
    bullet_shot = false;
}

Power_Shot::~Power_Shot()
{   
    delete bullet;
    UnloadSound(shoot_sound);
    //UnloadSound(hit_sound);
}

void Power_Shot::Activate(Player_Data *data,Player_References *references)
{
    if (data->Current_Sp >= Sp_Cost && !activated)
    {
        data->Current_Sp -= Sp_Cost;
        bullet_shot = false;
        activated = true;
        //sigil.Reset();
        sigil.set_position(data->GetPosition().x + 50,data->GetPosition().y);
        references->effects->add(&sigil);
    }
}

void Power_Shot::Update(Player_Data *data,Player_References *references)
{
    if (!bullet_shot && sigil.current_frame == 3)
    {
        
        PlaySound(shoot_sound);
        references->bullet_container->add_projectile(bullet,sigil.position.x,sigil.position.y);
        bullet_shot = true;
    }
    if (!sigil.Active())
    {
        activated = false;
    }
    
}