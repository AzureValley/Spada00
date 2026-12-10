#include "player/player_components.h"
#include "projectiles/player_projectiles.h"

void Player_Data::Init()
{
    sprite_sheet = new animated_sprite(LoadTexture("resources/player_ship.png"),72,52,4,8.0,true);

    //Player Stats
    Max_Hp = MAX_HP;
    Current_Hp = MAX_HP;
    Sp_Regen = 1;
    Max_Sp = MAX_SP;
    Current_Sp = 0;
    Speed = SPEED;
    credits = 0;

    //Control Flags
    can_move = true;
    can_shoot = true;
    visible = true;
    timeStopped = false;
    //Basic Shot setup
    //shoot_sound = LoadSound("resources/audio/Normal shot.wav");
    //basic_bullet = new basic_shot(1,15,this,1);
    //shooting_component.basic_shot.Init(basic_shot_firerate,shoot_sound);
    //shooting_component.basic_shot.add_bullet(basic_bullet,10,0);
    //shooting_component.default_bullet.Init(basic_bullet,basic_shot_firerate,shoot_sound,(Vector2){10,0});

    //damaged behaviour setup
    vul_state = VULNERABLE;
    hitbox = (Rectangle){0,0,60,40};
    Invul_Timer.Set_Timer(INVUL_TIME,false);
    Flashing_Timer.Set_Timer(FLASHING_INTERVAL,false);
    hit_sound = LoadSound("resources/audio/player_hit.wav");
}

Player_Data::~Player_Data()
{
    UnloadSound(hit_sound);
    UnloadSound(shoot_sound);
    //delete basic_bullet;
    //delete basic_bullet; //cleanup
    std::cout << ">> Player Data Cleanup \n";
}

Vector2 Player_Data::GetPosition()
{
    return (Vector2){hitbox.x + (hitbox.width/2),hitbox.y + (hitbox.height/2)};
}

void Player_Data::Increase_Sp(int amount)
{
    Current_Sp += amount;
    if (Current_Sp > Max_Sp)
    {
        Current_Sp = Max_Sp;
    }
}

void Player_Data::Increase_Health(int amount)
{
    Current_Hp += amount;
    if (Current_Hp > Max_Hp)
    {
        Current_Hp = Max_Hp;
    }
}

void Player_Data::Decrease_Health(int amount, bool hurt)
{
    Current_Hp -= amount;
    if (hurt)
    {
        vul_state = HURT;
    }
}

void Player_Data::Reset()
{
    Max_Hp = MAX_HP;
    Current_Hp = Max_Hp;
    Current_Sp = 0;
    Sp_Regen = 1;
    Speed = SPEED;
    credits = 0;

    vul_state = VULNERABLE;
    visible = true;
    can_move = true;
    can_shoot = true;
}

Player_References::~Player_References()
{
    std::cout << ">> Player Reference Cleanup \n";
}