#include "level_system/ParallaxBackground.h"
//#include <iostream>

void ParallaxBackground::InsertLayer(const char * textureDir,float speed)
{
    this->layerTexture.push_back(LoadTexture(textureDir));
    this->layerSpeed.push_back(speed);
    this->OriginalSpeed.push_back(speed);
    this->layerPosition.push_back(0.0f);
}

void ParallaxBackground::init(int x,int y)
{
    position.x = x;
    position.y = y;

    InsertLayer("resources/Parallax_BackGround_1.png",BACKGROUND_1_SPEED);
    InsertLayer("resources/Parallax_BackGround_2.png",BACKGROUND_2_SPEED);
    InsertLayer("resources/Parallax_BackGround_3.png",BACKGROUND_3_SPEED);
    //std::cout << "Here im here\n\n";
}

void ParallaxBackground::Draw()
{
    //DrawTexturePro(background1,selectedSegment1,destination,(Vector2){0,0},0.0f,WHITE);
    //DrawTexturePro(background2,selectedSegment2,destination,(Vector2){0,0},0.0f,WHITE);
    Vector2 texturePos,texturePos2;
    texturePos.y = position.y;
    texturePos2.y = position.y;


    for (int i = 0; i < layerTexture.size(); i++)
    {
        texturePos.x = position.x + layerPosition[i];
        texturePos2.x = texturePos.x + layerTexture[i].width;

        DrawTextureEx(layerTexture[i],texturePos,0.0f,1.0f,WHITE);
        DrawTextureEx(layerTexture[i],texturePos2,0.0f,1.0f,WHITE);
    }
}

void ParallaxBackground::Update()
{
    for (int i = 0; i < layerPosition.size(); i++)
    {
        layerPosition[i] -= layerSpeed[i];

        if ((layerPosition[i] + layerTexture[i].width) <= position.x)
        {
            layerPosition[i] = layerPosition[i] + layerTexture[i].width;
        }
    }
    
}

void ParallaxBackground::speedUp(float speed_increase)
{
    for (int i = 0; i < layerSpeed.size(); i++)
    {
        layerSpeed[i] += speed_increase;
    }
}

void ParallaxBackground::resetSpeed()
{
    for (int i = 0; i < layerSpeed.size(); i++)
    {
        layerSpeed[i] = OriginalSpeed[i];
    }
    
}

ParallaxBackground::~ParallaxBackground()
{
    for (Texture2D texture : layerTexture)
    {
        UnloadTexture(texture);
    }
}