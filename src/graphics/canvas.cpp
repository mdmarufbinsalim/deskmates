#include "graphics/canvas.h"

RenderTexture2D loadCanvas(int size) {
    RenderTexture2D canvas = LoadRenderTexture(size * SMOOTHING, size * SMOOTHING);
    SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR);
    return canvas;
}

float canvasSize(RenderTexture2D canvas) {
    return (float)canvas.texture.width / SMOOTHING;
}

void drawCanvas(RenderTexture2D canvas, Vector2 centre) {
    float size = canvasSize(canvas);
    drawCanvasTurned(canvas, {centre.x - size / 2, centre.y - size / 2, size, size}, centre, 0);
}

void drawCanvasTurned(RenderTexture2D canvas, Rectangle area, Vector2 pivot, float degrees) {
    // Render textures are stored upside down.
    Rectangle source = {0, 0, (float)canvas.texture.width, -(float)canvas.texture.height};
    DrawTexturePro(canvas.texture, source, {pivot.x, pivot.y, area.width, area.height},
                   {pivot.x - area.x, pivot.y - area.y}, degrees, WHITE);
}
