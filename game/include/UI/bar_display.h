#include "raylib.h"
#pragma once

//Function to help draw Health bars and such
void DrawBarSegment(Texture2D texture,int frame,float width,float height, int offset,float size,Vector2 position);
void DrawBarShadow(Texture2D texture,float width,float height,int filling_offset,int filling_frame,Vector2 position,Color tint);