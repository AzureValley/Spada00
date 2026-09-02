#include "enemy/enemy_spawner.h"
#include "resolution.h"

/*
    for a bigger project using another file and parsing it may be better
    like json, containing the data of each individual level perharps
    it's messy but it will do the trick
*/

void EnemyType_List::Init(Player* player_ship,Enemy_Container* enemy_container,Projectile_Container* projectile_container,visualEffects_System * effects)
{
    enemy_textures.push_back(LoadTexture("resources/EnemySprites/Rotator.png"));
    addType("Rotator",new Rotator(enemy_textures.back(),48,48,2,6));

    enemy_textures.push_back(LoadTexture("resources/EnemySprites/Gunner.png"));
    addType("Gunner",new gunner(enemy_textures.back(),128,60,5,1,projectile_container));

    addType("Bouncer",new bouncer(5,8));
}

void Enemy_Spawner::DeclareEnemySpawns()
{
    SpawnData data00;
    data00.addEnemy("Rotator",(Vector2){0,0});
    data00.setFixedPosition((Vector2){InitialWidth+64,200});

    addSpawnData(data00);

    SpawnData data01;
    //data01.addEnemy("Rotator",(Vector2){64,50});
    data01.addEnemy("Gunner",(Vector2){0,0});
    data01.setRandomPosition((Vector2){InitialWidth+64,100},(Vector2){InitialWidth+64,InitialHeight-150});
    addSpawnData(data01);

    SpawnData data02;
    data02.addEnemy("Rotator",(Vector2){40,-32});
    data02.addEnemy("Rotator",(Vector2){0,0});
    data02.addEnemy("Rotator",(Vector2){40,32});
    data02.setRandomPosition((Vector2){InitialWidth+64,100},(Vector2){InitialWidth+64,InitialHeight-150});
    addSpawnData(data02);

    SpawnData data03;
    data03.addEnemy("Bouncer",(Vector2){0,0});
    data03.setFixedPosition((Vector2){InitialWidth,200});
    addSpawnData(data03);
}

/*
void enemy_spawner::Set_Textures()
{
    Enemy_texture.push_back(LoadTexture("resources/placeholder.png"));
}

void enemy_spawner::Set_Spawn_List()
{
    this->Set_Textures();
    //enemy Setup
    Rotator *rotator = new Rotator(Enemy_texture[0],32,32,1,3);

    //level 0
    enemy_spawn spawn00;
    spawn00.add(rotator,(Vector2){0,0});

    enemy_spawn spawn01;
    spawn01.add(rotator,(Vector2){20,10});
    spawn01.add(rotator,(Vector2){-20,-20});
    
    level_Spawns level00;
    level00.add_Spawn(spawn00,50,Vector2{100,420});
    level00.add_Spawn(spawn01,50,350);

    this->Level_Spawn_List.push_back(level00);
    //level 1

    //level 2
}
*/