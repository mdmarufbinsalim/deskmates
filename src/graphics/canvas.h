#pragma once

#include "raylib.h"

// Canvases are oversized; shrinking them into the window smooths the edges.
const int SMOOTHING = 2;

RenderTexture2D loadCanvas(int size);
float canvasSize(RenderTexture2D canvas);
void drawCanvas(RenderTexture2D canvas, Vector2 centre);

// `area` is where the canvas goes before it turns around `pivot`.
void drawCanvasTurned(RenderTexture2D canvas, Rectangle area, Vector2 pivot, float degrees);
