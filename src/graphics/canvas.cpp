#include "graphics/canvas.h"

RenderTexture2D loadCanvas(int size) {
    RenderTexture2D canvas = LoadRenderTexture(size * SMOOTHING, size * SMOOTHING);
    SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR);
    return canvas;
}

void drawCanvas(RenderTexture2D canvas, Vector2 centre) {
    // Render textures are stored upside down.
    Rectangle source = {0, 0, (float)canvas.texture.width, -(float)canvas.texture.height};
    float width = (float)canvas.texture.width / SMOOTHING;
    float height = (float)canvas.texture.height / SMOOTHING;
    DrawTexturePro(canvas.texture, source, {centre.x, centre.y, width, height},
                   {width / 2, height / 2}, 0, WHITE);
}
