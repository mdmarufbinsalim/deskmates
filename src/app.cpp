#include "app.h"
#include "buddy/buddy.h"
#include "characters/roster.h"
#include "graphics/canvas.h"
#include "menu/menu.h"
#include "platform/desktop.h"
#include "platform/platform.h"
#include "platform/process.h"
#include "raylib.h"
#include "raymath.h"
#include "update/updater.h"

#include <vector>

const int WINDOW_SIZE = 440;
const Vector2 WINDOW_CENTRE = {WINDOW_SIZE / 2.0f, WINDOW_SIZE / 2.0f};
const int CLICK_RADIUS = 60;

struct App {
    std::vector<CharacterModel> models;  // same order as CHARACTERS
    int character;
    Buddy buddy;
    Menu menu;
    RenderTexture2D buddyCanvas, menuCanvas;
    Updater updater;
    Setup setup;
    bool running;
    // After quitting:
    bool restart;  // into the new version
    bool uninstall;
};

static bool openWindow() {
    // FLAG_MSAA_4X_HINT breaks transparency on some GPUs.
    SetConfigFlags(FLAG_WINDOW_HIDDEN | FLAG_WINDOW_TRANSPARENT |
                   FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_UNFOCUSED);
    InitWindow(WINDOW_SIZE, WINDOW_SIZE, "deskmates");
    if (!IsWindowReady() || !platformInit()) return false;
    SetTargetFPS(60);
    return true;
}

static App loadApp(int character, const Setup &setup) {
    App app = {};
    app.buddyCanvas = loadCanvas(VIEW_SIZE);
    app.menuCanvas = loadCanvas(WINDOW_SIZE);
    for (const Character &entry : CHARACTERS) app.models.push_back(entry.load());
    app.menu = loadMenu(app.models);
    app.character = character;
    app.buddy = createBuddy(CHARACTERS[character]);
    app.updater = startUpdater();
    app.setup = setup;
    addShortcuts(app.setup);
    rememberCharacter(app.setup, CHARACTERS[character].name);
    app.menu.canSetUp = !app.setup.program.empty();
    app.menu.startsAtLogin = startsAtLogin();
    app.running = true;
    return app;
}

static void unloadApp(App &app) {
    unloadMud(app.buddy.mud);
    unloadMenu(app.menu);
    for (CharacterModel &model : app.models) unloadCharacter(model);
    UnloadRenderTexture(app.menuCanvas);
    UnloadRenderTexture(app.buddyCanvas);
}

// The nearest place where the whole menu fits on the current monitor.
static Vector2 menuSpot(Vector2 position) {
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

static void applyChoice(App &app, const MenuChoice &choice) {
    switch (choice.type) {
        case MenuChoice::None:
        case MenuChoice::Close: break;
        case MenuChoice::Quit: app.running = false; break;
        case MenuChoice::Update: downloadUpdate(app.updater); break;
        case MenuChoice::StartAtLogin:
            setStartAtLogin(app.setup.program, !app.menu.startsAtLogin);
            app.menu.startsAtLogin = startsAtLogin();
            openMenu(app.menu, app.character);
            break;
        case MenuChoice::Uninstall:
            app.uninstall = true;
            app.running = false;
            break;
        case MenuChoice::Perform: startAction(app.buddy, choice.action); break;
        case MenuChoice::Switch:
            app.character = choice.character;
            app.buddy.character = &CHARACTERS[choice.character];
            rememberCharacter(app.setup, CHARACTERS[choice.character].name);
            startAction(app.buddy, Action::Hop);
            break;
    }
}

static void toggleMenu(App &app) {
    if (app.menu.open) {
        app.menu.open = false;
        return;
    }
    openMenu(app.menu, app.character);
    app.buddy.holdSpot = menuSpot(app.buddy.position);
}

static void update(App &app, float dt) {
    if (app.updater->state == UpdateState::Ready && installUpdate(*app.updater)) {
        app.restart = true;
        app.running = false;
    }
    app.menu.updateLabel = updateLabel(*app.updater);

    bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    bool menuWasOpen = app.menu.open;
    Vector2 mouse = Vector2Subtract(GetMousePosition(), WINDOW_CENTRE);
    applyChoice(app, updateMenu(app.menu, mouse, IsCursorOnScreen(), clicked, dt));
    if (clicked && !menuWasOpen && app.buddy.action != Action::Hop)
        startAction(app.buddy, Action::Hop);
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) toggleMenu(app);

    app.buddy.held = app.menu.open;
    updateBuddy(app.buddy, dt);
}

static void placeWindow(const App &app) {
    const Buddy &buddy = app.buddy;
    SetWindowPosition((int)buddy.position.x - WINDOW_SIZE / 2,
                      (int)buddy.position.y - WINDOW_SIZE / 2);
    if (app.menu.open) {
        platformSetClickArea(WINDOW_SIZE / 2, WINDOW_SIZE / 2, (int)MENU_RADIUS);
        return;
    }
    Vector3 middle = {0, 8 + buddy.pose.height * app.models[app.character].rig.scale, 0};
    Vector2 centre = GetWorldToScreenEx(middle, CAMERA, VIEW_SIZE, VIEW_SIZE);
    int offset = (WINDOW_SIZE - VIEW_SIZE) / 2;
    platformSetClickArea((int)centre.x + offset, (int)centre.y + offset, CLICK_RADIUS);
}

static void draw(const App &app) {
    bool menuVisible = app.menu.progress > 0;
    drawBuddy(app.buddy, app.models[app.character], app.buddyCanvas);
    if (menuVisible) {
        BeginTextureMode(app.menuCanvas);
        ClearBackground(BLANK);
        BeginMode2D({Vector2Scale(WINDOW_CENTRE, SMOOTHING), {0, 0}, 0, (float)SMOOTHING});
        drawMenu(app.menu);
        EndMode2D();
        EndTextureMode();
    }

    BeginDrawing();
    ClearBackground(BLANK);
    BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
    if (menuVisible) drawCanvas(app.menuCanvas, WINDOW_CENTRE);
    drawCanvas(app.buddyCanvas, WINDOW_CENTRE);
    EndBlendMode();
    EndDrawing();
}

int runApp(int character, Setup setup) {
    if (!openWindow()) {
        TraceLog(LOG_ERROR, "Could not create the window");
        return 1;
    }

    App app = loadApp(character, setup);
    while (app.running && !WindowShouldClose()) {
        update(app, fminf(GetFrameTime(), 0.1f));
        placeWindow(app);
        draw(app);
        // Stay hidden until there is something to show.
        if (IsWindowHidden()) ClearWindowState(FLAG_WINDOW_HIDDEN);
    }
    unloadApp(app);
    CloseWindow();
    if (app.uninstall) {
        uninstall(app.setup);
        return 0;
    }
    if (app.restart) {
        switchToProgram(app.updater->program, CHARACTERS[app.character].name);
        return 1;
    }
    return 0;
}
