#include "resolution.h"


Vector2 GetVirtualMousePosition()
{
    Vector2 VirtualMouse;
    float scale = MIN((float)GetScreenWidth()/(float)InitialWidth,(float)GetScreenHeight()/(float)InitialHeight);
    VirtualMouse.x = (GetMousePosition().x - (GetScreenWidth() - (InitialWidth*scale))*0.5f)/scale;
    VirtualMouse.y = (GetMousePosition().y - (GetScreenHeight() - (InitialHeight*scale))*0.5)/scale;
    return VirtualMouse;
}

void DrawScaled(RenderTexture2D target,std::function<void()> DrawCallBack)
{
    //RenderTexture2D target = LoadRenderTexture(InitialWidth,InitialHeight);
    //SetTextureFilter(target.texture,TEXTURE_FILTER_BILINEAR);
    float Scale = MIN((float)GetScreenWidth()/InitialWidth, (float)GetScreenHeight()/InitialHeight);

    BeginTextureMode(target);
       DrawCallBack();
       DrawText(TextFormat("%d",GetFPS()),20,200,20,RED);
    EndTextureMode();

    BeginDrawing();
        DrawTexturePro(target.texture, (Rectangle){ 0.0f, 0.0f, (float)target.texture.width, (float)-target.texture.height },
                           (Rectangle){ (GetScreenWidth() - ((float)InitialWidth*Scale))*0.5f, (GetScreenHeight() - ((float)InitialHeight*Scale))*0.5f,
                           (float)InitialWidth*Scale, (float)InitialHeight*Scale }, (Vector2){ 0, 0 }, 0.0f, WHITE);
    EndDrawing();
}