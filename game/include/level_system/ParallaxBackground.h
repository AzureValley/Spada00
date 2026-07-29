#pragma once
#include "raylib.h"
#include "raymath.h"
#include <vector>

#define BACKGROUND_1_SPEED 1   
#define BACKGROUND_2_SPEED 2
#define BACKGROUND_3_SPEED 5

//Change this when using a different background image
#define BACKGROUND_1_FRAMES 3
#define BACKGROUND_2_FRAMES 3

struct ParallaxBackground
{
    std::vector<Texture2D> layerTexture;
    std::vector<float> layerSpeed;
    std::vector<float> OriginalSpeed;
    std::vector<float> layerPosition;

    Vector2 position;
    Rectangle destination;

    void InsertLayer(const char * textureDir,float speed);

    void init(int x,int y);
    void Draw();
    void Update();

    void speedUp(float Speed_Increase);
    void resetSpeed();
    ~ParallaxBackground();
};
