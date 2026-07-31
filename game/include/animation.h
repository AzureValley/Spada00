#pragma once
#include "raylib.h"
#include "timer.h"
#include <iostream>
#define MAX_EFFECTS 50

class animated_sprite
{
public:
    Texture2D sprite_sheet;
    Rectangle selected_sprite;
    Cooldown frame_timer;
    Vector2 position;
    int max_frames,current_frame;
    bool looping,Playing;

    void Draw(); // on it's own postion, like a barrier, we want it to change position an follow the player
    void Draw(Vector2 position); // on a fixated position
    void Draw(Vector2 position,int selected_frame,Color color); // on a Specific Frame
    void Update();
    void Reset();
    bool Active();
    bool Valid();

    animated_sprite();
    animated_sprite(Texture2D sprite_sheet,int width,int height,int total_frames,float fps,bool looping);
    void set_spritesheet(Texture2D sprite_sheet,int width,int height,int total_frames,float fps,bool looping);
    void set_position(int pos_x,int pos_y);
    ~animated_sprite();
};

//when i want multiple animations with single sprite anim
struct Sprite_Instance
{
    //animated_sprite * Sprite;
    int max_frames,current_frame;
    bool active;
    Cooldown frame_timer;
    animated_sprite * Sprite_Data;

    Vector2 position;
    Vector2 * Dynamic_position;

    Sprite_Instance();
    void Set(animated_sprite * Sprite);
    void SetPosition(int x,int y);
    void Draw();
    void DrawColored(Color color);
    void Update();
};

//i want two modes:
// - One that gives the sprite animation and position be its own responsability, and the System will just draw it
// - the other will let the system take responsability on animating it, good for multiple instances of the same animation playing
struct visualEffects_System
{
public:
    animated_sprite * sprites[MAX_EFFECTS];
    Sprite_Instance Instances[MAX_EFFECTS];
    visualEffects_System();

    void add(animated_sprite * sprite); // adding without instance
    Sprite_Instance * add(animated_sprite * sprite, Vector2 * position); // adding an instance to dynamic position 
    Sprite_Instance * add(animated_sprite * sprite, int x_pos, int y_pos); // adding with instance on a fixated position
    Sprite_Instance * add(animated_sprite * sprite, Vector2 position);
    
    void Draw();
    void Update();
    void Clear();
};

//A camera, that Shakes, that's it
//The project doesn't need a Camera but i love Camera Shakes soooo... Yeah
class Shaky_Camera
{
public:
    Camera2D Data;
    int ShakeFrames,currentFrame,magnetude;
    bool shakinIt;

    Shaky_Camera();

    void Shake_It_Baby(int magnetude,int frames);
    void Keep_Shaking_It();
};
