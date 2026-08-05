#include "projectiles/player_projectiles.h"
#include <iostream>
//------------------------------------------------------------------------------------------------------------
//Player Projectile base Class
//------------------------------------------------------------------------------------------------------------
Player_ProjectileData::Player_ProjectileData(int damage,int speed,Vector2 size,Sound hitsound,int angle,Vector2 direction) :
    projectile_data(damage,speed,size)
{
    this->hitsound = hitsound;
    this->affiliation = PLAYER;
    this->default_angle = angle;
    this->default_direction = direction;
}

Player_ProjectileData::Player_ProjectileData(Texture2D tex,int damage,int speed,Vector2 size,Sound hitsound) :
    projectile_data(tex,damage,speed,size)
{
    this->hitsound = hitsound;
    this->affiliation = PLAYER;
    this->default_angle = 0;
    this->default_direction = Vector2{1,0};
}


Player_ProjectileData::Player_ProjectileData(int damage,int speed,Vector2 size,Sound hitsound) :
    projectile_data(damage,speed,size)
{
    this->hitsound = hitsound;
    this->affiliation = PLAYER;
    this->default_direction = Vector2{1,0};
}

Player_ProjectileData::Player_ProjectileData(int damage,int speed,Vector2 size) :
    projectile_data(damage,speed,size)
{
    this->affiliation = PLAYER;
    this->default_direction = Vector2{1,0};
}

Player_ProjectileData::Player_ProjectileData(Texture2D tex,int damage,int speed,Vector2 size) :
    projectile_data(tex,damage,speed,size)
{
    this->affiliation = PLAYER;
    this->default_direction = Vector2{1,0};
}

Player_ProjectileData::~Player_ProjectileData()
{
    UnloadTexture(this->texture);
    printf("\nTextura removida");
}

void Player_ProjectileData::Update(projectile_instance_data* data)
{
    //data->hitbox.x += speed;
    projectile_data::Update(data);
    if (data->hitbox.x > GetScreenWidth())
    {
        data->active = false;
    }
}
//------------------------------------------------------------------------------------------------------------
//Basic Shot
//------------------------------------------------------------------------------------------------------------
basic_shot::basic_shot(int damage,int speed,Player_Data* player_data,int *sp_generation,visualEffects_System * effects) 
    : Player_ProjectileData(damage,speed,(Vector2){0,0})
{
    this->texture = LoadTexture("resources/PlayerSprites/basic_shot_projectile.png");
    this->size = (Vector2){texture.width,texture.height};
    small_explosion.set_spritesheet(LoadTexture("resources/basic_shot_contact_effect.png"),16,16,8,32,false);
    return_trail.set_trail("resources/PlayerSprites/basic_shot_return_trail.png",8,8,7,20,1);
    this->player_data = player_data;
    this->effects = effects;

    std::fill_n(active_flag,MAX_PROJECTILES,false);
    std::fill_n(ricochet_time,MAX_PROJECTILES,-1);
    std::fill_n(particle_position,MAX_PROJECTILES,(Vector2){0,0});
    testVec = (Vector2){400,20};
    //this->hit_effect = LoadTexture("resources/basic_shot_contact_effect.png");
    //this->sp = sp;
    //this->max_sp = max_sp;
    this->sp_generation = sp_generation;
}

void basic_shot::Update(projectile_instance_data* data)
{
    if (active_flag[data->ID])
    {
        /*
        if (ricochet_time[data->ID] > 0)
        {
            particle_position[data->ID].x += data->direction.x*speed; 
            particle_position[data->ID].y += data->direction.y*speed;

            ricochet_time[data->ID] -= speed;
        }else
        {
            
            particle_position[data->ID] = Vector2MoveTowards(particle_position[data->ID],player_data->GetPosition(),speed);
            if(CheckCollisionPointRec(particle_position[data->ID],player_data->hitbox))
            {
                data->active = false;
                active_flag[data->ID] = false;
                player_data->Increase_Sp(sp_generation);
            }
        }
        return_trail.Update(speed,data->ID,particle_position[data->ID],effects);
        */
        Vector2 Lerp1 = Vector2Lerp(particle_position[data->ID],randomized_position[data->ID],ricochet_time[data->ID]);
        Vector2 Lerp2 = Vector2Lerp(randomized_position[data->ID],player_data->GetPosition(),ricochet_time[data->ID]);
        Vector2 current_pos = Vector2Lerp(Lerp1,Lerp2,ricochet_time[data->ID]);

        return_trail.Update(1,data->ID,current_pos,effects);
        ricochet_time[data->ID] += 0.05;
        //if (CheckCollisionPointRec(current_pos,player_data->hitbox))
        if (ricochet_time[data->ID] >= 1)
        {
            data->active = false;
            active_flag[data->ID] = false;
            ricochet_time[data->ID] = 0;
            player_data->Increase_Sp(*sp_generation);
        }
        
    }else
    {
        Player_ProjectileData::Update(data);
    }
}

void basic_shot::On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects)
{
    // data->active = false;
    //player_data->Increase_Sp(sp_generation);
    /**sp += sp_generation;
    if (*sp > *max_sp)
    {
        *sp = *max_sp;
    }*/
    //Vector2 position = {data->hitbox.x + data->hitbox.width,data->hitbox.y + (data->hitbox.height/2)};
    effects->add(&small_explosion,data->getCenter());
    particle_position[data->ID] = data->getCenter();
    randomized_position[data->ID].x = player_data->GetPosition().x + ((data->getCenter().x - player_data->GetPosition().x)/2);
    randomized_position[data->ID].y = GetRandomValue(0,540);

    printf("X: %0.2f Y: %0.2f",randomized_position[data->ID].x,randomized_position[data->ID].y);

    active_flag[data->ID] = true;
    ricochet_time[data->ID] = 0;

    data->hitbox.x = -100;
    data->hitbox.y = -100;
    data->direction = Vector2Rotate((Vector2){1,0},GetRandomValue(0,360));
    // Effects_Container->set_effect(hit_effect,8,30,position,(Vector2){16,16});
}
//------------------------------------------------------------------------------------------------------------
//Power Shot
//------------------------------------------------------------------------------------------------------------
Power_Shot_bullet::Power_Shot_bullet(int damage,int speed,Vector2 size,Shaky_Camera * camera,visualEffects_System * effects) 
    : Player_ProjectileData(damage,speed,size,hitsound)
{
    this->camera = camera;
    this->effects = effects;
    this->texture = LoadTexture("resources/PlayerSprites/power_shot_bullet.png");
    hitEffect.set_spritesheet(LoadTexture("resources/PlayerSprites/power_shot_hitEffect.png"),32,32,11,30,false);
    //Trail.set_spritesheet(LoadTexture("resources/PlayerSprites/power_shot_trail.png"),16,16,3,15,false);
    trail_efc.set_trail("resources/PlayerSprites/power_shot_trail.png",16,16,3,15,20);
    //trail_efc.set_trail("resources/PlayerSprites/Echo_Shot_Trail.png",128,128,4,10,25);
    hitsound = LoadSound("resources/audio/medium_hit_sound.wav");
    trail_interval = 25;
    trail_progress = 0;
}

Power_Shot_bullet::~Power_Shot_bullet()
{
    UnloadTexture(this->texture);
    UnloadSound(hitsound);
}

void Power_Shot_bullet::Update(projectile_instance_data* data)
{
    Player_ProjectileData::Update(data);
    trail_efc.Update(this->speed,*data,effects);
    /*
    if (trail_progress < trail_interval)
    {
        trail_progress += speed;
    }else
    {
        effects->add(&Trail,data->getCenter());
        trail_progress = 0;
    }
        */
}

void Power_Shot_bullet::On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects)
{
    PlaySound(hitsound);
    Player_ProjectileData::On_Hit_Effect(data,effects);
    effects->add(&hitEffect,data->getCenter());
    camera->Shake_It_Baby(3,3);
}

//------------------------------------------------------------------------------------------------------------
//Piercing Lance
//------------------------------------------------------------------------------------------------------------
Piercing_Shot::Piercing_Shot(const char *sprite_dir,int widht,int height,int damage,int speed,int max_penetration)
    : Player_ProjectileData(damage,speed,(Vector2){widht,height})
{
    this->texture = LoadTexture(sprite_dir);
    this->max_penetration = max_penetration;
    std::fill_n(current_penetration,MAX_PROJECTILES,max_penetration);
}

void Piercing_Shot::Update(projectile_instance_data* data)
{
    Player_ProjectileData::Update(data);
    if (data->hitbox.x >= GetScreenWidth())
    {
        current_penetration[data->ID] = max_penetration;
    }
    
}

void Piercing_Shot::On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects)
{
    if (current_penetration[data->ID] > 0)
    {
        current_penetration[data->ID]--;
    }else
    {
        data->active = false;
        current_penetration[data->ID] = max_penetration;
    }
}

//------------------------------------------------------------------------------------------------------------
//Sword Wave
//------------------------------------------------------------------------------------------------------------
Sword_Wave::Sword_Wave(int damage,int speed,int max_penetration,Projectile_Container *bullet_container,visualEffects_System * effects)
    : Piercing_Shot("resources/PlayerSprites/Sword_Wave_Projectile.png",128,128,damage,speed,max_penetration)
{
    this->bullet_container = bullet_container;
    this->effects = effects;
    trail.set_trail("resources/PlayerSprites/Sword_Wave_Trail.png",128,128,3,12,60);
}

void Sword_Wave::Update(projectile_instance_data* data)
{
    Piercing_Shot::Update(data);

    trail.Update(this->speed,*data,effects);
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        if (bullet_container->get_data(i)->affi == ENEMY 
            && CheckCollisionRecs(data->hitbox,bullet_container->get_data(i)->hitbox))
        {
            bullet_container->get_data(i)->active = false;
        }
        
    }
    
}

//------------------------------------------------------------------------------------------------------------
//Vampire Shot
//------------------------------------------------------------------------------------------------------------

Vampire_Shot::Vampire_Shot(Player_Data* player_data,visualEffects_System * effects,int damage,int speed)
    : Player_ProjectileData(damage,speed,(Vector2){32,32})
{
    this->texture = LoadTexture("resources/PlayerSprites/Vampire_Projectile.png");
    this->homing_sprite = LoadTexture("resources/PlayerSprites/Vampire_Projectile_Returning.png");
    this->player_data = player_data;
    this->effects = effects;
    trail.set_trail("resources/PlayerSprites/Vampire_Trail.png",64,64,4,8,20);
    std::fill_n(player_homing,MAX_PROJECTILES,false);
}

Vampire_Shot::~Vampire_Shot()
{
    UnloadTexture(this->homing_sprite);
    
}

void Vampire_Shot::Update(projectile_instance_data* data)
{
    if (!player_homing[data->ID])
    {
        Player_ProjectileData::Update(data);
    }else
    {
        Vector2 direction = Vector2MoveTowards(data->getCenter(),(Vector2){player_data->GetPosition()},speed);
        data->hitbox.x += int(direction.x) - data->getCenter().x; 
        data->hitbox.y += int(direction.y) - data->getCenter().y;
        data->angle = -(Vector2LineAngle(data->getCenter(),player_data->GetPosition()) * RAD2DEG);

        trail.Update(this->speed,*data,effects);

        if (CheckCollisionRecs(data->hitbox,player_data->hitbox))
        {
            data->active = false;
            player_data->Increase_Health(damage);
            player_homing[data->ID] = false;
        }
    }
}

void Vampire_Shot::On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects)
{
    player_homing[data->ID] = true;

}

void Vampire_Shot::Draw(projectile_instance_data* data)
{
    if (player_homing[data->ID])
    {
        DrawTextureEx(homing_sprite,(Vector2){data->hitbox.x + data->hitbox.width,data->hitbox.y + data->hitbox.height},data->angle,1,WHITE);
    }
    else
    {
        Player_ProjectileData::Draw(data);
    }
}
    
//------------------------------------------------------------------------------------------------------------
//Charge Shot
//------------------------------------------------------------------------------------------------------------
Charge_shot::Charge_shot(int damage,int speed) : Player_ProjectileData(damage,0,size)
{
    Original_damage = damage;
    Original_speed = speed;
    this->texture = LoadTexture("resources/Charge_shot_spritesheet.png");
    this->charge_state = 1;
    this->penetration = 1;
    this->size = (Vector2){8,6};
}

void Charge_shot::Change_ChargeState(int state)
{
    this->charge_state = state;
    switch (charge_state)
    {
    case 1:
        damage = Original_damage;
        speed = 0;
        penetration = 1;
        size = (Vector2){18,16};
        break;
    case 2:
        damage = Original_damage*2;
        speed = Original_speed*2;
        penetration = 5;
        size = (Vector2){50,19};
        break;
    default: //3 or bigger
        damage = Original_damage*3;
        speed = Original_speed*3;
        penetration = 8;
        size = (Vector2){60,32};
        break;
    }
}
    
void Charge_shot::Draw(projectile_instance_data * data)
{
    Vector2 selected_sprite{0,0};
    switch (charge_state)
    {
    case 1:
        selected_sprite.x = 45;
        selected_sprite.y = 48;
        break;
    case 2:
        selected_sprite.y = 32;
        break;
    default:
        selected_sprite.y = 0;
        break;
    }
    DrawTextureRec(texture,(Rectangle){selected_sprite.x,selected_sprite.y,size.x,size.y},(Vector2){data->hitbox.x,data->hitbox.y},WHITE);
}

void Charge_shot::On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects)
{
    penetration -= 1;
    if (penetration <= 0)
    {
        data->active = false;
    }
}
//------------------------------------------------------------------------------------------------------------
// Full Auto shot
//------------------------------------------------------------------------------------------------------------
full_auto_shot::full_auto_shot(int damage,int speed,Vector2 size,Sound hitsound) : Player_ProjectileData(damage,speed,size,hitsound)
{
    hitEffect.set_spritesheet(LoadTexture("resources/PlayerSprites/power_shot_hitEffect.png"),32,32,11,30,false);
    this->texture = LoadTexture("resources/PlayerSprites/Vulcan_projectile.png");
    for (int i = 0; i < MAX_PROJECTILES; i++)
    {
        this->Deviation[i] = GetRandomValue(0,2);
    }
}

full_auto_shot::~full_auto_shot()
{
    UnloadTexture(this->texture);
}

void full_auto_shot::Update(projectile_instance_data * data)
{
    data->hitbox.x += speed;
    data->hitbox.y += Deviation[data->ID];
    if (data->hitbox.x > GetScreenWidth())
    {
        data->active = false;
    }
}

void full_auto_shot::On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects)
{
    Player_ProjectileData::On_Hit_Effect(data,effects);
    effects->add(&hitEffect,data->getCenter());
    //PlaySound(hitsound);
}

//----------------------------------------------------------------------------------------------------------
// Chaser Shot
//----------------------------------------------------------------------------------------------------------
void Chaser_Shot::findTarget(projectile_instance_data* data)
{
    enemy_instance * enemy;
    selected_enemy[data->ID] = nullptr;
    int distance;
    int minimun_distance = 999; // the closest enemy on the x axis
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        enemy = enemy_container->get_instance(i);
        if (enemy->get_status() == ACTIVE)
        {
            distance = Vector2Distance(data->getCenter(),enemy->Get_Position());
            if (distance < minimun_distance)
            {
                minimun_distance = distance;
                selected_enemy[data->ID] = enemy;
                //std::cout << distance << " Yummers\n";
            }
        }
    }
}
bool Chaser_Shot::validTarget(projectile_instance_data* data)
{return (selected_enemy[data->ID] != nullptr && selected_enemy[data->ID]->get_status() == ACTIVE);}

void Chaser_Shot::resetInitial_movement(projectile_instance_data * data)
{
    this->initial_movement[data->ID] = 0;
}

Chaser_Shot::Chaser_Shot(int damage,int speed,int chase_interval, Enemy_Container * enemy_container,visualEffects_System* effects)
    : Player_ProjectileData(damage,speed,(Vector2){21,24})
{
    this->chase_interval = chase_interval;
    this->texture = LoadTexture("resources/PlayerSprites/Chaser_Shot_Projectile.png");
    this->effects = effects;
    this->enemy_container = enemy_container;

    this->trail.set_trail("resources/PlayerSprites/Chaser_Shot_Trail.png",16,16,6,15,20);
    //std::fill_n(selected_enemy,MAX_PROJECTILES,nullptr);
    std::fill_n(initial_movement,MAX_PROJECTILES,0);
    for (int i = 0; i < MAX_EFFECTS; i++)
    {
        selected_enemy[i] = nullptr;
    }
    
}

void Chaser_Shot::Update(projectile_instance_data * data)
{
    if (validTarget(data) && initial_movement[data->ID] > chase_interval)
    {
        Vector2 direction = Vector2MoveTowards(data->getCenter(),selected_enemy[data->ID]->Get_Position(),speed);
        data->hitbox.x += int(direction.x) - data->getCenter().x; 
        data->hitbox.y += int(direction.y) - data->getCenter().y;
        data->angle = -(Vector2LineAngle(data->getCenter(),selected_enemy[data->ID]->Get_Position())*RAD2DEG);
        
        //std::cout << "\nTarget:" << selected_enemy[data->ID]->Get_Position().x << " " << selected_enemy[data->ID]->Get_Position().y; 
        //std::cout << "\n " << direction.x << " " << direction.y;
        //std::cout << "\n Angle: " << data->angle;
    }else
    {
        findTarget(data);
        //Player_ProjectileData::Update(data);
        initial_movement[data->ID] += speed;
        data->hitbox.x += speed;
        data->angle = 0;
        if (data->hitbox.x > GetScreenWidth())
        {
            data->active = false;
            resetInitial_movement(data);
        }
    }
    trail.Update(speed,*data,effects);
}

void Chaser_Shot::On_Hit_Effect(projectile_instance_data * data, visualEffects_System * effects)
{
    Player_ProjectileData::On_Hit_Effect(data,effects);
    resetInitial_movement(data);    
}

//----------------------------------------------------------------------------------------------------------
// Explosive Missle
//----------------------------------------------------------------------------------------------------------
Explosive_Missle::Explosive_Missle(int damage,int speed,Shaky_Camera * camera,Projectile_Container * bullet_container,Enemy_Container * enemy_container,visualEffects_System * effects)
    : Player_ProjectileData(0,speed,(Vector2){64,32})
{
    this->damage = 0;
    this->texture = LoadTexture("resources/PlayerSprites/Explosive_Missle.png");
    this->camera = camera;
    this->bullet_container = bullet_container;
    this->effects = effects;
    this->hit_sfx = LoadSound("resources/audio/rlaunch.wav");

    this->explosion = new Explosion(3,enemy_container,effects);
    explosion->Set_ExplosionData(damage,150,5);
    explosion->Set_ExplosionAnimation("resources/PlayerSprites/Violent_Explosion.png",256,256,19,30);

    this->trail.set_trail("resources/PlayerSprites/Explosive_Missle_trail.png",64,64,7,20,35);
    //this->trail.set_trail("resources/PlayerSprites/Echo_Shot_Trail.png",128,128,4,6,25);
}

Explosive_Missle::~Explosive_Missle(){delete explosion;}

void Explosive_Missle::Update(projectile_instance_data* data)
{
    Player_ProjectileData::Update(data);
    trail.Update(speed,*data,effects);
}
void Explosive_Missle::On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects)
{
    data->active = false;
    bullet_container->add_projectile(this->explosion,data->getCenter()); //Activating the explosion
    camera->Shake_It_Baby(8,3);
    PlaySound(hit_sfx);
}

//----------------------------------------------------------------------------------------------------------
// Explosive Missle
//----------------------------------------------------------------------------------------------------------

Echo_Shot::Echo_Shot(int damage,int speed,Projectile_Container * bullet_container,Enemy_Container * enemy_container,visualEffects_System * effects)
    : Player_ProjectileData(0,speed,(Vector2){32,32})
{
    this->texture = LoadTexture("resources/PlayerSprites/Echo_Shot_Projectile.png");
    this->bullet_container = bullet_container;
    this->effects = effects;

    this->trail.set_trail("resources/PlayerSprites/Echo_Shot_Trail.png",64,64,4,10,20);

    this->echo_explosion = new Echo_Explosion(10,bullet_container,enemy_container,effects);
    this->echo_explosion->Set_ExplosionData(10,64,7);
    this->echo_explosion->Set_ExplosionAnimation("resources/PlayerSprites/Echo_Explosion.png",128,128,11,30);
}

void Echo_Shot::Update(projectile_instance_data * data)
{
    Player_ProjectileData::Update(data);
    trail.Update(speed,*data,effects);
}

void Echo_Shot::On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects)
{
    data->active = false;
    bullet_container->add_projectile(echo_explosion,data->getCenter());
}

/*
void Explosion::Init_Instance(projectile_instance_data* data)
{
    for (int i = 0; i < max_explosions; i++)
    {
        if (active_instances[i] == -1)
        {
            active_instances[i] = data->ID;
            anim_instances[i] = effects->add(explosion_Animation,data->getCenter());
            //exploded[i] = false;
            return;
        }
    }
}

void Explosion::Deactive_Instance(int index)
{
    active_instances[index] = -1;
}

Explosion::Explosion(Enemy_Container * enemy_container,visualEffects_System * effects,int damage,int radius,animated_sprite * Anim,int activation_frame) 
    : Player_ProjectileData(damage,0,(Vector2){0,0})
{
    this->enemy_container = enemy_container;
    this->effects = effects;
    this->radius = radius;
    this->explosion_Animation = Anim;
    this->activation_frame = activation_frame;

    std::fill_n(active_instances,max_explosions,-1);
}

Explosion::Explosion(Enemy_Container * enemy_container,visualEffects_System * effects) : Player_ProjectileData(0,0,(Vector2){0,0})
{
    this->enemy_container = enemy_container;
    this->effects = effects;

    std::fill_n(active_instances,max_explosions,-1);
}

void Explosion::Set_ExplosionData(int damage,int radius,int activation_frame)
{
    this->damage = damage;
    this->radius = radius;
    this->activation_frame = activation_frame;
}

void Explosion::Set_ExplosionAnimation(const char * texture_dir,int width, int height,int total_frames,int fps)
{
    this->explosion_Animation = new animated_sprite();
    explosion_Animation->set_spritesheet(LoadTexture(texture_dir),width,height,total_frames,fps,false);
}

void Explosion::Update(projectile_instance_data* data)
{
    for (int i = 0; i < max_explosions; i++)
    {
        if (data->ID == active_instances[i])
        {
            if (anim_instances[i]->current_frame == activation_frame)
            {
                AOE_damage(data);
                Deactive_Instance(i);
                data->active = false;
            }
            return;
        }
    }
    Init_Instance(data);
}

void Explosion::AOE_damage(projectile_instance_data* data)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (enemy_container->get_instance(i)->get_status() == ACTIVE 
            && CheckCollisionCircleRec(data->getCenter(),radius,enemy_container->get_instance_data(i)->hitbox))
        {
            enemy_container->get_instance(i)->Take_Damage(damage);
        }
    }
}
Explosion::~Explosion(){delete explosion_Animation;}
void Explosion::Draw(projectile_instance_data* data){}
void Explosion::On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects){}

Explosive_Missle::Explosive_Missle(int damage,int speed,Shaky_Camera * camera,Projectile_Container * bullet_container,Enemy_Container * enemy_container,visualEffects_System * effects)
    : Player_ProjectileData(0,speed,(Vector2){0,0})
{
    this->camera = camera;
    this->bullet_container = bullet_container;
    this->effects = effects;
}
*/
/*
Echo_Explosion::Echo_Explosion(Projectile_Container * bullet_container,Enemy_Container * enemy_container,visualEffects_System * effects,int damage,float radius,animated_sprite * Anim,int activation_frame)
    : Explosion(enemy_container,effects,damage,radius,Anim,activation_frame)
{
    this->bullet_container = bullet_container;
}

void Echo_Explosion::AOE_damage(projectile_instance_data* data)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (enemy_container->get_instance(i)->get_status() == ACTIVE 
            && CheckCollisionCircleRec(data->getCenter(),radius,enemy_container->get_instance_data(i)->hitbox))
        {
            enemy_container->get_instance(i)->Take_Damage(damage);
            if (enemy_container->get_instance(i)->get_status() == DEFEATED)
            {
                bullet_container->add_projectile(this,enemy_container->get_instance(i)->Get_Position());
            }
        }
    }
}
    */