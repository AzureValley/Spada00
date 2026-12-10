#include "enemy/enemy.h"

//-------------------------------------------------------------------------------------------------------
//Enemy Player_Data methods, keep in mind it will work with the instance Rectangle data
//-------------------------------------------------------------------------------------------------------
enemy_data::enemy_data(Texture2D texture, int hitbox_width, int hitbox_height, int hp, int speed){
    this->texture = texture;
    this->size.x = hitbox_width;
    this->size.y = hitbox_height;
    this->Max_Hp = hp;
    this->speed = speed;

    this->collision_damage = 3;
    this->credit_reward = 1;
}

enemy_data::enemy_data(int hitbox_width, int hitbox_height, int hp, int speed)
{
    this->size.x = hitbox_width;
    this->size.y = hitbox_height;
    this->Max_Hp = hp;
    this->speed = speed;

    this->collision_damage = 3;
    this->credit_reward = 1; 
}

enemy_data::~enemy_data(){}

void enemy_data::Draw(enemy_instance_data data)
{
    if (spriteSheet.Valid())
    {
        data.sprite_instance.SetPosition(data.hitbox.x + data.hitbox.width/2,data.hitbox.y+data.hitbox.height/2);
        data.sprite_instance.DrawColored(data.color);
        //data.sprite_instance.Update();
    }
    else
    {
        DrawTexture(this->texture,data.hitbox.x,data.hitbox.y,data.color);
    }

    if (DISPLAY_HITBOXES == true)
    {
        DrawRectangleLinesEx(data.hitbox,3,RED);
    }
}

void enemy_data::Take_Damage(enemy_instance_data * data, int amount)
{
    data->Hp -= amount;
}

void enemy_data::Reset(){}
//-------------------------------------------------------------------------------------------------------
//Enemy Instance methods
//-------------------------------------------------------------------------------------------------------
enemy_instance::enemy_instance(){
    this->data.Hp = 0;
    this->data.ID = 0;
    this->data.hitbox = (Rectangle){0,0,0,0};
    this->behaviour_data = nullptr;
    this->data.color = WHITE;
    this->data.DamageFlashFrames = 0;
}

enemy_instance::~enemy_instance(){}

status enemy_instance::get_status()
{
    if (this->data.Hp <= 0)
    {
        return DEFEATED;
    }
    if (data.hitbox.x + data.hitbox.width <= 0)
    {
        return OUT_OF_BOUNDS;
    }
    return ACTIVE;
}

void enemy_instance::set_data(enemy_data *behaviour_data){
    this->behaviour_data = behaviour_data;
    data.Hp = behaviour_data->Max_Hp;
    data.hitbox.width = behaviour_data->size.x;
    data.hitbox.height = behaviour_data->size.y;
    data.sprite_instance.Set(&behaviour_data->spriteSheet);
    data.sprite_instance.active = true;
}

void enemy_instance::set_position(Vector2 position){
    data.hitbox.x = position.x - (data.hitbox.width/2);
    data.hitbox.y = position.y - (data.hitbox.height/2);
}

void enemy_instance::Take_Damage(int amount){
    this->behaviour_data->Take_Damage(&this->data,amount);
    this->data.color = RED;
    this->data.DamageFlashFrames = DAMAGE_FLASH_FRAMES;
}

void enemy_instance::Remove()
{
    this->data.hitbox.x = -200;
}

enemy_instance_data* enemy_instance::get_data(){
    return &this->data;
}

enemy_data* enemy_instance::get_behaviour_data(){
    return this->behaviour_data;
}

Rectangle enemy_instance::Get_Hitbox()
{
    return this->data.hitbox;
}

Vector2 enemy_instance::Get_Position()
{
    return (Vector2){data.hitbox.x + (data.hitbox.width/2),data.hitbox.y + (data.hitbox.height/2)};
}

void enemy_instance::Draw(){
    behaviour_data->Draw(this->data);
}

void enemy_instance::Update(){
    behaviour_data->Update(&this->data);
    if (behaviour_data->spriteSheet.Valid())
    {
        data.sprite_instance.Update();   
    }
    if (data.DamageFlashFrames < 0)
    {
        data.color = WHITE;
    }else
    {
        data.DamageFlashFrames--;
    }  
}

//-------------------------------------------------------------------------------------------------------
//Enemy Container Methods
//-------------------------------------------------------------------------------------------------------
Enemy_Container::Enemy_Container()
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        this->instances[i].data.ID = i; //Giving each instance on the Array it's unique ID
    }
}

Enemy_Container::~Enemy_Container()
{
    UnloadSound(deathSfx);
}

enemy_instance* Enemy_Container::get_instance(int index)
{
    return &this->instances[index];
}

enemy_instance_data* Enemy_Container::get_instance_data(int index){
    return this->instances[index].get_data();
}

enemy_data* Enemy_Container::get_enemy_behaviour(int index){
    return this->instances[index].get_behaviour_data();
}

void Enemy_Container::setup_deathAnims()
{
    deathSfx = LoadSound("resources/enemy_explosion.mp3");
    smallEnemyDeath.set_spritesheet(LoadTexture("resources/EnemySprites/Small_Enemy_Death.png"),64,64,8,15,false);
    mediumEnemyDeath.set_spritesheet(LoadTexture("resources/EnemySprites/Medium_Enemy_Death.png"),128,128,13,15,false);
}

int Enemy_Container::add_instance(enemy_data *data, int x_pos, int y_pos)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (this->instances[i].get_status() != ACTIVE)
        {
            instances[i].set_data(data);
            instances[i].set_position((Vector2){(float)x_pos,(float)y_pos});
            return i;
        }
    }
    return -1;
}

void Enemy_Container::set_DeathCallback(std::function<void (int)> callBack_func)
{
    this->enemyDeath_Callback = callBack_func;
}

void Enemy_Container::Enemy_Death_Effects(int enemy_id,visualEffects_System * effects)
{
    enemy_instance * selectedEnemy = get_instance(enemy_id);
    switch (selectedEnemy->get_behaviour_data()->category)
    {
    case SMALL:
        effects->add(&smallEnemyDeath,selectedEnemy->Get_Position());
        break;
    case MEDIUM:
        effects->add(&mediumEnemyDeath,selectedEnemy->Get_Position());
        break;
    case LARGE:
        
        break;
    default:
        break;
    }
    SetSoundPitch(deathSfx,0.1f*(float)GetRandomValue(6,10));
    PlaySound(deathSfx);
}

void Enemy_Container::dealDamage(int enemy_id,int amount,visualEffects_System * effects)
{
    this->get_instance(enemy_id)->Take_Damage(amount);
    if (get_instance(enemy_id)->get_status() == DEFEATED)
    {
        enemyDeath_Callback(enemy_id);
        Enemy_Death_Effects(enemy_id,effects);
    }
}

void Enemy_Container::Update(){
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (this->instances[i].get_status() == ACTIVE)
        {
            this->instances[i].Update();
        }
    }
}

void Enemy_Container::Draw(){
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (this->instances[i].get_status() == ACTIVE)
        {
            this->instances[i].Draw();
        }
    }
}

void Enemy_Container::Clear()
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
       this->instances[i].data.Hp = 0;
       // this->instances[i].Take_Damage(this->instances[i].data.Hp);
    }
    
}