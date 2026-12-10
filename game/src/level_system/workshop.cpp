#include "level_system/level_system.h"
#include <string.h>
#define STARTER_UPGRADE_PRICE 50
#define MAX_UPGRADES 3

void Text_Box::InitTextbox(int x_pos,int y_pos,int width,int height,int left_offset,int right_offset,int up_offset)
{
    this->position = (Vector2){x_pos,y_pos};
    this->box = (Rectangle){x_pos,y_pos,width,height};
    box.x += left_offset;
    box.width -= left_offset;
    box.width -= right_offset;
    box.y += up_offset;
    box.height -= up_offset;

    current_text = " ";
    frames_counter = 0;
}

void Text_Box::SetText(const char * new_text)
{
    if (strcmp(current_text,new_text) != 0)
    {
        current_text = new_text;
        frames_counter = 0;
    }
        
}

void Text_Box::Draw(Texture2D Texture)
{
    TextSubtext(this->current_text,0,(frames_counter/10));
    
    DrawTexture(Texture,position.x,position.y,WHITE);
    DrawTextBoxed(GetFontDefault(),TextSubtext(this->current_text,0,(frames_counter/10)),box,16.0f,1.0f,true,GREEN);
    //DrawRectangleLinesEx(box,2,MAROON);
}

void Text_Box::Update()
{
    frames_counter += 7;
}

void Skill_Holder::Set(int pos_x,int pos_y, Player_Skill ** skill)
{
    status = DEFAULT;
    this->skill = skill;
    original_position = (Vector2){pos_x,pos_y};
    this->collision = (Rectangle){pos_x,pos_y,64,64};
}

void Skill_Holder::Swap_Skills(Skill_Holder *sk_hldr)
{
    Player_Skill * aux = (*skill);
    (*this->skill) = (*sk_hldr->skill);
    (*sk_hldr->skill) = aux;
}

int Skill_Holder::Sell_Skill()
{
    //(*skill)->usage = AVAILABLE;
    (*skill)->reset();
    int amount = (*skill)->Cost;
    (*skill) = nullptr;
    return amount;
}
void Skill_Holder::Reset_Position()
{
    collision.x = original_position.x;
    collision.y = original_position.y;
    this->status = DEFAULT;
}

void Skill_Holder::Update(Text_Box * text_box,Skill_Container * skills)
{   

    Vector2 mousePosition = GetVirtualMousePosition();

    if (CheckCollisionPointRec(mousePosition,this->collision))
    {
        if ((*skill) != nullptr)
        {
           text_box->SetText(skills->get_skillDescription((*this->skill)));
        }
    }
    
    if (CheckCollisionPointRec(mousePosition,this->collision) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        status = DRAGGED;
    }
    if (status == DRAGGED)
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            collision.x = mousePosition.x - collision.width/2;
            collision.y = mousePosition.y - collision.height/2;
        }else
        {
            status = RELEASED;
        }
    }
}

void Skill_Holder::DrawFrameTexture(Texture Frame,int x_adjustment,int y_adjustment)
{
    DrawTexture(Frame,original_position.x-x_adjustment,original_position.y-y_adjustment,WHITE);
}

void Skill_Holder::Draw()
{
    //DrawRectangleLinesEx(collision,4,RED);
    if ((*skill) != nullptr)
    {
        DrawTexture((*skill)->Icon,collision.x,collision.y,WHITE);
    }
    
}

Upgrade_System::~Upgrade_System()
{
    UnloadTexture(hp_icon);
    UnloadTexture(sp_icon);
    UnloadTexture(speed_icon);
}

void Upgrade_System::Init(Player * player)
{
    this->player = player;

    hp_icon = LoadTexture("resources/Ui_Sprites/Hp_Increase_Icon.png");
    sp_icon = LoadTexture("resources/Ui_Sprites/Sp_Increase_Icon.png");
    speed_icon = LoadTexture("resources/Ui_Sprites/Speed_Increase_Icon.png");

    this->hp = 0;
    this->sp = 0;
    this->speed = 0;
}

void Upgrade_System::DrawUpgradeDisplay(Texture2D texture,int currentUpgrades,int x,int y)
{
    Rectangle rec = (Rectangle){x,y,160,68};
    Rectangle shadow = rec;
    shadow.x += 6;
    shadow.y += 6;

    DrawRectangleRounded(shadow,0.4,4,BLACK);
    DrawRectangleRounded(rec,0.4,4,DARKGRAY);
    DrawTexture(texture,x+8,y+2,WHITE);
    int x_pos = x + 90;
    int y_pos = y + rec.height/2;
    for (int i = 0; i < MAX_UPGRADES; i++)
    {
        if (currentUpgrades > i)
        {
            DrawCircle(x_pos,y_pos,5,SKYBLUE);
        }else{DrawCircle(x_pos,y_pos,5,BLACK);}
        
        x_pos += 20;
    }
    DrawText(TextFormat("%d",getUpgradeCost(currentUpgrades)),x+140,y+44,18,ORANGE);
}

void Upgrade_System::Draw(int x,int y)
{
    DrawUpgradeDisplay(hp_icon,hp,x+2,y+30);
    DrawUpgradeDisplay(sp_icon,sp,x+2,y+120);
    DrawUpgradeDisplay(speed_icon,speed,x+2,y+210);
}

void Upgrade_System::Reset(){
    this->hp = 0;
    this->sp = 0;
    this->speed = 0;
}

int Upgrade_System::getUpgradeCost(int totalUpgrades)
{
    return BASE_UPGRADE_COST + (totalUpgrades*UPGGRADE_COST_INCREASE);
}

void Upgrade_System::UpgradeHp()
{
    if (this->hp < MAX_UPGRADES && player->Data.credits >= getUpgradeCost(this->hp))
    {
        player->Data.credits -= getUpgradeCost(this->hp);
        player->Data.Max_Hp += HP_INCREASE;
        player->Data.Current_Hp = player->Data.Max_Hp;
        this->hp++;
    }
}

void Upgrade_System::UpgradeSpRegen()
{
    if (this->sp < MAX_UPGRADES && player->Data.credits >= getUpgradeCost(this->sp))
    {
        player->Data.credits -= getUpgradeCost(this->sp);
        player->Data.Sp_Regen += SP_REGEN_INCREASE;
        this->sp++;
    }
}


void Upgrade_System::UpgradeSpeed()
{
    if (this->speed < MAX_UPGRADES && player->Data.credits >= getUpgradeCost(this->speed))
    {
        player->Data.credits -= getUpgradeCost(this->speed);
        player->Data.Speed += SPEED_INCREASE;
        this->speed++;
    }
}

//Workshop_Menu::Workshop_Menu(){}

Workshop_Menu::~Workshop_Menu()
{
    while (buttons_texture.size() > 0)
    {
        UnloadTexture(buttons_texture[buttons_texture.size()-1]);
        buttons_texture.pop_back();
    }
    UnloadTexture(SellZone_Closed);
    UnloadTexture(Sellzone_Open);
    UnloadTexture(SkillHolderFrame);
    UnloadTexture(SkillSellerFrame);
    UnloadTexture(TextBoxFrame);
}

void Workshop_Menu::Init_Descriptions()
{
    this->descriptions.text[ENGLISH] = 
    {
        "Increase Max Hp", //0
        "Increase Energy Regen with Basic Shots", //1
        "Increase Ship Speed", //2
        "Close the Workshop Menu", //3
        "Re Roll Skills to sell. Cost: 25 credits", //4
        "Buy this skill?", //5
        "Buy this skill?", //6
        "Drag and Drop skills here to sell them", //7
        "Buy" //8
    };
    this->descriptions.text[PORTUGUES] = 
    {
        "Aumente Hp Maximo", //0
        "Aumente a regeneração de energia com tiros basicos", //1
        "Aumente velocidade da nave", //2
        "Feche o menu da oficina", //3
        "Re-role Abilidades para vender. Custo: 25 creditos", //4
        "Comprar essa abilidade?", //5
        "Comprar essa abilidade?", //6
        "Clique e arraste abilidades aqui para vender-las", //7
        "Comprar" //8
    };
}

void Workshop_Menu::DrawCursorLaser()
{
    Vector2 mousePosition = GetVirtualMousePosition();
    if (CheckCollisionPointRec(mousePosition,this->Background))
    {
        DrawLineEx(cursor_x,mousePosition,3,GREEN);
        DrawLineEx(cursor_y,mousePosition,3,GREEN);
        DrawRectangleLines(mousePosition.x-16,mousePosition.y-16,32,32,GREEN);
    }
}


void Workshop_Menu::DrawSkillSeller(int index,int x_pos,int y_pos,int x_adjustment,int y_adjustment,Text_Box *textBox)
{
    DrawTexture(this->SkillSellerFrame,x_pos,y_pos,WHITE);
    if (skills[index] != nullptr)
    {
        DrawTexture(this->skills[index]->Icon,x_pos+x_adjustment,y_pos+y_adjustment,WHITE);
        DrawText(TextFormat("%d",skills[index]->Cost),x_pos-32,y_pos+3,16,ORANGE);
        DrawText(descriptions.Get_text(8),x_pos-50,y_pos+20,15,WHITE);
        Rectangle rec = (Rectangle){x_pos+x_adjustment,y_pos+y_adjustment,64,64};
        if (CheckCollisionPointRec(GetVirtualMousePosition(),rec))
        {
            int id = skills[index]->description_id;
            textBox->SetText(reward->skill_container.Skills_Descriptions.Get_text(id));
        }
    }
    
}

void Workshop_Menu::Draw()
{
    DrawRectangleGradientEx(this->Background,BLACK,BLACK,DARKGRAY,BLACK);
    DrawRectangleLinesEx(Background,4,BLUE);

    DrawTexture(SellZone_Closed,SellZone.x,SellZone.y,WHITE);
    for (int i = 0; i < 4; i++)
    {
        if (skill_holder[i].status == DRAGGED && CheckCollisionRecs(skill_holder[i].collision,SellZone))
        {
            DrawTexture(Sellzone_Open,SellZone.x,SellZone.y,WHITE);
            break;
        }
    }

    for (int i = 0; i < 4; i++)
    {
        skill_holder[i].DrawFrameTexture(SkillHolderFrame,6,1);
    }
    
    for (int i = 0; i < buttons.size(); i++)
    {
        buttons[i]->Draw();
    }
    upgrade_system.Draw(Background.x,Background.y);

    DrawSkillSeller(0,Background.x+500,Background.y+40,10,10,&text_box);
    DrawSkillSeller(1,Background.x+650,Background.y+40,10,10,&text_box);

    for (int i = 0; i < 4; i++)
    {
        skill_holder[i].Draw();
    }
    

    DrawCursorLaser();
    text_box.Draw(TextBoxFrame);
}

void Workshop_Menu::UpdateCursorLaser()
{
    cursor_x.x = Background.width+Background.x;
    cursor_x.y = GetVirtualMousePosition().y;

    cursor_y.x = GetVirtualMousePosition().x;
    cursor_y.y = Background.height+Background.y;
}

//This code Bellow Fuccking sucks, im sorry if you ever have to lay your eyes on this

void Workshop_Menu::ResetSkillSellers()
{
    Player_Skill * previous_Skill = nullptr;
    for (int i = 0; i < 2; i++)
    {
        if (skills[i] == nullptr)
        {
            skills[i] = Select_Skill(reward);
        }else
        {
            previous_Skill = skills[i];
            skills[i] = Select_Skill(reward);
            previous_Skill->usage = AVAILABLE;
        }        
    }
    
}

void Workshop_Menu::Update()
{
    this->Virtual_Mouse = GetVirtualMousePosition();

    if (CheckCollisionPointRec(Virtual_Mouse,SellZone))
    {
        text_box.SetText(descriptions.Get_text(7));
    }
    
    for (int i = 0; i < 4; i++)
    {
        skill_holder[i].Update(&text_box,&reward->skill_container);
        if (skill_holder[i].status == RELEASED)
        {
            for (int k = 0; k < 4; k++)
            {
                if (i != k && CheckCollisionRecs(skill_holder[i].collision,skill_holder[k].collision))
                {
                    skill_holder[i].Swap_Skills(&skill_holder[k]);   
                    break;
                }     
            }
            if ((*skill_holder[i].skill) != nullptr && CheckCollisionRecs(skill_holder[i].collision,SellZone))
            {
                player->Data.credits += skill_holder[i].Sell_Skill();
            }
            skill_holder[i].Reset_Position();
        }
    }
    
    for (int i = 0; i < buttons.size(); i++)
    {
        buttons[i]->Update();
        if (CheckCollisionPointRec(Virtual_Mouse,buttons[i]->detection_rec))
        {
            text_box.SetText(descriptions.Get_text(i));
        }
        
    }
    text_box.Update();
    UpdateCursorLaser();
}

void Workshop_Menu::Init(Player * player,Reward * reward,int x,int y,int width,int height)
{
    this->active = false;
    this->player = player;
    this->reward = reward;
    this->Background.x = x;
    this->Background.y = y;
    this->Background.width = width;
    this->Background.height = height;

    this->SellZone = (Rectangle){x+10,y+(height-140),250,60};
    SellZone_Closed = LoadTexture("resources/Ui_Sprites/Sell_Box.png");
    Sellzone_Open = LoadTexture("resources/Ui_Sprites/Sell_Box_Open.png");

    SkillHolderFrame = LoadTexture("resources/Ui_Sprites/Skill_Holder_Frame.png");
    SkillSellerFrame = LoadTexture("resources/Ui_Sprites/Skill_Seller.png");
    TextBoxFrame = LoadTexture("resources/Ui_Sprites/Text_Box.png");

    //TextBox
    Init_Descriptions();
    descriptions.curent_lang = PORTUGUES;
    text_box.InitTextbox(x+(width-TextBoxFrame.width),y+400,TextBoxFrame.width,TextBoxFrame.height,17,6,7);
    text_box.SetText(descriptions.Get_text(0));
    //Upgrade System
    this->upgrade_system.Init(player);
    //this->skills[0] = Select_Skill(reward);
    //this->skills[1] = Select_Skill(reward);
    this->skills[0] = nullptr;
    this->skills[1] = nullptr;

    //Skill holders
    skill_holder[0].Set(400,290,&player->Skills[0]);
    skill_holder[1].Set(500,290,&player->Skills[1]);
    skill_holder[2].Set(600,290,&player->Skills[2]);
    skill_holder[3].Set(700,290,&player->Skills[3]);

    //Set Button Textures
    buttons_texture.push_back(LoadTexture("resources/Ui_Sprites/Close_Button.png")); //0
    buttons_texture.push_back(LoadTexture("resources/Ui_Sprites/Close_Button_Selected.png")); //1
    buttons_texture.push_back(LoadTexture("resources/Ui_Sprites/Upgrade_Stat_Button.png")); // 2
    buttons_texture.push_back(LoadTexture("resources/Ui_Sprites/Upgrade_Stat_Button_Selected.png")); // 3
    buttons_texture.push_back(LoadTexture("resources/Ui_Sprites/Skill_Seller_Button.png")); //4
    buttons_texture.push_back(LoadTexture("resources/Ui_Sprites/Skill_Seller_Button_Selected.png")); //5
    buttons_texture.push_back(LoadTexture("resources/Ui_Sprites/Reroll_Button.png")); //6
    buttons_texture.push_back(LoadTexture("resources/Ui_Sprites/Reroll_Button_Selected.png")); //7

    //Set buttons 
    buttons.push_back(new Button(buttons_texture[2],buttons_texture[3],x+180,y+50,std::bind(&Upgrade_System::UpgradeHp,&upgrade_system))); //0
    buttons.push_back(new Button(buttons_texture[2],buttons_texture[3],x+180,y+135,std::bind(&Upgrade_System::UpgradeSpRegen,&upgrade_system))); //1
    buttons.push_back(new Button(buttons_texture[2],buttons_texture[3],x+180,y+235,std::bind(&Upgrade_System::UpgradeSpeed,&upgrade_system))); //2
    buttons.push_back(new Button(buttons_texture[0],buttons_texture[1],x+(width-40),y+20,std::bind(&Workshop_Menu::close_menu,this))); //3
    buttons.push_back(new Button(buttons_texture[6],buttons_texture[7],x+(width-40),y+80,std::bind(&Workshop_Menu::ReRollSkillSellers,this))); //4
    buttons.push_back(new Button(buttons_texture[4],buttons_texture[5],x+500-64,y+40,std::bind(&Workshop_Menu::Add_Skill,this,0))); //5
    buttons.push_back(new Button(buttons_texture[4],buttons_texture[5],x+650-64,y+40,std::bind(&Workshop_Menu::Add_Skill,this,1))); //6
}

Player_Skill* Workshop_Menu::Select_Skill(Reward * reward)
{
    int skill_index;
    do
    {
        skill_index = GetRandomValue(0,reward->skill_container.Availabe_Skills.size()-1);
        printf("Here %d\n\n",reward->skill_container.Availabe_Skills[skill_index]->description_id);
        
    } while (reward->skill_container.Availabe_Skills[skill_index]->usage != AVAILABLE);
    reward->skill_container.Availabe_Skills[skill_index]->usage = SELECTED;
    return reward->skill_container.Availabe_Skills[skill_index];
}

void Workshop_Menu::ReRollSkillSellers()
{
    /*
    bool Rerolled = false; // we want this function to spend money only if sucesfully rerolled
    Player_Skill * previous_Skill; // We do not want the seller to select the same skill again
    for (int i = 0; i < 2; i++)
    {
        if (skills[i] != nullptr)
        {
            previous_Skill = skills[i];
            skills[i] = Select_Skill(reward);
            previous_Skill->usage = AVAILABLE;
            Rerolled = true;
        }
    }
    */

    if (player->Data.credits >= ReRoll_Cost)
    {
        bool Rerolled = false;
        Player_Skill * previous_Skill; // We do not want the seller to select the same skill again
        for (int i = 0; i < 2; i++)
        {
            if (skills[i] != nullptr)
            {
                previous_Skill = skills[i];
                skills[i] = Select_Skill(reward);
                previous_Skill->usage = AVAILABLE;
                Rerolled = true;
            }
        }

        if (Rerolled){player->Data.credits -= ReRoll_Cost;}
    }
    
}

void Workshop_Menu::Add_Skill(int skill_index)
{
    //if (skill != nullptr && player->Data.credits >= skill->Cost)
    if (skills[skill_index] != nullptr)
    {
        for (int i = 0; i < 4; i++)
        {
            if (player->Skills[i] == nullptr && player->Data.credits >= skills[skill_index]->Cost)
            {
                player->Skills[i] =  skills[skill_index];
                player->Data.credits -= skills[skill_index]->Cost;
                skills[skill_index]->usage = OWNED;
                skills[skill_index] = nullptr;
                return;
            }
        }
    }
}

void Workshop_Menu::close_menu()
{
    this->active = false;
    player->Data.can_move = true;
}

void Workshop_Menu::Reset()
{
    skills[0] = Select_Skill(reward);
    skills[1] = Select_Skill(reward);
}

void Workshop::Init(Vector2 position,Player * player, Reward * reward)
{
    background = LoadTexture("resources/Workshop_Station_background.png");
    foreground.set_spritesheet(LoadTexture("resources/Workshop_Station_foreground.png"),256,128,5,5,true);
    foreground.set_position(position.x + 128,position.y + 64);

    this->interacted = false;
    this->position = position;
    this->hitbox = (Rectangle){position.x+160,position.y+10,20,100};
    this->player = player;
    this->reward = reward;
    this->shop_menu.Init(player,reward,50,gameplay_height_min,800,gameplay_height_max-gameplay_height_min);
}

void Workshop::Draw()
{
    DrawTexture(background,position.x,position.y,WHITE);
    if (shop_menu.active)
    {
        shop_menu.Draw();
    }
}

void Workshop::DrawBackground()
{
    DrawTexture(background,position.x,position.y,WHITE);
    //DrawRectangleRec(hitbox,RED);
}

void Workshop::DrawForeground()
{
    foreground.Draw();
    if (shop_menu.active)
    {
        shop_menu.Draw();
    }
}

void Workshop::Update()
{
    foreground.Update();
    if (!interacted)
    {
        if (CheckCollisionRecs(hitbox,player->Data.hitbox))
        {
            interacted = true;
            shop_menu.active = true;
            player->Data.can_move = false;
            player->Data.Increase_Health(100);
        }
    }
    
    if (interacted)
    {
        if (shop_menu.active)
        {
            shop_menu.Update();
        }
        if (!CheckCollisionRecs(hitbox,player->Data.hitbox))
        {
            interacted = false;
        }
    }
}

void Workshop::Reset()
{
    shop_menu.Reset();
    shop_menu.upgrade_system.Reset();
}