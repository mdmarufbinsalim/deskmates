#include "buddy/buddy.h"
#include "graphics/canvas.h"
#include "raymath.h"

static bool eyesClosed(const Buddy &buddy) {
    if (actionInfo(buddy.action).has(EYES_CLOSED)) return true;
    return fmodf(buddy.actionTime, 3.0f) > 2.85f;
}

static void drawSnores(const Buddy &buddy) {
    for (int i = 0; i < 3; i++) {
        float age = fmodf(buddy.actionTime * 0.4f + i / 3.0f, 1.0f);
        int size = 10 + (int)(age * 3) * 5;
        int x = VIEW_SIZE / 2 + (int)(buddy.yaw < 0 ? -30 - age * 25 : 30 + age * 25);
        int y = 90 - (int)(age * 60);
        DrawText("z", x + 1, y + 1, size, BLACK);
        DrawText("z", x, y, size, WHITE);
    }
}

void drawBuddy(const Buddy &buddy, const CharacterModel &model, RenderTexture2D canvas) {
    BeginTextureMode(canvas);
    ClearBackground(BLANK);
    BeginMode3D(CAMERA);
    drawCharacter(model, buddy.pose, buddy.yaw, eyesClosed(buddy));
    drawMud(buddy.mud);
    EndMode3D();
    if (buddy.action == Action::Sleep) {
        BeginMode2D({{0, 0}, {0, 0}, 0, (float)SMOOTHING});
        drawSnores(buddy);
        EndMode2D();
    }
    EndTextureMode();
}
