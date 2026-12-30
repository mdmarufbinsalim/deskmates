#include "menu.h"
#include "fonts.h"
#include "raymath.h"
#include "rlgl.h"

#include <algorithm>
#include <cstring>

const float OPEN_TIME = 0.32f;
const float CLOSE_TIME = 0.16f;
const float AWAY_LIMIT = 3.0f;

const float RING_INNER = 96, RING_OUTER = 150;
const float DOCK_INNER = 156, DOCK_OUTER = MENU_RADIUS;
const float ACTION_DISTANCE = (RING_INNER + RING_OUTER) / 2;
const float DOCK_DISTANCE = (DOCK_INNER + DOCK_OUTER) / 2;
const float DOCK_STEP = 21;  // degrees between portraits
const int PORTRAIT_SIZE = 128;
const int TEXT_SIZE = 13, ICON_SIZE = 20;

const Color GLASS = {22, 23, 32, 232};
const Color EDGE = {255, 255, 255, 34};
const Color BUTTON = {255, 255, 255, 20};
const Color DANGER = {240, 82, 82, 255};

const int ICON_POWER = 0xe140;

struct ActionStyle {
    const char *label;
    int icon;  // Lucide codepoint
};

static ActionStyle actionStyle(Action action) {
    switch (action) {
        case Action::Idle: return {"Look around", 0xe0ba};
        case Action::Walk: return {"Walk", 0xe3b9};
        case Action::Run: return {"Run", 0xe1b4};
        case Action::Sit: return {"Sit", 0xe2c0};
        case Action::Sleep: return {"Sleep", 0xe11e};
        case Action::Hop: return {"Jump", 0xe04a};
        case Action::Pounce: return {"Pounce", 0xe0ac};
        case Action::Stretch: return {"Stretch", 0xe1c6};
        case Action::Groom: return {"Groom", 0xe412};
        case Action::Dig: return {"Dig", 0xe15d};
        case Action::ChaseTail: return {"Chase tail", 0xe145};
        case Action::Wave: return {"Wave", 0xe1d7};
        case Action::Dance: return {"Dance", 0xe122};
        case Action::Twirl: return {"Twirl", 0xe1b0};
    }
    return {"", 0};
}

static Font loadFont(const unsigned char *data, int size, int pixels, int *codepoints, int count) {
    Font font = LoadFontFromMemory(".ttf", data, size, pixels * SMOOTHING, codepoints, count);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    return font;
}

static RenderTexture2D renderPortrait(const Character &character, const CharacterModel &model) {
    const Rig &rig = model.rig;
    const float yaw = 0.35f;
    Vector3 face = {0, rig.hipHeight + rig.head.y + 4.5f, rig.head.z * 1.8f};
    face = Vector3Scale(Vector3RotateByAxisAngle(face, {0, 1, 0}, yaw), rig.scale);
    Camera3D camera = {Vector3Add(face, {0, 8, 40}), face, {0, 1, 0}, 14 * rig.scale,
                       CAMERA_ORTHOGRAPHIC};

    Pose pose = character.animate(Action::Idle, 0, 0, character.tail);
    pose.tailPitch = 0;
    pose.headYaw = 0;
    RenderTexture2D portrait = LoadRenderTexture(PORTRAIT_SIZE, PORTRAIT_SIZE);
    SetTextureFilter(portrait.texture, TEXTURE_FILTER_BILINEAR);
    BeginTextureMode(portrait);
    ClearBackground(BLANK);
    BeginMode3D(camera);
    drawCharacter(model, pose, yaw, false);
    EndMode3D();
    EndTextureMode();
    return portrait;
}

Menu loadMenu(const std::vector<CharacterModel> &models) {
    Menu menu = {};
    menu.text = loadFont(INTER_TTF, sizeof(INTER_TTF), TEXT_SIZE, nullptr, 0);

    std::vector<int> icons = {ICON_POWER};
    for (int i = 0; i <= (int)Action::Twirl; i++) icons.push_back(actionStyle((Action)i).icon);
    menu.icons = loadFont(ICONS_TTF, sizeof(ICONS_TTF), ICON_SIZE, icons.data(), (int)icons.size());

    for (size_t i = 0; i < models.size(); i++)
        menu.portraits.push_back(renderPortrait(CHARACTERS[i], models[i]));
    return menu;
}

void unloadMenu(Menu &menu) {
    UnloadFont(menu.text);
    UnloadFont(menu.icons);
    for (RenderTexture2D portrait : menu.portraits) UnloadRenderTexture(portrait);
}

void openMenu(Menu &menu, int character) {
    menu.open = true;
    menu.awayTime = 0;
    menu.character = character;
    menu.buttons.clear();

    std::vector<Action> actions = {Action::Hop};
    for (Action action : CHARACTERS[character].habits)
        if (std::find(actions.begin(), actions.end(), action) == actions.end())
            actions.push_back(action);

    for (size_t i = 0; i < actions.size(); i++) {
        ActionStyle style = actionStyle(actions[i]);
        menu.buttons.push_back({{MenuChoice::Perform, actions[i], 0}, style.label, style.icon,
                                -90 + 360.0f * i / actions.size(), ACTION_DISTANCE, 21, 0});
    }
    int count = (int)CHARACTERS.size();
    for (int i = 0; i < count; i++)
        menu.buttons.push_back({{MenuChoice::Switch, Action::Idle, i}, CHARACTERS[i].name, 0,
                                -90 + (i - (count - 1) / 2.0f) * DOCK_STEP, DOCK_DISTANCE, 24, 0});
    menu.buttons.push_back({{MenuChoice::Quit, Action::Idle, 0}, "Quit", ICON_POWER,
                            90, DOCK_DISTANCE, 19, 0});
}

static Vector2 onCircle(float degrees, float distance) {
    return {cosf(degrees * DEG2RAD) * distance, sinf(degrees * DEG2RAD) * distance};
}

MenuChoice updateMenu(Menu &menu, Vector2 mouse, bool mouseInside, bool clicked, float dt) {
    menu.progress += dt / (menu.open ? OPEN_TIME : -CLOSE_TIME);
    menu.progress = Clamp(menu.progress, 0, 1);
    if (!menu.open) return {};

    MenuButton *hovered = nullptr;
    for (MenuButton &button : menu.buttons) {
        Vector2 centre = onCircle(button.angle, button.distance);
        bool over = mouseInside && Vector2Distance(mouse, centre) <= button.radius + 3;
        if (over) hovered = &button;
        button.hover = Lerp(button.hover, over ? 1.0f : 0.0f, fminf(18 * dt, 1));
    }

    menu.awayTime = mouseInside ? 0 : menu.awayTime + dt;
    MenuChoice choice = {};
    if (clicked) choice = hovered ? hovered->choice : MenuChoice{MenuChoice::Close, {}, 0};
    if (menu.awayTime > AWAY_LIMIT) choice.type = MenuChoice::Close;

    if (choice.type == MenuChoice::Switch) openMenu(menu, choice.character);
    else if (choice.type != MenuChoice::None) menu.open = false;
    return choice;
}

static float easeOutBack(float t) {
    float u = t - 1;
    return 1 + 2.4f * u * u * u + 1.4f * u * u;
}

static Color mix(Color from, Color to, float amount) {
    auto channel = [&](int a, int b) { return (unsigned char)Lerp((float)a, (float)b, amount); };
    return {channel(from.r, to.r), channel(from.g, to.g), channel(from.b, to.b),
            channel(from.a, to.a)};
}

static void drawDisc(Vector2 centre, float radius, Color color) {
    DrawCircleSector(centre, radius, 0, 360, 64, color);
}

static void drawOutline(Vector2 centre, float radius, float width, Color color) {
    DrawRing(centre, radius - width, radius, 0, 360, 96, color);
}

static void drawDock(float inner, float outer, float start, float end, Color fill, float opacity) {
    float middle = (inner + outer) / 2, cap = (outer - inner) / 2;
    Color edge = Fade(EDGE, EDGE.a / 255.0f * opacity);
    DrawRing({0, 0}, inner, outer, start, end, 64, fill);
    DrawRing({0, 0}, outer - 1, outer, start, end, 64, edge);
    DrawRing({0, 0}, inner, inner + 1, start, end, 64, edge);
    DrawCircleSector(onCircle(start, middle), cap, start - 180, start, 32, fill);
    DrawCircleSector(onCircle(end, middle), cap, end, end + 180, 32, fill);
    DrawRing(onCircle(start, middle), cap - 1, cap, start - 180, start, 32, edge);
    DrawRing(onCircle(end, middle), cap - 1, cap, end, end + 180, 32, edge);
}

static void drawIcon(const Font &font, int icon, Vector2 centre, float scale, Color color) {
    Rectangle source = GetGlyphAtlasRec(font, icon);
    float width = source.width / SMOOTHING * scale, height = source.height / SMOOTHING * scale;
    DrawTexturePro(font.texture, source, {centre.x, centre.y, width, height},
                   {width / 2, height / 2}, 0, color);
}

static void drawButton(const Menu &menu, const MenuButton &button, float appear) {
    float scale = easeOutBack(appear) * (1 + button.hover * 0.12f);
    float radius = button.radius * scale;
    Vector2 centre = onCircle(button.angle, button.distance * Lerp(0.75f, 1, appear));

    bool isPortrait = button.choice.type == MenuChoice::Switch;
    Color accent = CHARACTERS[isPortrait ? button.choice.character : menu.character].accent;
    if (button.choice.type == MenuChoice::Quit) accent = DANGER;

    drawDisc(centre, radius + 5 * button.hover, Fade(accent, 0.22f * button.hover * appear));
    if (isPortrait) {
        drawDisc(centre, radius, Fade(accent, Lerp(0.16f, 0.45f, button.hover) * appear));
        if (button.choice.character == menu.character)
            drawOutline(centre, radius, 2, Fade(accent, appear));
        float size = radius * 1.5f;
        DrawTexturePro(menu.portraits[button.choice.character].texture,
                       {0, 0, (float)PORTRAIT_SIZE, -(float)PORTRAIT_SIZE},
                       {centre.x, centre.y, size, size}, {size / 2, size / 2}, 0,
                       Fade(WHITE, appear));
        return;
    }
    Color fill = mix(BUTTON, accent, button.hover);
    drawDisc(centre, radius, Fade(fill, fill.a / 255.0f * appear));
    drawIcon(menu.icons, button.icon, centre, scale, Fade(WHITE, appear));
}

static void drawLabel(const Menu &menu, float opacity) {
    const MenuButton *hovered = nullptr;
    for (const MenuButton &button : menu.buttons)
        if (button.hover > 0.3f && (!hovered || button.hover > hovered->hover)) hovered = &button;

    const char *text = hovered ? hovered->label : CHARACTERS[menu.character].name;
    Vector2 size = MeasureTextEx(menu.text, text, TEXT_SIZE, 0);
    float width = roundf(size.x) + 22, height = 23, y = 65;
    DrawRectangleRounded({-width / 2, y, width, height}, 1, 24, Fade(GLASS, 0.94f * opacity));
    DrawTextEx(menu.text, text, {-roundf(size.x) / 2, y + (height - size.y) / 2}, TEXT_SIZE, 0,
               Fade(WHITE, opacity));
}

void drawMenu(const Menu &menu) {
    float progress = menu.progress;
    float fade = Clamp(progress * 2, 0, 1);
    float grow = Lerp(0.85f, 1, 1 - powf(1 - progress, 3));

    // Keeps the alpha correct when drawing onto a transparent canvas.
    rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA, RL_ONE,
                              RL_ONE_MINUS_SRC_ALPHA, RL_FUNC_ADD, RL_FUNC_ADD);
    BeginBlendMode(BLEND_CUSTOM_SEPARATE);

    Color glass = Fade(GLASS, GLASS.a / 255.0f * fade);
    Color edge = Fade(EDGE, EDGE.a / 255.0f * fade);
    DrawRing({0, 0}, RING_INNER * grow, RING_OUTER * grow, 0, 360, 128, glass);
    drawOutline({0, 0}, RING_OUTER * grow, 1, edge);
    drawOutline({0, 0}, RING_INNER * grow + 1, 1, edge);

    float dockHalf = DOCK_STEP * (CHARACTERS.size() - 1) / 2.0f;
    drawDock(DOCK_INNER * grow, DOCK_OUTER * grow, -90 - dockHalf, -90 + dockHalf, glass, fade);
    Vector2 quit = onCircle(90, DOCK_DISTANCE * grow);
    drawDisc(quit, 25, glass);
    drawOutline(quit, 25, 1, edge);

    int count = (int)menu.buttons.size();
    for (int i = 0; i < count; i++) {
        float delay = 0.5f * i / count;
        drawButton(menu, menu.buttons[i], Clamp((progress - delay) / 0.5f, 0, 1));
    }
    drawLabel(menu, fade);
    EndBlendMode();
}
