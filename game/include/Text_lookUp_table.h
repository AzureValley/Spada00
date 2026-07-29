#pragma once
#include "raylib.h"
#include <stdarg.h>
#include <string>
#include <vector>

typedef enum{
    ENGLISH,
    PORTUGUES
}LANGUAGE;

using namespace std;
struct LookUp_Table
{
    LANGUAGE curent_lang;
    vector<string> text[2];
    LookUp_Table();

    const char * Get_text(int text_id);
};
//This functions belows are not mine, i yoinked them from the official Raylib page
void DrawTextBoxed(Font font, const char *text, Rectangle rec, float fontSize, float spacing, bool wordWrap, Color tint);
void DrawTextBoxedSelectable(Font font, const char *text, Rectangle rec, float fontSize, float spacing, bool wordWrap, Color tint, int selectStart, int selectLength, Color selectTint, Color selectBackTint);