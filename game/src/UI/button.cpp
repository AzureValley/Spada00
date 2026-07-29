#include "UI/button.h"
#include "resolution.h"

Button::Button(){}

Button::Button(Texture2D texture,Texture2D hover_texture,int pos_x,int pos_y,std::function<void()> callback)
{
    this->Init(texture,hover_texture,(Vector2){pos_x,pos_y},callback);
}

void Button::Init(Texture2D texture,Texture2D hover_texture,Vector2 position,std::function<void()> callback)
{
    this->texture = texture;
    this->hover_texture = hover_texture;
    this->Action = callback;

    this->detection_rec = (Rectangle){position.x,position.y,texture.width,texture.height};
}

void Button::Update()
{
    if (CheckCollisionPointRec(GetVirtualMousePosition(),this->detection_rec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        this->Action();
    }
}

void Button::Draw()
{
    if (CheckCollisionPointRec(GetVirtualMousePosition(),this->detection_rec))
    {
        DrawTexture(hover_texture,detection_rec.x,detection_rec.y,WHITE);
    }else
    {
        DrawTexture(texture,detection_rec.x,detection_rec.y,WHITE);
    }
    
    
}