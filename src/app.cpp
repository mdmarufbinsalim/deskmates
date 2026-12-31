#include "app.h"
#include "buddy/buddy.h"
#include "characters/library.h"
#include "characters/roster.h"
#include "graphics/canvas.h"
#include "menu/menu.h"
#include "menu/portrait.h"
#include "menu/preview.h"
#include "platform/desktop.h"
#include "platform/platform.h"
#include "platform/process.h"
#include "raylib.h"
#include "raymath.h"
#include "update/updater.h"

#include <string>
#include <vector>

const int WINDOW_SIZE = 440;
const Vector2 WINDOW_CENTRE = {WINDOW_SIZE / 2.0f, WINDOW_SIZE / 2.0f};
const float CLICK_HEIGHT = 16, CLICK_RADIUS = 60;  // for all but tall characters
const float MENU_LIFT = 24;  // raises the character above its name in the menu
const float DRAG_DISTANCE = 6;  // less than this is a click
const float GRIP_SPEED = 14;
const float DROP_MARGIN = VIEW_SIZE / 4.0f;  // keeps it within reach

struct Drag {
    enum State { None, Pressed, Carrying } state;
    Vector2 start;
    Vector2 slack;  // from the cursor to the grip, closes after picking up
};

struct App {
    Library library;
    const CharacterModel *model;  // of the current character
    const CharacterModel *preview;  // on the character page, null while it is made
    int character;
    Buddy buddy;
    Menu menu;
    Drag drag;
    RenderTexture2D buddyCanvas;
    RenderTexture2D windowCanvas;  // for the menu, or a buddy that jumps or whose ball flies ahead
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

static void useCharacter(App &app, int character) {
    app.character = character;
    app.model = needModel(app.library, character);
    app.menu.chosen[typeOf(character)] = character;
    std::vector<std::string> chosen;
    for (int each : app.menu.chosen) chosen.push_back(CHARACTERS[each].id);
    rememberCharacter(app.setup, CHARACTERS[character].id, chosen);
}

static App loadApp(int character, const Setup &setup) {
    App app = {};
    app.buddyCanvas = loadCanvas(VIEW_SIZE);
    app.windowCanvas = loadCanvas(WINDOW_SIZE);
    app.library = openLibrary();
    app.menu = loadMenu();
    app.buddy = createBuddy(CHARACTERS[character]);
    app.updater = startUpdater();
    app.setup = setup;
    addShortcuts(app.setup);
    for (const std::string &id : setup.chosen) {
        int chosen = findCharacter(id);
        if (chosen >= 0) app.menu.chosen[typeOf(chosen)] = chosen;
    }
    useCharacter(app, character);
    app.menu.canSetUp = !app.setup.program.empty();
    app.menu.startsAtLogin = startsAtLogin();
    app.running = true;
    return app;
}

static void unloadApp(App &app) {
    unloadMud(app.buddy.mud);
    unloadScratchPost(app.buddy.scratchPost);
    unloadScreenMarks(app.buddy.screenMarks);
    unloadBall(app.buddy.ball);
    unloadSnores(app.buddy.snores);
    unloadMenu(app.menu);
    closeLibrary(app.library);
    UnloadRenderTexture(app.windowCanvas);
    UnloadRenderTexture(app.buddyCanvas);
}

// The nearest place at least `margin` away from the edges of the current monitor.
static Vector2 fitOnMonitor(Vector2 position, float margin) {
    for (int i = 0; i < GetMonitorCount(); i++) {
        Vector2 corner = GetMonitorPosition(i);
        float width = (float)GetMonitorWidth(i), height = (float)GetMonitorHeight(i);
        if (!CheckCollisionPointRec(position, {corner.x, corner.y, width, height})) continue;
        return {Clamp(position.x, corner.x + margin, corner.x + width - margin),
                Clamp(position.y, corner.y + margin, corner.y + height - margin)};
    }
    return position;
}

static void applyChoice(App &app, const MenuChoice &choice) {
    switch (choice.type) {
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
        case MenuChoice::Perform:
            if (choice.action != Action::Sleep) wake(app.buddy);
            startAction(app.buddy, choice.action);
            break;
        case MenuChoice::Switch:
            app.buddy.character = &CHARACTERS[choice.character];
            useCharacter(app, choice.character);
            wake(app.buddy);
            startAction(app.buddy, Action::Hop);
            break;
        default: break;  // stays within the menu
    }
}

static void toggleMenu(App &app) {
    if (app.menu.open) {
        app.menu.open = false;
        return;
    }
    checkForUpdate(*app.updater);
    openMenu(app.menu, app.character);
    app.buddy.holdSpot = fitOnMonitor(app.buddy.position, WINDOW_SIZE / 2.0f);
}

static void tap(Buddy &buddy) {
    wake(buddy);
    if (buddy.action != Action::Hop) startAction(buddy, Action::Hop);
}

static void updateDrag(App &app, bool pressed, float dt) {
    Buddy &buddy = app.buddy;
    Drag &drag = app.drag;
    int x, y;
    platformCursor(x, y);
    Vector2 cursor = {(float)x, (float)y};
    Vector2 grip = gripOffset(buddy, *app.model);

    if (pressed) drag = {Drag::Pressed, cursor, {}};
    if (drag.state == Drag::Pressed && Vector2Distance(cursor, drag.start) > DRAG_DISTANCE) {
        drag.state = Drag::Carrying;
        drag.slack = Vector2Subtract(Vector2Add(buddy.position, grip), cursor);
        pickUp(buddy);
    }
    if (drag.state == Drag::Carrying) {
        drag.slack = Vector2Scale(drag.slack, 1 - fminf(GRIP_SPEED * dt, 1));
        buddy.holdSpot = Vector2Subtract(Vector2Add(cursor, drag.slack), grip);
    }
    if (drag.state == Drag::None || IsMouseButtonDown(MOUSE_BUTTON_LEFT)) return;

    if (drag.state == Drag::Carrying)
        dropToSleep(buddy, fitOnMonitor(buddy.position, DROP_MARGIN));
    else
        tap(buddy);
    drag.state = Drag::None;
}

static bool isChoosing(const Menu &menu) {
    return menu.open && menu.page == MenuPage::Characters;
}

static void updateModels(App &app) {
    int arrived = receiveModel(app.library);
    app.model = needModel(app.library, app.character);
    app.preview = isChoosing(app.menu) ? findModel(app.library, app.menu.browsed) : nullptr;
    // Comes up once it can be seen.
    if (!app.preview) app.menu.browseTime = 0;

    if (arrived < 0) return;
    RenderTexture2D &portrait = app.menu.portraits[arrived];
    if (!portrait.id)
        portrait = renderPortrait(CHARACTERS[arrived], app.library.entries[arrived].model);
}

static void update(App &app, float dt) {
    if (app.updater->state == UpdateState::Ready && installUpdate(*app.updater)) {
        app.restart = true;
        app.running = false;
    }
    setUpdateLabel(app.menu, updateLabel(*app.updater));

    bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    bool menuWasOpen = app.menu.open;
    Vector2 mouse = Vector2Subtract(GetMousePosition(), WINDOW_CENTRE);
    applyChoice(app, updateMenu(app.menu, mouse, IsCursorOnScreen(), clicked, dt));
    updateDrag(app, clicked && !menuWasOpen, dt);
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && app.drag.state == Drag::None) toggleMenu(app);

    app.buddy.held = app.menu.open;
    updateBuddy(app.buddy, *app.model, dt);
    updateModels(app);
}

static void placeWindow(const App &app) {
    const Buddy &buddy = app.buddy;
    SetWindowPosition((int)buddy.position.x - WINDOW_SIZE / 2,
                      (int)buddy.position.y - WINDOW_SIZE / 2);
    if (app.menu.open) {
        platformSetClickArea(WINDOW_SIZE / 2, WINDOW_SIZE / 2, (int)MENU_RADIUS);
        return;
    }
    if (app.drag.state == Drag::Carrying) {
        platformSetClickArea(WINDOW_SIZE / 2, WINDOW_SIZE / 2, WINDOW_SIZE);
        return;
    }
    const Rig &rig = app.model->rig;
    float tall = fmaxf((rig.hipHeight + rig.head.y) * rig.scale * 1.2f, CLICK_HEIGHT);
    Vector3 middle = {0, tall / 2 + buddy.pose.height * rig.scale, 0};
    Vector2 centre = Vector2Add(WINDOW_CENTRE, screenOffset(middle));
    platformSetClickArea((int)centre.x, (int)centre.y, (int)(CLICK_RADIUS * tall / CLICK_HEIGHT));
}

static void draw(const App &app) {
    const Menu &menu = app.menu;
    bool menuVisible = menu.progress > 0, choosing = isChoosing(menu);
    bool needsRoom = app.buddy.ball.shown > 0 || app.buddy.pose.height > 0;
    const RenderTexture2D &buddyCanvas = needsRoom && !menuVisible ? app.windowCanvas : app.buddyCanvas;
    if (app.preview)
        drawPreview(CHARACTERS[menu.browsed], *app.preview, menu.browseTime, app.buddyCanvas);
    else if (!choosing)
        drawBuddy(app.buddy, *app.model, buddyCanvas);
    if (menuVisible) {
        BeginTextureMode(app.windowCanvas);
        ClearBackground(BLANK);
        BeginMode2D({Vector2Scale(WINDOW_CENTRE, SMOOTHING), {0, 0}, 0, (float)SMOOTHING});
        drawMenu(app.menu);
        EndMode2D();
        EndTextureMode();
    }

    BeginDrawing();
    ClearBackground(BLANK);
    BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
    if (menuVisible) drawCanvas(app.windowCanvas, WINDOW_CENTRE);
    Vector2 centre = {WINDOW_CENTRE.x, WINDOW_CENTRE.y - MENU_LIFT * app.menu.progress};
    if (app.preview)
        showPreview(app.buddyCanvas, menu.browseTime, WINDOW_CENTRE);
    else if (!choosing)
        showBuddy(app.buddy, *app.model, buddyCanvas, centre);
    EndBlendMode();
    if (!choosing) drawScreenMarks(app.buddy.screenMarks, centre);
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
        switchToProgram(app.updater->program, CHARACTERS[app.character].id);
        return 1;
    }
    return 0;
}
