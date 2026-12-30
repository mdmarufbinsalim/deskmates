#include "buddy/buddy.h"
#include "characters/roster.h"
#include "graphics/canvas.h"
#include "menu/layout.h"
#include "menu/preview.h"
#include "rlgl.h"

const Color GLASS = {22, 23, 32, 232};
const Color EDGE = {255, 255, 255, 34};
const Color BUTTON = {255, 255, 255, 20};
const Color DANGER = {240, 82, 82, 255};

static float easeOutBack(float t) {
    float u = t - 1;
    return 1 + 2.4f * u * u * u + 1.4f * u * u;
}

// Unlike Fade, keeps the colour's own transparency.
static Color fadeBy(Color color, float opacity) {
    return Fade(color, color.a / 255.0f * opacity);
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

static void drawIcon(const Font &font, int icon, Vector2 centre, float scale, Color color) {
    Rectangle source = GetGlyphAtlasRec(font, icon);
    float width = source.width / SMOOTHING * scale, height = source.height / SMOOTHING * scale;
    DrawTexturePro(font.texture, source, {centre.x, centre.y, width, height},
                   {width / 2, height / 2}, 0, color);
}

static void drawText(const Font &font, int fontSize, const char *text, float y, Color color) {
    float width = MeasureTextEx(font, text, (float)fontSize, 0).x;
    DrawTextEx(font, text, {-roundf(width) / 2, y}, (float)fontSize, 0, color);
}

static void drawPortrait(const Menu &menu, int character, Vector2 centre, float radius, float hover,
                         bool marked, float opacity) {
    Color accent = CHARACTERS[character].accent;
    drawDisc(centre, radius, Fade(accent, Lerp(0.16f, 0.45f, hover) * opacity));
    if (marked) drawOutline(centre, radius, 2, Fade(accent, opacity));
    Texture2D portrait = menu.portraits[character].texture;
    float size = radius * 1.5f;
    DrawTexturePro(portrait, {0, 0, (float)portrait.width, -(float)portrait.height},
                   {centre.x, centre.y, size, size}, {size / 2, size / 2}, 0, Fade(WHITE, opacity));
}

static void drawPill(Vector2 centre, float stretch, float radius, Color color) {
    float half = stretch + radius;
    DrawRectangleRounded({centre.x - half, centre.y - radius, half * 2, radius * 2}, 1, 24, color);
}

// The current character next to the label, so that it reads as a button.
static void drawCharactersButton(const Menu &menu, const MenuButton &button, Vector2 centre,
                                 float scale, Color accent, float opacity) {
    float radius = button.radius * scale, stretch = button.stretch * scale;
    drawPill(centre, stretch, radius + 1.5f, Fade(accent, Lerp(0.7f, 1, button.hover) * opacity));
    drawPill(centre, stretch, radius, Fade(mix({GLASS.r, GLASS.g, GLASS.b, 255}, accent, button.hover * 0.45f), opacity));
    drawPortrait(menu, button.choice.character, {centre.x - stretch, centre.y}, radius - 2,
                 button.hover, false, opacity);
    float left = centre.x - stretch + radius + 4;
    DrawTextEx(menu.text, button.label.c_str(), {left, centre.y - TEXT_SIZE / 2.0f}, TEXT_SIZE, 0,
               Fade(WHITE, opacity));
}

static void drawSelectButton(const Menu &menu, const MenuButton &button, float scale, Color accent,
                             float opacity) {
    drawPill(button.centre, button.stretch * scale, button.radius * scale,
             Fade(accent, Lerp(0.85f, 1, button.hover) * opacity));
    drawText(menu.text, TEXT_SIZE, button.label.c_str(), button.centre.y - TEXT_SIZE / 2.0f,
             Fade({20, 20, 28, 255}, opacity));
}

static void drawButton(const Menu &menu, const MenuButton &button, float appear) {
    float scale = easeOutBack(appear) * (1 + button.hover * 0.12f);
    float radius = button.radius * scale;
    Vector2 centre = Vector2Scale(button.centre, Lerp(0.75f, 1, appear));
    MenuChoice::Type type = button.choice.type;
    Color accent = CHARACTERS[menu.page == MenuPage::Characters ? menu.browsed : menu.character].accent;
    if (type == MenuChoice::Quit || type == MenuChoice::Uninstall) accent = DANGER;

    if (type == MenuChoice::Switch) {
        drawSelectButton(menu, button, scale, accent, appear);
        return;
    }
    if (type == MenuChoice::OpenCharacters) {
        drawCharactersButton(menu, button, centre, easeOutBack(appear), accent, appear);
        return;
    }
    drawDisc(centre, radius + 5 * button.hover, Fade(accent, 0.22f * button.hover * appear));
    if (!button.icon) {
        bool marked = button.choice.character == menu.browsed;
        drawPortrait(menu, button.choice.character, centre, radius, button.hover, marked, appear);
        return;
    }
    Color fill = mix(BUTTON, accent, button.hover);
    drawDisc(centre, radius, fadeBy(fill, appear));
    drawIcon(menu.icons, button.icon, centre, scale, Fade(WHITE, appear));
}

static void drawLabel(const Menu &menu, float opacity) {
    const MenuButton *hovered = nullptr;
    for (const MenuButton &button : menu.buttons)
        if (button.hover > 0.3f && (!hovered || button.hover > hovered->hover)) hovered = &button;

    const char *text = hovered ? hovered->label.c_str() : CHARACTERS[menu.character].name;
    Vector2 size = MeasureTextEx(menu.text, text, TEXT_SIZE, 0);
    float width = roundf(size.x) + 22, height = 23, y = 65;
    DrawRectangleRounded({-width / 2, y, width, height}, 1, 24, Fade(GLASS, 0.94f * opacity));
    DrawTextEx(menu.text, text, {-roundf(size.x) / 2, y + (height - size.y) / 2}, TEXT_SIZE, 0,
               Fade(WHITE, opacity));
}

static void drawActionPage(const Menu &menu, float fade, float grow) {
    Color glass = fadeBy(GLASS, fade);
    Color edge = fadeBy(EDGE, fade);
    DrawRing({0, 0}, RING_INNER * grow, RING_OUTER * grow, 0, 360, 128, glass);
    drawOutline({0, 0}, RING_OUTER * grow, 1, edge);
    drawOutline({0, 0}, RING_INNER * grow + 1, 1, edge);

    for (const MenuButton &button : menu.buttons) {
        if (button.choice.type == MenuChoice::Perform || button.stretch > 0) continue;
        Vector2 centre = Vector2Scale(button.centre, grow);
        drawDisc(centre, 25 * button.shown, glass);
        drawOutline(centre, 25 * button.shown, 1, edge);
    }
    drawLabel(menu, fade);
}

// The character itself is drawn on top by the app.
static void drawCharacterPage(const Menu &menu, float fade, float grow) {
    const Character &character = CHARACTERS[menu.browsed];
    drawDisc({0, 0}, PAGE_RADIUS * grow, fadeBy(GLASS, fade));
    drawOutline({0, 0}, PAGE_RADIUS * grow, 1, fadeBy(EDGE, fade));
    drawText(menu.text, TEXT_SIZE, "Choose your deskmate", HEADING_Y, Fade(WHITE, 0.7f * fade));

    // A lit stand under its feet.
    float ground = PREVIEW_CENTRE.y + screenOffset({0, 0, 0}).y * PREVIEW_SCALE;
    for (int i = 0; i < 3; i++)
        DrawEllipse(0, (int)ground, 92 - i * 14.0f, 27 - i * 4.0f, Fade(character.accent, 0.13f * fade));

    drawText(menu.title, TITLE_SIZE, character.name, NAME_Y, Fade(WHITE, fade));
    drawText(menu.text, TEXT_SIZE, character.kind, KIND_Y, Fade(character.accent, fade));
}

void drawMenu(const Menu &menu) {
    float progress = menu.progress;
    float fade = Clamp(progress * 2, 0, 1);
    float grow = Lerp(0.85f, 1, 1 - powf(1 - progress, 3));

    // Keeps the alpha correct when drawing onto a transparent canvas.
    rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA, RL_ONE,
                              RL_ONE_MINUS_SRC_ALPHA, RL_FUNC_ADD, RL_FUNC_ADD);
    BeginBlendMode(BLEND_CUSTOM_SEPARATE);

    if (menu.page == MenuPage::Actions)
        drawActionPage(menu, fade, grow);
    else
        drawCharacterPage(menu, fade, grow);

    int count = (int)menu.buttons.size();
    for (int i = 0; i < count; i++) {
        float delay = 0.5f * i / count;
        float appear = Clamp((progress - delay) / 0.5f, 0, 1);
        drawButton(menu, menu.buttons[i], fminf(appear, menu.buttons[i].shown));
    }
    EndBlendMode();
}
