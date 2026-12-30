#include "buddy/buddy.h"
#include "graphics/canvas.h"
#include "raymath.h"

static bool eyesClosed(const Buddy &buddy) {
    if (actionInfo(buddy.action).has(EYES_CLOSED)) return true;
    return fmodf(buddy.actionTime, 3.0f) > 2.85f;
}

void drawBuddy(const Buddy &buddy, const CharacterModel &model, RenderTexture2D canvas) {
    // A larger canvas shows more around the buddy, at the same scale.
    float size = canvasSize(canvas);
    Camera3D camera = CAMERA;
    camera.fovy *= size / VIEW_SIZE;
    BeginTextureMode(canvas);
    ClearBackground(BLANK);
    // Behind the character, which may stand up into them.
    float middle = size / 2;
    BeginMode2D({{0, 0}, {-middle, -middle}, 0, (float)SMOOTHING});
    drawSnores(buddy.snores);
    EndMode2D();
    BeginMode3D(camera);
    drawCharacter(model, buddy.pose, buddy.yaw, eyesClosed(buddy));
    drawMud(buddy.mud);
    drawScratchPost(buddy.scratchPost);
    drawBall(buddy.ball, groundOffset(Vector2Subtract(buddy.ball.spot, buddy.position)),
             mouthPoint(model, buddy.pose, buddy.yaw));
    EndMode3D();
    EndTextureMode();
}

Vector2 screenOffset(Vector3 point) {
    Vector2 spot = GetWorldToScreenEx(point, CAMERA, VIEW_SIZE, VIEW_SIZE);
    return Vector2SubtractValue(spot, VIEW_SIZE / 2.0f);
}

Vector3 groundOffset(Vector2 pixels) {
    float voxelsPerPixel = CAMERA.fovy / VIEW_SIZE;
    Vector3 view = Vector3Normalize(Vector3Subtract(CAMERA.position, CAMERA.target));
    return {pixels.x * voxelsPerPixel, 0, pixels.y * voxelsPerPixel / view.y};
}

Vector2 gripOffset(const Buddy &buddy, const CharacterModel &model) {
    return screenOffset(gripPoint(model, buddy.pose, buddy.yaw));
}

void showBuddy(const Buddy &buddy, const CharacterModel &model, RenderTexture2D canvas,
               Vector2 centre) {
    Vector2 grip = Vector2Add(centre, gripOffset(buddy, model));
    // Stretches away from the hand that holds it, or from the ground.
    Vector2 fixed = buddy.action == Action::Dangle ? grip : Vector2Add(centre, screenOffset({0, 0, 0}));
    float size = canvasSize(canvas);
    float tall = 1 + buddy.stretch, wide = 1 / sqrtf(tall);
    Rectangle area = {fixed.x + (centre.x - size / 2 - fixed.x) * wide,
                      fixed.y + (centre.y - size / 2 - fixed.y) * tall,
                      size * wide, size * tall};
    drawCanvasTurned(canvas, area, grip, buddy.swing * RAD2DEG);
}
