#include "enemy/enemy_spawner.h"
#include <random>
#include <iostream>

void EnemyType_List::addType(const char * strKey,enemy_data * enemyType)
{
    std::string name = strKey;
    std::unique_ptr<enemy_data> uPtr;
    uPtr.reset(enemyType);

    Enemies.emplace(name,std::move(uPtr));
}

enemy_data * EnemyType_List::getEnemyData(const char * str)
{
    return Enemies[str].get();
}

EnemyType_List::~EnemyType_List()
{
    for (Texture2D texture : enemy_textures)
    {
        UnloadTexture(texture);
    }

    for (Sound sound : enemy_sounds)
    {
        UnloadSound(sound);
    }
}

void SpawnData::addEnemy(const char * typeName,Vector2 positionAdjustment)
{
    std::string str = typeName;
    this->typeNames.push_back(str);
    this->positionAdjustment.push_back(positionAdjustment);
}

void SpawnData::setFixedPosition(Vector2 position)
{
    random_position = false;
    this->position1 = position;
}

void SpawnData::setRandomPosition(Vector2 position1,Vector2 position2)
{
    random_position = true;
    this->position1 = position1;
    this->position2 = position2;
}

void SpawnData::Spawn(EnemyType_List * typeList,Enemy_Container * container)
{
    if (random_position)
    {
        int RandX,RandY;
        RandX = GetRandomValue(position1.x,position2.x);
        RandY = GetRandomValue(position1.y,position2.y);
        for (int i = 0; i < typeNames.size(); i++)
        {
            container->add_instance(
                typeList->getEnemyData(typeNames[i].c_str()),
                positionAdjustment[i].x + RandX,
                positionAdjustment[i].y + RandY
            );
        }
    }
    else
    {
        for (int i = 0; i < typeNames.size(); i++)
        {
            container->add_instance(
                typeList->getEnemyData(typeNames[i].c_str()),
                positionAdjustment[i].x + position1.x,
                positionAdjustment[i].y + position1.y
            );
        }
    } 
}

void Enemy_Spawner::addSpawnData()
{
    this->spawn_data.push_back(SpawnData());
}

void Enemy_Spawner::addSpawnData(SpawnData data)
{
    this->spawn_data.push_back(data);
}

void Enemy_Spawner::Init(Player* player_ship,Enemy_Container* enemy_container,Projectile_Container* projectile_container,visualEffects_System * effects)
{
    this->enemyTypes.Init(player_ship,enemy_container,projectile_container,effects);
    this->player_ship = player_ship;
    this->enemy_container = enemy_container;
    this->projectile_container = projectile_container;
    this->effects = effects;

    spawn_timer.Set_Timer(spawn_Interval,true);    
}

void Enemy_Spawner::Spawn(int Difficulty)
{
    spawn_timer.Update();
    if (spawn_timer.Is_Active())
    {
        spawn_timer.Reset();
        int min,max,RandomValue;
        if (Difficulty+spawn_range >= spawn_data.size())
        {
            max = spawn_data.size()-1;
        }else
        {
            max = Difficulty+spawn_range;
        }
        
        min = max - 5;
        if (min < 0)
        {
            min = 0;
        }

        RandomValue = GetRandomValue(min,max);
        this->spawn_data[RandomValue].Spawn(&this->enemyTypes,this->enemy_container);
        std::cout << RandomValue;
        std::cout << "\nMin: ";
        std::cout << min;
        std::cout << "\nMax: ";
        std::cout << max;
    }
}

Enemy_Spawner::~Enemy_Spawner(){}

/*
void enemy_spawn::add(enemy_data* enemy,Vector2 position_adjustment)
{
    this->enemies.push_back(enemy);
    this->position_adjustment.push_back(position_adjustment);
}

void enemy_spawn::spawn(Enemy_Container* Enemy_Container)
{
    Vector2 position = this->spawn_position;
    if (!fixed_position)
    {
        position.y = GetRandomValue(spawn_position.x,spawn_position.y);
        position.x = GetScreenWidth();
    }

    for (int i = 0; i < this->enemies.size(); i++)
    {
        
        Enemy_Container->add_instance(enemies[i],
            position.x + position_adjustment[i].x,
            position.y + position_adjustment[i].y);
        
       //Enemy_Container->add_instance(enemies[i],position.x,position.y);
    }
}

void level_Spawns::add_Spawn(enemy_spawn spawn, int chance, Vector2 spawn_range)
{
    spawn.fixed_position = false;
    spawn.spawn_position = spawn_range;
    this->Enemy_Spawn.push_back(spawn);
    
    for (int i = 0; i < Spawn_Chance.size(); i++)
    {
        chance += Spawn_Chance.at(i);
    }
    
    this->Spawn_Chance.push_back(chance);
}

void level_Spawns::add_Spawn(enemy_spawn spawn, int chance, int spawn_point)
{
    spawn.fixed_position = true;
    spawn.spawn_position = (Vector2){GetScreenWidth(),spawn_point};
    this->Enemy_Spawn.push_back(spawn);

    for (int i = 0; i < Spawn_Chance.size(); i++)
    {
        chance += Spawn_Chance.at(i);
    }
    
    this->Spawn_Chance.push_back(chance);
}

void level_Spawns::spawn(Enemy_Container* Enemy_Container)
{
    int random_number = rand() % 100 + 1;
    for (int i = 0; i < Enemy_Spawn.size(); i++)
    {
        if (Spawn_Chance[i] >= random_number)
        {
            this->Enemy_Spawn[i].spawn(Enemy_Container);
            break;
        }
    }
}

enemy_spawner::enemy_spawner(Player* player_ship,Enemy_Container* Enemy_Container,Projectile_Container* Projectile_Container,visualEffects_System * effects)
{
    this->player_ship = player_ship;
    this->enemy_container = Enemy_Container;
    this->projectile_container = Projectile_Container;
    this->effects = effects;
    //this->Animated_Effects = Animated_Effects;

    
    Spawn_Timer.Set_Timer(spawn_Interval,true);

    this->Set_Spawn_List();
}

void enemy_spawner::Spawn(int dificulty)
{
    float rand_num = (float)gameplay_height_min + rand() % 400;

    Spawn_Timer.Update();
    if (Spawn_Timer.Is_Active())
    {
        if (dificulty < Level_Spawn_List.size())
        {
            Level_Spawn_List[dificulty].spawn(this->enemy_container);
        }
        else
        {
            Level_Spawn_List[Level_Spawn_List.size() - 1].spawn(this->enemy_container);
        }
        Spawn_Timer.Reset();
    }
}
*/