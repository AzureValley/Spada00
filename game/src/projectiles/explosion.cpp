#include "projectiles/explosion.h"
#include <iostream>

Explosion_Instance::Explosion_Instance(){
    this->active = false; 
    this->ID = -1;
}

void Explosion_Instance::activate(int Instance_ID, Sprite_Instance * anim_data)
{
    this->active = true;
    this->ID = Instance_ID;
    this->anim_data = anim_data;
}
void Explosion_Instance::de_activate(){this->active = false; this->ID = -1;}

bool Explosion_Instance::can_Explode(int activation_frame)
{
    if (activation_frame <= anim_data->current_frame)
    {
        return true;
    }
    return false;
}

void Explosion::Init_Instance(projectile_instance_data* data)
{
    std::cout << "Got here\n";
    for (Explosion_Instance &instance : explosion_instances)
    {
        std::cout << "boop";
        if (!instance.active)
        {
            //std::cout << "i don't think im here....\n";
        
            //Sprite_Instance* anim_data = effects->add(explosion_Animation,data->getCenter());
            //instance.activate(data->ID,effects->add(explosion_Animation,data->getCenter()));
            instance.active = true;
            instance.ID = data->ID;
            instance.anim_data = effects->add(explosion_Animation,data->getCenter());

            std::cout << "\nim there!\n";

            return;
        }
    }
}

Explosion::Explosion(int Max_Explosions,Enemy_Container * enemy_container,visualEffects_System * effects) : projectile_data(0,0,Vector2{0,0})
{
    this->affiliation = PLAYER;
    this->enemy_container = enemy_container;
    this->effects = effects;

    explosion_instances.reserve(Max_Explosions);
    for (int i = 0; i < Max_Explosions; i++)
    {
        explosion_instances.push_back(*(new Explosion_Instance()));
    }
}

void Explosion::Set_ExplosionData(int damage,int radius,int activation_frame)
{
    this->damage = 0;
    this->explosion_dmg = damage;
    this->radius = radius;
    this->activation_frame = activation_frame;
}

void Explosion::Set_ExplosionAnimation(const char * texture_dir,int width, int height,int total_frames,int fps)
{
    this->explosion_Animation = new animated_sprite();
    explosion_Animation->set_spritesheet(LoadTexture(texture_dir),width,height,total_frames,fps,false);
}
//This fucker down there
void Explosion::Update(projectile_instance_data* data)
{
    for (Explosion_Instance &instance : explosion_instances)
    {
        std::cout << "checking "<< "Data: "<< data->ID << "Instance: "<< instance.ID << "\n";
        if (data->ID == instance.ID)
        {
            //std::cout << "checking\n";
            if (instance.can_Explode(activation_frame))
            {
                AOE_damage(data);
                instance.de_activate();
                data->active = false;
                std::cout << "arrived\n";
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
            //enemy_container->get_instance(i)->Take_Damage(explosion_dmg);
            enemy_container->dealDamage(i,explosion_dmg);
        }
    }
}
Explosion::~Explosion(){delete explosion_Animation;}
void Explosion::Draw(projectile_instance_data* data){}
void Explosion::On_Hit_Effect(projectile_instance_data* data,visualEffects_System * effects){}

Echo_Explosion::Echo_Explosion(int Max_Explosions,Projectile_Container * bullet_container,Enemy_Container * enemy_container,visualEffects_System * effects)
 : Explosion(Max_Explosions,enemy_container,effects)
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
            enemy_container->get_instance(i)->Take_Damage(explosion_dmg);
            if (enemy_container->get_instance(i)->get_status() == DEFEATED)
            {
                bullet_container->add_projectile(this,enemy_container->get_instance(i)->Get_Position());
            }
        }
    }
}