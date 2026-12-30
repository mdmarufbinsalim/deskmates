#include "characters/roster.h"
#include "graphics/canvas.h"
#include "menu/layout.h"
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

static void drawDock(float inner, float outer, float start, float end, Color fill, float opacity) {
    float middle = (inner + outer) / 2, cap = (outer - inner) / 2;
    Color edge = fadeBy(EDGE, opacity);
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
    if (button.choice.type == MenuChoice::Quit || button.choice.type == MenuChoice::Uninstall)
        accent = DANGER;

    drawDisc(centre, radius + 5 * button.hover, Fade(accent, 0.22f * button.hover * appear));
    if (isPortrait) {
        drawDisc(centre, radius, Fade(accent, Lerp(0.16f, 0.45f, button.hover) * appear));
        if (button.choice.character == menu.character)
            drawOutline(centre, radius, 2, Fade(accent, appear));
        Texture2D portrait = menu.portraits[button.choice.character].texture;
        float size = radius * 1.5f;
        DrawTexturePro(portrait, {0, 0, (float)portrait.width, -(float)portrait.height},
                       {centre.x, centre.y, size, size}, {size / 2, size / 2}, 0,
                       Fade(WHITE, appear));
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

void drawMenu(const Menu &menu) {
    float progress = menu.progress;
    float fade = Clamp(progress * 2, 0, 1);
    float grow = Lerp(0.85f, 1, 1 - powf(1 - progress, 3));

    // Keeps the alpha correct when drawing onto a transparent canvas.
    rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA, RL_ONE,
                              RL_ONE_MINUS_SRC_ALPHA, RL_FUNC_ADD, RL_FUNC_ADD);
    BeginBlendMode(BLEND_CUSTOM_SEPARATE);

    Color glass = fadeBy(GLASS, fade);
    Color edge = fadeBy(EDGE, fade);
    DrawRing({0, 0}, RING_INNER * grow, RING_OUTER * grow, 0, 360, 128, glass);
    drawOutline({0, 0}, RING_OUTER * grow, 1, edge);
    drawOutline({0, 0}, RING_INNER * grow + 1, 1, edge);

    float dockHalf = DOCK_STEP * (CHARACTERS.size() - 1) / 2.0f;
    drawDock(DOCK_INNER * grow, DOCK_OUTER * grow, -90 - dockHalf, -90 + dockHalf, glass, fade);
    for (const MenuButton &button : menu.buttons) {
        if (button.choice.type == MenuChoice::Switch || button.choice.type == MenuChoice::Perform)
            continue;
        Vector2 centre = onCircle(button.angle, button.distance * grow);
        drawDisc(centre, 25 * button.shown, glass);
        drawOutline(centre, 25 * button.shown, 1, edge);
    }

    int count = (int)menu.buttons.size();
    for (int i = 0; i < count; i++) {
        float delay = 0.5f * i / count;
        float appear = Clamp((progress - delay) / 0.5f, 0, 1);
        drawButton(menu, menu.buttons[i], fminf(appear, menu.buttons[i].shown));
    }
    drawLabel(menu, fade);
    EndBlendMode();
}
