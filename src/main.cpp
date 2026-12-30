#include "platform.h"
#include "raylib.h"
#include "raymath.h"

const int WINDOW_SIZE = 160;
const int RADIUS = 40;
const int SMOOTHING = 2;
const float SPEED = 260.0f;
const float HOP_TIME = 0.5f;
const float HOP_HEIGHT = 35.0f;

struct Pet {
    Vector2 position;
    Vector2 target;
    Vector2 look;
    float waitTime;
    float hopTime;
};

Vector2 randomSpot() {
    int monitor = GetRandomValue(0, GetMonitorCount() - 1);
    Vector2 corner = GetMonitorPosition(monitor);
    int margin = WINDOW_SIZE / 2;
    return {corner.x + GetRandomValue(margin, GetMonitorWidth(monitor) - margin),
            corner.y + GetRandomValue(margin, GetMonitorHeight(monitor) - margin)};
}

void updatePet(Pet &pet, float dt) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) pet.hopTime = HOP_TIME;
    if (pet.hopTime > 0) pet.hopTime -= dt;

    if (pet.waitTime > 0) {
        pet.waitTime -= dt;
        pet.look = {0, 0};
        return;
    }

    pet.look = Vector2Normalize(Vector2Subtract(pet.target, pet.position));
    pet.position = Vector2MoveTowards(pet.position, pet.target, SPEED * dt);
    if (Vector2Distance(pet.position, pet.target) < 1.0f) {
        pet.target = randomSpot();
        pet.waitTime = GetRandomValue(5, 20) / 10.0f;
    }
}

Vector2 petCentre(const Pet &pet) {
    float hop = pet.hopTime > 0 ? sinf(PI * pet.hopTime / HOP_TIME) * HOP_HEIGHT : 0;
    return {WINDOW_SIZE / 2.0f, WINDOW_SIZE / 2.0f - hop};
}

void drawPet(const Pet &pet, RenderTexture2D canvas) {
    Vector2 centre = petCentre(pet);

    BeginTextureMode(canvas);
    ClearBackground(BLANK);
    BeginMode2D({{0, 0}, {0, 0}, 0, (float)SMOOTHING});
    DrawCircleV(centre, RADIUS, ORANGE);
    for (int side = -1; side <= 1; side += 2) {
        Vector2 eye = {centre.x + side * 14 + pet.look.x * 10,
                       centre.y - 6 + pet.look.y * 10};
        DrawCircleV(eye, 6, BLACK);
    }
    EndMode2D();
    EndTextureMode();

    // Shrinking the oversized canvas smooths the edges.
    float size = WINDOW_SIZE * SMOOTHING;
    BeginDrawing();
    ClearBackground(BLANK);
    BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
    DrawTexturePro(canvas.texture, {0, 0, size, -size},
                   {0, 0, WINDOW_SIZE, WINDOW_SIZE}, {0, 0}, 0, WHITE);
    EndBlendMode();
    EndDrawing();
}

int main() {
    // FLAG_MSAA_4X_HINT breaks transparency on some GPUs.
    SetConfigFlags(FLAG_WINDOW_HIDDEN | FLAG_WINDOW_TRANSPARENT |
                   FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_UNFOCUSED);
    InitWindow(WINDOW_SIZE, WINDOW_SIZE, "pcpet");
    if (!IsWindowReady() || !platformInit()) {
        TraceLog(LOG_ERROR, "Could not create the pet window");
        return 1;
    }
    SetTargetFPS(60);

    RenderTexture2D canvas =
        LoadRenderTexture(WINDOW_SIZE * SMOOTHING, WINDOW_SIZE * SMOOTHING);
    SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR);

    Pet pet = {};
    pet.position = randomSpot();
    pet.target = randomSpot();

    bool shown = false;
    while (!WindowShouldClose() && !IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        updatePet(pet, fminf(GetFrameTime(), 0.1f));
        SetWindowPosition((int)pet.position.x - WINDOW_SIZE / 2,
                          (int)pet.position.y - WINDOW_SIZE / 2);
        Vector2 centre = petCentre(pet);
        platformSetClickArea((int)centre.x, (int)centre.y, RADIUS);
        drawPet(pet, canvas);
        if (!shown) {
            ClearWindowState(FLAG_WINDOW_HIDDEN);
            shown = true;
        }
    }
    UnloadRenderTexture(canvas);
    CloseWindow();
}
