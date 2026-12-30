#include "menu/preview.h"
#include "buddy/buddy.h"
#include "graphics/canvas.h"
#include "raymath.h"

const float ENTER_TIME = 0.45f;

// From 0 to 1, slowing down towards the end.
static float entered(float time) {
    float left = 1 - Clamp(time / ENTER_TIME, 0, 1);
    return 1 - left * left * left;
}

void drawPreview(const Character &character, const CharacterModel &model, float time,
                 RenderTexture2D canvas) {
    float yaw = 0.3f + sinf(time * 0.8f) * 0.3f - (1 - entered(time)) * PI;
    bool blinks = fmodf(time, 3.0f) > 2.85f;
    BeginTextureMode(canvas);
    ClearBackground(BLANK);
    BeginMode3D(CAMERA);
    drawCharacter(model, character.animate(Action::Idle, time, 0, character.tail), yaw, blinks);
    EndMode3D();
    EndTextureMode();
}

void showPreview(RenderTexture2D canvas, float time, Vector2 menuCentre) {
    Vector2 centre = Vector2Add(menuCentre, PREVIEW_CENTRE);
    float size = VIEW_SIZE * PREVIEW_SCALE * Lerp(0.6f, 1, entered(time));
    // Grows from the ground up.
    Vector2 ground = screenOffset({0, 0, 0});
    float y = centre.y + ground.y * (PREVIEW_SCALE - size / VIEW_SIZE);
    drawCanvasTurned(canvas, {centre.x - size / 2, y - size / 2, size, size}, centre, 0);
}
