#pragma once

#include "raylib.h"

// Canvases are oversized; shrinking them into the window smooths the edges.
const int SMOOTHING = 2;

RenderTexture2D loadCanvas(int size);
void drawCanvas(RenderTexture2D canvas, Vector2 centre);
