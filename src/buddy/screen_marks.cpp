#include "buddy/screen_marks.h"
#include "animation/animation.h"
#include "graphics/canvas.h"
#include "raymath.h"

const int WIDTH = 256, HEIGHT = 448;  // of the picture
const float SCALE = 0.24f;  // from the picture to the window
const float STAY_TIME = 1.5f, FADE_TIME = 1.6f;
const float CLEAR_TIME = 0.25f;  // when the cat is interrupted
const float SPREAD = 20;  // further apart than the paws

struct Claw {
    float x, top, bottom, width;
};
const Claw CLAWS[] = {{46, 70, 300, 7}, {98, 10, 392, 10}, {152, 26, 440, 11}, {206, 96, 384, 8}};

// How far a point is inside the groove of a claw, which starts blunt and ends in a
// long tip. Below zero outside.
static float depth(const Claw &claw, float x, float y) {
    float along = (y - claw.top) / (claw.bottom - claw.top);
    if (along <= 0 || along >= 1) return -100;
    float middle = claw.x + 5 * sinf(along * PI) + 0.7f * sinf(y * 0.05f + claw.x);
    float taper = sqrtf(fminf(along / 0.2f, 1)) * powf(1 - along, 0.8f);
    float rough = 1 + 0.07f * sinf(y * 0.21f + claw.x * 2) + 0.07f * sinf(y * 0.53f + claw.x);
    return claw.width * taper * rough - fabsf(x - middle);
}

// Bright grooves with a dark edge, which show up on any background.
static Texture2D drawClaws() {
    Image image = GenImageColor(WIDTH, HEIGHT, BLANK);
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++) {
            float inside = -100, shadow = -100;
            for (const Claw &claw : CLAWS) {
                inside = fmaxf(inside, depth(claw, (float)x, (float)y));
                shadow = fmaxf(shadow, depth(claw, x - 3.0f, y - 2.0f));
            }
            float groove = Clamp(inside + 0.5f, 0, 1);
            float edge = 0.6f * Clamp((fmaxf(shadow, inside) + 5) / 5, 0, 1);
            float alpha = groove + edge * (1 - groove);
            if (alpha <= 0) continue;
            Color light = ColorLerp({205, 214, 228, 255}, WHITE, Clamp(inside / 4, 0, 1));
            ImageDrawPixel(&image, x, y, Fade(ColorLerp({24, 28, 40, 255}, light, groove / alpha), alpha));
        }
    Texture2D texture = LoadTextureFromImage(image);
    UnloadImage(image);
    GenTextureMipmaps(&texture);
    SetTextureFilter(texture, TEXTURE_FILTER_TRILINEAR);
    return texture;
}

ScreenMarks loadScreenMarks() {
    ScreenMarks screen = {};
    screen.claws = drawClaws();
    return screen;
}

void unloadScreenMarks(ScreenMarks &screen) {
    UnloadTexture(screen.claws);
}

void scratchScreen(ScreenMarks &screen, float time, const Vector2 paws[2]) {
    if (screenStroke(time, 0) == 0) {
        screen.strokes = 0;
        screen.marks.clear();
    }
    while (screen.strokes < SCREEN_STROKES && screenStroke(time, screen.strokes) > 0) {
        int paw = screen.strokes % 2;
        float side = paws[paw].x < 0 ? -1.0f : 1.0f;
        // Rakes inwards. The last one goes across the others.
        bool last = screen.strokes == SCREEN_STROKES - 1;
        Vector2 top = {paws[paw].x + side * (last ? SPREAD + 22 : SPREAD), paws[paw].y - (last ? -8 : 14)};
        screen.marks.push_back({top, -side * (last ? 50 : GetRandomValue(16, 24)), side, 0});
        screen.strokes++;
    }
}

void updateScreenMarks(ScreenMarks &screen, bool inUse, Vector2 moved, float dt) {
    screen.shown = inUse ? 1 : fmaxf(screen.shown - dt / CLEAR_TIME, 0);
    if (screen.shown == 0) screen.marks.clear();
    for (ScreenMark &mark : screen.marks) {
        mark.age += dt;
        mark.top = Vector2Subtract(mark.top, moved);
    }
}

void drawScreenMarks(const ScreenMarks &screen, Vector2 centre) {
    if (screen.marks.empty()) return;
    beginCanvasBlend();
    for (const ScreenMark &mark : screen.marks) {
        float fade = Clamp(1 - (mark.age - STAY_TIME) / FADE_TIME, 0, 1) * screen.shown;
        // Grows downwards with the paw.
        float height = HEIGHT * Clamp(mark.age / SCREEN_RAKE_TIME, 0, 1);
        Rectangle place = {centre.x + mark.top.x, centre.y + mark.top.y, WIDTH * SCALE, height * SCALE};
        DrawTexturePro(screen.claws, {0, 0, WIDTH * mark.side, height}, place, {WIDTH * SCALE / 2, 0},
                       -mark.slant, Fade(WHITE, fade));
    }
    EndBlendMode();
}
