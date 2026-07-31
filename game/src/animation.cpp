#include "animation.h"
#include <iostream>
//----------------------------------------------------------------------------------------------------------------------------
// Animated Sprite
//----------------------------------------------------------------------------------------------------------------------------
animated_sprite::animated_sprite()
{
    selected_sprite = (Rectangle){0,0,0,0};
    max_frames = 0;
    current_frame = 0;
    frame_timer.Set_Timer(0,false);
    looping = false;
}

animated_sprite::animated_sprite(Texture2D sprite_sheet,int width,int height,int total_frames,float fps,bool looping)
{
    this->set_spritesheet(sprite_sheet,width,height,total_frames,fps,looping);
}

void animated_sprite::set_spritesheet(Texture2D sprite_sheet,int width,int height,int total_frames,float fps,bool looping)
{
    this->sprite_sheet = sprite_sheet;
    selected_sprite = (Rectangle){0,0,width,height};
    this->max_frames = total_frames - 1;
    this->current_frame = total_frames;
    this->frame_timer.Set_Timer((1.0f/fps),false);
    this->looping = looping;
}

void animated_sprite::set_position(int pos_x,int pos_y)
{
    position.x = pos_x;
    position.y = pos_y;
}

animated_sprite::~animated_sprite()
{
    UnloadTexture(this->sprite_sheet);
}

void animated_sprite::Draw()
{
    Draw(this->position);
}

void animated_sprite::Draw(Vector2 position)
{
    position = (Vector2){position.x - (selected_sprite.width/2),position.y - (selected_sprite.height/2)};
    DrawTextureRec(sprite_sheet,selected_sprite,position,WHITE);
}

void animated_sprite::Draw(Vector2 position,int selected_frame,Color color)
{
    Rectangle aux_rec{(selected_sprite.width * selected_frame),0,selected_sprite.width,selected_sprite.height};
    position = (Vector2){position.x - (selected_sprite.width/2),position.y - (selected_sprite.height/2)};
    DrawTextureRec(sprite_sheet,aux_rec,position,color);
}

void animated_sprite:: Update()
{
    if (looping || this->Active())
    {
        frame_timer.Update();

        if (frame_timer.Is_Active())
        {
            current_frame++;

            if (looping && current_frame > max_frames)
            {
                this->Reset();
            }else if (looping || this->Active())
            {
                selected_sprite.x = current_frame*selected_sprite.width;
            }
            
            frame_timer.Reset();
        }
    }
}

void animated_sprite::Reset()
{
    current_frame = 0;
    selected_sprite.x = 0;
}

bool animated_sprite::Active()
{
    if (current_frame <= max_frames)
    {
        return true;
    }
    return false;
}

bool animated_sprite::Valid()
{
    return IsTextureValid(sprite_sheet);
}
//----------------------------------------------------------------------------------------------------------------------------
// Sprite_Instance
//----------------------------------------------------------------------------------------------------------------------------
Sprite_Instance::Sprite_Instance(){active = false;}

void Sprite_Instance::Set(animated_sprite * Sprite)
{
    this->active = true;
    this->current_frame = 0;
    this->max_frames = Sprite->max_frames - 1;
    this->frame_timer.Set_Timer(Sprite->frame_timer.Max_Time,false);
    this->Sprite_Data = Sprite;
}

void Sprite_Instance::SetPosition(int x, int y)
{
    this->position.x = x;
    this->position.y = y;
}

void Sprite_Instance::Draw()
{
    if (this->Dynamic_position != nullptr)
    {
        Vector2 aux = *Dynamic_position;
        Sprite_Data->Draw(aux,current_frame,WHITE);
        //std::cout<< "\nIm here: " << Dynamic_position;

    }else
    {
        Sprite_Data->Draw(this->position,current_frame,WHITE);
    }
}

void Sprite_Instance::DrawColored(Color color)
{
    if (this->Dynamic_position != nullptr)
    {
        Vector2 aux = *Dynamic_position;
        Sprite_Data->Draw(aux,current_frame,color);
        //std::cout<< "\nIm here: " << Dynamic_position;

    }else
    {
        Sprite_Data->Draw(this->position,current_frame,color);
    }
}

void Sprite_Instance::Update()
{
    frame_timer.Update();
    if (frame_timer.Is_Active())
    {
        frame_timer.Reset();
        if (Sprite_Data->looping && !Sprite_Data->Playing){active = false; 
            //std::cout << "\nded: " << this->Dynamic_position;
        }
        else if (!Sprite_Data->looping && (current_frame) > max_frames){active = false;} 
        else if (Sprite_Data->looping && (current_frame) > max_frames){current_frame = 0;}        
        else{current_frame++;}
    }
}
//----------------------------------------------------------------------------------------------------------------------------
// Effect System
//----------------------------------------------------------------------------------------------------------------------------
visualEffects_System::visualEffects_System()
{
    for (int i = 0; i < MAX_EFFECTS; i++)
    {
        sprites[i] = nullptr;
    }
}

void visualEffects_System::add(animated_sprite * sprite)
{
    for (int i = 0; i < MAX_EFFECTS; i++)
    {
        if (sprites[i] == nullptr || !sprites[i]->Playing)
        {
            sprite->Reset();
            sprites[i] = sprite;
            sprite->Playing = true;

            return;
        }
    }
}

Sprite_Instance * visualEffects_System::add(animated_sprite * sprite, Vector2 * position)
{
   for (int i = 0; i < MAX_EFFECTS; i++)
    {
        if (!Instances[i].active)
        {
            Instances[i].Set(sprite);
            Instances[i].Dynamic_position = position;
            if (sprite->looping)
            {
                sprite->Playing = true;
                std::cout << "Yes it plays: " << Instances[i].Dynamic_position->y;
            }
           
            return &Instances[i];
        }
    }
    return nullptr;
}

Sprite_Instance * visualEffects_System::add(animated_sprite * sprite, Vector2 position)
{
    for (int i = 0; i < MAX_EFFECTS; i++)
    {
        //if (sprites[i] == nullptr || !sprites[i]->Playing && !Instances[i].active)
        if (!Instances[i].active)
        {
            //sprites[i] = sprite;
            Instances[i].Set(sprite);
            Instances[i].position = position;
            Instances[i].Dynamic_position = nullptr;
            if (sprite->looping)
            {
                sprite->Playing = true;
            }
            return &Instances[i];
        }
    } 
    return nullptr;
}

Sprite_Instance * visualEffects_System::add(animated_sprite * sprite, int x_pos, int y_pos)
{
    return this->add(sprite,(Vector2){x_pos,y_pos});
}

void visualEffects_System::Draw()
{
    for (int i = 0; i < MAX_EFFECTS; i++)
    {
        if (Instances[i].active){Instances[i].Draw();}
        if (sprites[i] != nullptr && sprites[i]->Playing)
        {        
            sprites[i]->Draw();
        }
    }
}

void visualEffects_System::Update()
{
    for (int i = 0; i < MAX_EFFECTS; i++)
    {
        if (Instances[i].active){Instances[i].Update();}

        if (sprites[i] != nullptr)
        {
            if(sprites[i]->looping && sprites[i]->Playing)
            {
                sprites[i]->Update();
            }
            else if(sprites[i]->Active())
            {
                sprites[i]->Update();
            }
            else{sprites[i] = nullptr;}
        }       
    }
}

void visualEffects_System::Clear()
{
    for (int i = 0; i < MAX_EFFECTS; i++)
    {
        Instances[i].active = false;
        if (sprites[i] != nullptr)
        {
            sprites[i]->current_frame = sprites[i]->max_frames;
            sprites[i]->Playing = false;
        }
    }
}
//----------------------------------------------------------------------------------------------------------------------------
// Shaky Camera
//----------------------------------------------------------------------------------------------------------------------------
Shaky_Camera::Shaky_Camera()
{
    Data.target = (Vector2){0,0};
    Data.zoom = 1.0f;
    this->ShakeFrames = 0;
    this->currentFrame = 0;

    shakinIt = false;
}

void Shaky_Camera::Shake_It_Baby(int magnetude,int frames)
{
    shakinIt = true;
    this->magnetude = magnetude;
    this->ShakeFrames = frames;
    currentFrame = 0;
}

void Shaky_Camera::Keep_Shaking_It()
{
    if (shakinIt)
    {
        if (currentFrame <= ShakeFrames)
        {
            Data.target.x += GetRandomValue(-magnetude,magnetude);
            Data.target.y += GetRandomValue(-magnetude,magnetude);
            currentFrame++;
        }
        else
        {
            Data.target.x = 0;
            Data.target.y = 0;
            currentFrame = 0;
            shakinIt = false;
        }
    }
}