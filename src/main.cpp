#include "buddy.h"
#include "menu.h"
#include "platform.h"
#include "raylib.h"
#include "raymath.h"

#include <cctype>
#include <string>

const int WINDOW_SIZE = 440;
const int CLICK_RADIUS = 60;
const float DOUBLE_CLICK_TIME = 0.4f;

int findCharacter(const std::string &name) {
    for (size_t i = 0; i < CHARACTERS.size(); i++) {
        std::string candidate = CHARACTERS[i].name;
        candidate[0] = (char)tolower(candidate[0]);
        if (candidate == name) return (int)i;
    }
    return -1;
}

// The nearest place where the whole menu fits on the current monitor.
Vector2 menuSpot(Vector2 position) {
    for (int i = 0; i < GetMonitorCount(); i++) {
        Vector2 corner = GetMonitorPosition(i);
        float width = (float)GetMonitorWidth(i), height = (float)GetMonitorHeight(i);
        if (!CheckCollisionPointRec(position, {corner.x, corner.y, width, height})) continue;
        float margin = WINDOW_SIZE / 2.0f;
        return {Clamp(position.x, corner.x + margin, corner.x + width - margin),
                Clamp(position.y, corner.y + margin, corner.y + height - margin)};
    }
    return position;
}

void drawCanvas(RenderTexture2D canvas) {
    float width = (float)canvas.texture.width, height = (float)canvas.texture.height;
    float x = (WINDOW_SIZE - width / SMOOTHING) / 2, y = (WINDOW_SIZE - height / SMOOTHING) / 2;
    DrawTexturePro(canvas.texture, {0, 0, width, -height},
                   {x, y, width / SMOOTHING, height / SMOOTHING}, {0, 0}, 0, WHITE);
}

// Canvases are oversized; shrinking them into the window smooths the edges.
RenderTexture2D loadCanvas(int size) {
    RenderTexture2D canvas = LoadRenderTexture(size * SMOOTHING, size * SMOOTHING);
    SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR);
    return canvas;
}

void drawWindow(const Buddy &buddy, const CharacterModel &model, const Menu &menu,
                RenderTexture2D buddyCanvas, RenderTexture2D menuCanvas) {
    bool menuVisible = menu.progress > 0;
    drawBuddy(buddy, model, buddyCanvas);
    if (menuVisible) {
        BeginTextureMode(menuCanvas);
        ClearBackground(BLANK);
        float centre = WINDOW_SIZE * SMOOTHING / 2.0f;
        BeginMode2D({{centre, centre}, {0, 0}, 0, (float)SMOOTHING});
        drawMenu(menu);
        EndMode2D();
        EndTextureMode();
    }

    BeginDrawing();
    ClearBackground(BLANK);
    BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
    if (menuVisible) drawCanvas(menuCanvas);
    drawCanvas(buddyCanvas);
    EndBlendMode();
    EndDrawing();
}

int main(int argc, char **argv) {
    int current = findCharacter(argc > 1 ? argv[1] : "fox");
    if (current < 0) {
        TraceLog(LOG_ERROR, "Unknown character '%s'. Try fox, cat, dog or girl", argv[1]);
        return 1;
    }

    // FLAG_MSAA_4X_HINT breaks transparency on some GPUs.
    SetConfigFlags(FLAG_WINDOW_HIDDEN | FLAG_WINDOW_TRANSPARENT |
                   FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_UNFOCUSED);
    InitWindow(WINDOW_SIZE, WINDOW_SIZE, "deskmates");
    if (!IsWindowReady() || !platformInit()) {
        TraceLog(LOG_ERROR, "Could not create the window");
        return 1;
    }
    SetTargetFPS(60);

    RenderTexture2D buddyCanvas = loadCanvas(VIEW_SIZE);
    RenderTexture2D menuCanvas = loadCanvas(WINDOW_SIZE);
    std::vector<CharacterModel> models;
    for (const Character &character : CHARACTERS) models.push_back(character.load());
    Menu menu = loadMenu(models);
    Buddy buddy = createBuddy(CHARACTERS[current]);

    double lastClick = -1;
    bool shown = false, running = true;
    while (running && !WindowShouldClose()) {
        float dt = fminf(GetFrameTime(), 0.1f);
        bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) running = false;

        Vector2 mouse = Vector2SubtractValue(GetMousePosition(), WINDOW_SIZE / 2.0f);
        bool menuWasOpen = menu.open;
        MenuChoice choice = updateMenu(menu, mouse, IsCursorOnScreen(), clicked, dt);
        if (choice.type == MenuChoice::Quit) running = false;
        if (choice.type == MenuChoice::Perform) startAction(buddy, choice.action);
        if (choice.type == MenuChoice::Switch) {
            current = choice.character;
            buddy.character = &CHARACTERS[current];
            startAction(buddy, Action::Hop);
        }

        if (clicked && !menuWasOpen) {
            if (GetTime() - lastClick < DOUBLE_CLICK_TIME) {
                openMenu(menu, current);
                buddy.holdSpot = menuSpot(buddy.position);
                lastClick = -1;
            } else {
                if (buddy.action != Action::Hop) startAction(buddy, Action::Hop);
                lastClick = GetTime();
            }
        }
        buddy.held = menu.open;
        updateBuddy(buddy, dt);

        SetWindowPosition((int)buddy.position.x - WINDOW_SIZE / 2,
                          (int)buddy.position.y - WINDOW_SIZE / 2);
        if (menu.open) {
            platformSetClickArea(WINDOW_SIZE / 2, WINDOW_SIZE / 2, (int)MENU_RADIUS);
        } else {
            Vector3 middle = {0, 8 + buddy.pose.height * models[current].rig.scale, 0};
            Vector2 centre = GetWorldToScreenEx(middle, CAMERA, VIEW_SIZE, VIEW_SIZE);
            int offset = (WINDOW_SIZE - VIEW_SIZE) / 2;
            platformSetClickArea((int)centre.x + offset, (int)centre.y + offset, CLICK_RADIUS);
        }
        drawWindow(buddy, models[current], menu, buddyCanvas, menuCanvas);
        if (!shown) {
            ClearWindowState(FLAG_WINDOW_HIDDEN);
            shown = true;
        }
    }

    unloadMud(buddy.mud);
    unloadMenu(menu);
    for (CharacterModel &model : models) unloadCharacter(model);
    UnloadRenderTexture(menuCanvas);
    UnloadRenderTexture(buddyCanvas);
    CloseWindow();
}
