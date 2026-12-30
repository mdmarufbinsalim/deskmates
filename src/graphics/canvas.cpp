#include "graphics/canvas.h"

RenderTexture2D loadCanvas(int size) {
    RenderTexture2D canvas = LoadRenderTexture(size * SMOOTHING, size * SMOOTHING);
    SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR);
    return canvas;
}

void drawCanvas(RenderTexture2D canvas, Vector2 centre) {
    float width = (float)canvas.texture.width / SMOOTHING;
    float height = (float)canvas.texture.height / SMOOTHING;
    drawCanvasTurned(canvas, {centre.x - width / 2, centre.y - height / 2, width, height}, centre, 0);
}

void drawCanvasTurned(RenderTexture2D canvas, Rectangle area, Vector2 pivot, float degrees) {
    // Render textures are stored upside down.
    Rectangle source = {0, 0, (float)canvas.texture.width, -(float)canvas.texture.height};
    DrawTexturePro(canvas.texture, source, {pivot.x, pivot.y, area.width, area.height},
                   {pivot.x - area.x, pivot.y - area.y}, degrees, WHITE);
}
