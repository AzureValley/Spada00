#pragma once
#include "raylib.h"
#include "enemy/enemy_data_list.h"
#include "projectiles/projectile.h"
#include "player/player.h"
#include "animation.h"
#include "timer.h"

#include <vector>
#include <string>
#include <memory>
#include <map>

#define spawn_Interval 1.5
#define spawn_range 5

struct EnemyType_List //Pre Alocate all Enemies behaviour
{
    std::vector<Texture2D> enemy_textures;
    std::vector<Sound> enemy_sounds; //maybe i might use it, or not..
    
    std::map<std::string,std::unique_ptr<enemy_data>>Enemies;

    //void addType(const char * strKey,std::unique_ptr<enemy_data> Enemy);
    void addType(const char * strKey,enemy_data * enemyType);
    void Init(Player* player_ship,Enemy_Container* enemy_container,Projectile_Container* projectile_container,visualEffects_System * effects);
    
    enemy_data * getEnemyData(const char * str);

    ~EnemyType_List();
};

struct SpawnData
{
    std::vector<std::string> typeNames;
    std::vector<Vector2> positionAdjustment;

    bool random_position; 
    //^ if the flag is set to false,it will spawn it on position1
    //if true, it will spawn between position 1 and 2
    Vector2 position1,position2;

    void addEnemy(const char * typeName,Vector2 positionAdjustment);
    void setFixedPosition(Vector2 position);
    void setRandomPosition(Vector2 position1,Vector2 position2);

    void Spawn(EnemyType_List * typeList,Enemy_Container * container);
};

struct Enemy_Spawner
{
    Cooldown spawn_timer;

    EnemyType_List enemyTypes;
    std::vector<SpawnData> spawn_data;

    Player* player_ship;
    Enemy_Container* enemy_container;
    Projectile_Container* projectile_container;
    visualEffects_System * effects;

    void addSpawnData();
    void addSpawnData(SpawnData data);
    void DeclareEnemySpawns(); //<- gonna be huge so will declare it on another file separate from others

    void Init(Player* player_ship,Enemy_Container* enemy_container,Projectile_Container* projectile_container,visualEffects_System * effects);
    void Spawn(int Difficulty);

    ~Enemy_Spawner();
};


/*
struct enemy_spawn//Holds Enemies it will Spawn, could be one, or more at the same time
{
    std::vector<enemy_data*> enemies;
    std::vector<Vector2> position_adjustment;

    //if set to true, it will spawn on this exact position
    //if false (by default), it will use it as a range where it will spawn on the y axis
    bool fixed_position;
    Vector2 spawn_position; 

    void add(enemy_data* enemy,Vector2 position_adjustment);
    //void spawn(Enemy_Container* enemy_container,Vector2 position);
    //void spawn(Enemy_Container* enemy_container);
    void spawn(Enemy_Container* enemy_container);
};

struct level_Spawns //The type of enemies a certain level Might Spawn
{
    std::vector<enemy_spawn> Enemy_Spawn;
    std::vector<int> Spawn_Chance;

    //void add_Spawn(enemy_spawn spawn, int chance);
    void add_Spawn(enemy_spawn spawn, int chance, Vector2 spawn_range);
    void add_Spawn(enemy_spawn spawn, int chance, int spawn_point);
    void spawn(Enemy_Container* Enemy_Container);
};


struct enemy_spawner
{
    Cooldown Spawn_Timer;

    std::vector<level_Spawns> Level_Spawn_List;
    std::vector<Texture2D> Enemy_texture;

    Player* player_ship;
    Enemy_Container* enemy_container;
    Projectile_Container* projectile_container;
    visualEffects_System * effects;
    //animated_effect* Animated_Effects;

    //Methods
    enemy_spawner(Player* player_ship,Enemy_Container* enemy_container,Projectile_Container* projectile_container,visualEffects_System * effects);
    void Set_Spawn_List();
    void Set_Textures();
    void Spawn(int dificulty);
};
*/