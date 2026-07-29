#include "UI/bar_display.h"

void DrawBarSegment(Texture2D texture,int frame,float width,float height, int offset,float size,Vector2 position)
{
    Rectangle src = (Rectangle){width*frame+offset,0,width-offset,height};
    Rectangle dest = (Rectangle){position.x+offset,position.y,width-offset,height};

    src.width = src.width * size;
    dest.width = dest.width * size;

    DrawTexturePro(texture,src,dest,(Vector2){0,0},0,WHITE);
}

void DrawBarShadow(Texture2D texture,float width,float height,int filling_offset,int filling_frame,Vector2 position,Color tint)
{
    Rectangle src = (Rectangle){0,0,width,height};
    Rectangle dest = (Rectangle){position.x,position.y,width,height};

    DrawTexturePro(texture,src,dest,(Vector2){0,0},0,tint);

    src.x = filling_frame*width + filling_offset;
    src.width -= filling_offset;
    dest.x += filling_offset;
    dest.width -= filling_offset;

    DrawTexturePro(texture,src,dest,(Vector2){0,0},0,tint);
}
