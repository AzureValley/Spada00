#pragma once
#include "raylib.h"
#include <functional>

class Button
{    
public:
    Texture2D texture,hover_texture;
    Rectangle detection_rec;
    std::function<void()> Action;
    
    Button();
    Button(Texture2D texture,Texture2D hover_texture,int pos_x,int pos_y,std::function<void()> callback);

    void Init(Texture2D texture,Texture2D hover_texture,Vector2 position,std::function<void()> callback);
    void Update();
    void Draw();
};

