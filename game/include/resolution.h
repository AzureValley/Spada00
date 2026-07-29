#pragma once
#include "raylib.h"
#include <functional>

#define MAX(a, b) ((a)>(b)? (a) : (b))
#define MIN(a, b) ((a)<(b)? (a) : (b))

static constexpr int InitialWidth = 1024;
static constexpr int InitialHeight = 576;

Vector2 GetVirtualMousePosition();

void DrawScaled(RenderTexture2D target,std::function<void()> DrawCallBack);