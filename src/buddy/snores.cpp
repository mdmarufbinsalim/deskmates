#include "buddy/snores.h"
#include "graphics/canvas.h"
#include "raymath.h"

const Color OUTLINE = {38, 42, 66, 255};
const int LETTERS = 3;
const float LIFE_TIME = 3.6f;  // of one letter
const float SETTLE_TIME = 0.5f;  // lets the head come to rest first
const float FADE_TIME = 0.35f;  // of all letters after waking up
const float RISE = 56, DRIFT = 32, SWAY = 3.5f;
const float FOLLOW_SPEED = 1.5f;
const float GAP = 5;  // between the head and a new letter
const float SMALLEST = 15, LARGEST = 32;

void updateSnores(Snores &snores, bool asleep, Vector2 head, float side, float dt) {
    if (asleep && snores.shown == 0) {
        snores.time = -SETTLE_TIME;
        snores.side = side;
    }
    // Stays behind when the sleeper gets up, and hardly moves with its breath.
    if (asleep) snores.head = Vector2Lerp(snores.head, head, snores.time < 0 ? 1 : fminf(FOLLOW_SPEED * dt, 1));
    snores.time += dt;
    snores.shown = Clamp(snores.shown + (asleep ? dt : -dt) / FADE_TIME, 0, 1);
}

// Eases from 0 to 1.
static float smooth(float part) {
    part = Clamp(part, 0, 1);
    return part * part * (3 - 2 * part);
}

static float distanceToLine(Vector2 point, Vector2 from, Vector2 to) {
    Vector2 line = Vector2Subtract(to, from), offset = Vector2Subtract(point, from);
    float along = Clamp(Vector2DotProduct(offset, line) / Vector2LengthSqr(line), 0, 1);
    return Vector2Distance(offset, Vector2Scale(line, along));
}

// A picture moves and fades more smoothly than shapes drawn one by one.
static Texture2D drawLetter() {
    const int size = 64;
    const float half = 13, thickness = 4.5f, outline = 4.5f;
    const Vector2 corners[] = {{-half, -half * 1.1f}, {half, -half * 1.1f}, {-half, half * 1.1f}, {half, half * 1.1f}};
    Image image = GenImageColor(size, size, BLANK);
    for (int y = 0; y < size; y++)
        for (int x = 0; x < size; x++) {
            Vector2 point = {x + 0.5f - size / 2.0f, y + 0.5f - size / 2.0f};
            float distance = 1000;
            for (int i = 0; i < 3; i++) distance = fminf(distance, distanceToLine(point, corners[i], corners[i + 1]));
            Color color = ColorLerp(OUTLINE, WHITE, Clamp(thickness + 0.5f - distance, 0, 1));
            ImageDrawPixel(&image, x, y, Fade(color, Clamp(thickness + outline + 0.5f - distance, 0, 1)));
        }
    Texture2D texture = LoadTextureFromImage(image);
    UnloadImage(image);
    GenTextureMipmaps(&texture);
    SetTextureFilter(texture, TEXTURE_FILTER_TRILINEAR);
    return texture;
}

Snores loadSnores() {
    Snores snores = {};
    snores.letter = drawLetter();
    return snores;
}

void unloadSnores(Snores &snores) {
    UnloadTexture(snores.letter);
}

void drawSnores(const Snores &snores) {
    if (snores.shown <= 0) return;
    beginCanvasBlend();
    for (int i = 0; i < LETTERS; i++) {
        float age = snores.time / LIFE_TIME - (float)i / LETTERS;
        if (age < 0) continue;
        age -= floorf(age);
        float fade = smooth(age / 0.2f) * smooth((1 - age) / 0.45f) * snores.shown;
        float size = Lerp(SMALLEST, LARGEST, age);
        float sway = sinf(age * 2 * PI);
        Vector2 centre = {snores.head.x + snores.side * (DRIFT * age + SWAY * sway), snores.head.y - GAP - RISE * age};
        float turn = snores.side * (7 + 8 * sway);
        const Texture2D &letter = snores.letter;
        DrawTexturePro(letter, {0, 0, (float)letter.width, (float)letter.height}, {centre.x, centre.y, size, size},
                       {size / 2, size / 2}, turn, Fade(WHITE, fade));
    }
    EndBlendMode();
}
