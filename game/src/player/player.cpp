#include "player/player.h"
#include "player/inputs.h"



Player::Player(Vector2 position, Projectile_Container *bullet_container,visualEffects_System * effects,Shaky_Camera * camera)
{
    for (int i = 0; i < 4; i++)
    {
        this->Skills[i] = nullptr;
    }
    
    this->Init(position,bullet_container,effects,camera);
}
Player::Player(){}

void Player::Init(Vector2 position, Projectile_Container *bullet_container,visualEffects_System *effects,Shaky_Camera* camera)
{
    Data.Init();
    Data.hitbox.x = position.x;
    Data.hitbox.y = position.y;
    
    //References
    References.bullet_container = bullet_container;
    References.effects = effects;
    References.camera = camera;  

    Data.shoot_sound = LoadSound("resources/audio/Normal shot.wav");
    Data.basic_bullet = new basic_shot(1,15,&Data,&Data.Sp_Regen,effects);
    Data.shooting_component.basic_shot.Init(basic_shot_firerate,Data.shoot_sound);
    Data.shooting_component.basic_shot.add_bullet(Data.basic_bullet,10,0);
}

Player::~Player()
{
    
    for (int i = 0; i < 4; i++)
    {
        if (Skills[i] != nullptr)
        {
            Skills[i] = nullptr;
        }
    }
    delete Data.basic_bullet;
    
    std::cout << ">> Player Cleanup\n";
}

void Player::ChangePosition(Vector2 new_position)
{
    Data.hitbox.x = new_position.x;
    Data.hitbox.y = new_position.y;
}

Rectangle Player::Get_Hitbox()
{
    return this->Data.hitbox;
}

void Player::MovePosition(Vector2 Direction)
{
    //Direction = Vector2Normalize(Direction);
    Data.hitbox.x += ceilf(Direction.x * Data.Speed);
    Data.hitbox.y -= ceilf(Direction.y * Data.Speed);
}

void Player::Take_Damage(int amount)
{
    PlaySound(Data.hit_sound);
    Data.Current_Hp -= amount;
    Data.Invul_Timer.Reset();
    Data.vul_state = HURT;
    References.camera->Shake_It_Baby(10,5);
}

void Player::Check_SkillInput(Player_Skill * skill,int skillslot)
{
    if (skill != nullptr)
    {
        if (skill_pressed(skillslot))
        {
            skill->Activate(&this->Data,&this->References);
        }
        if (skill_down(skillslot))
        {
            skill->onHold(&this->Data,&this->References);
        }
        if (skill_released(skillslot))
        {
            skill->onRelease(&this->Data,&this->References);
        }
    }
    
}

void Player::Handle_Input(){
    Vector2 Direction{0,0},Normalized;

    if (Data.can_move)
    {
        Direction = Movement_Direction();

        //This stops it from suparssing the horizontal limit
        if (Direction.x < 0 && Data.hitbox.x <= 0 ||
        Direction.x > 0 && (Data.hitbox.x + Data.hitbox.width) >= GetScreenWidth()){Direction.x = 0;}

        //This stops it from suparssing the vertical limit
        if (Direction.y > 0 && Data.hitbox.y <= gameplay_height_min ||
        Direction.y < 0 && (Data.hitbox.y + Data.hitbox.height) >= gameplay_height_max){Direction.y = 0;}
    
       MovePosition(Direction);
    }
    
    if (Data.can_shoot && shooting())
    {
        Data.shooting_component.shoot(References.bullet_container,Data.GetPosition());
        //this->Shoot();
    }
    
    Check_SkillInput(Skills[0],0);
    Check_SkillInput(Skills[1],1);
    Check_SkillInput(Skills[2],2);
    Check_SkillInput(Skills[3],3);
}

void Player::Draw()
{
    if (Data.visible)
    {
        this->Data.sprite_sheet->Draw((Vector2){Data.hitbox.x+(Data.hitbox.width/2),Data.hitbox.y+(Data.hitbox.height/2)});
    }
    DrawRectangleLinesEx(Data.hitbox,2,RED);
}

void Player::Update(){
    this->Handle_Input();
    Data.shooting_component.Update_Timers();
    Data.sprite_sheet->Update();
    
    for (int i = 0; i < 4; i++)
    {
        if (Skills[i] != nullptr) Skills[i]->Update(&Data,&References);
        
    }
    
    if (Data.vul_state == HURT)
    {
        if (Data.Invul_Timer.Is_Active()) //when the invul timer ends
        {
            Data.vul_state = VULNERABLE;
            Data.visible = true;
        }else
        {
            if (Data.Flashing_Timer.Is_Active())
            {
                Data.visible = !Data.visible;
                Data.Flashing_Timer.Reset();
            }
            Data.Invul_Timer.Update();
            Data.Flashing_Timer.Update();
        }
    }
}

void Player::Reset()
{
    for (int i = 0; i < 4; i++)
    {
        if (Skills[i] != nullptr)
        {
            Skills[i]->reset();
            Skills[i]->usage = AVAILABLE;
            Skills[i] = nullptr;
        }
    }
    Data.Reset();
}