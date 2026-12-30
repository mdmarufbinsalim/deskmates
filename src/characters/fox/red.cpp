#include "characters/fox/breed.h"
#include "characters/furry.h"

const Color COAT = {242, 138, 56, 255};
const Color DEEP = {214, 102, 36, 255};
const Color CREAM = {255, 240, 220, 255};
const Color SOOT = {66, 48, 46, 255};

static Color paintHead(Vector3 point) {
    float side = fabsf(point.x);
    // White cheeks and sides of the muzzle, with the orange running down the nose.
    float cheek = ramp(1.15f, 0.65f, point.y + 0.12f * sinf(point.x * 6)) * ramp(-0.4f, 0.5f, point.z);
    float muzzle = ramp(2.2f, 2.7f, point.z) * ramp(1.35f, 1.1f, point.y) * ramp(0.12f, 0.4f, side);
    float crown = 0.55f * ramp(2.2f, 3.6f, point.y);
    return ColorLerp(ColorLerp(COAT, DEEP, crown), CREAM, fmaxf(cheek, muzzle));
}

// Black at the tips and down the back.
static Color paintEar(Vector3 point, float up) {
    float black = fmaxf(ramp(0.62f, 0.78f, up), ramp(0.1f, -0.1f, point.z) * ramp(0.15f, 0.4f, up));
    return ColorLerp(COAT, SOOT, black);
}

static Color paintBody(Vector3 point) {
    float wave = 0.15f * sinf(point.z * 2.6f + point.y * 1.7f);
    float back = ramp(2.0f, 3.8f, point.y) * ramp(4, 2.6f, point.z);
    float bib = ramp(2.4f, 3.3f, point.z) * ramp(1.9f, 1.3f, fabsf(point.x) + 0.15f * sinf(point.y * 5));
    float pale = fmaxf(bib, ramp(0.6f, -0.6f, point.y));
    return ColorLerp(ColorLerp(COAT, DEEP, Clamp(back + wave, 0, 1)), CREAM, pale);
}

static Color paintTail(Vector3 point) {
    float ragged = 0.18f * sinf(point.x * 7) + 0.18f * sinf(point.y * 6);
    Color coat = ColorLerp(COAT, SOOT, 0.6f * ramp(-2.2f, -4.0f, point.z + ragged));
    return ColorLerp(coat, CREAM, ramp(-4.1f, -4.5f, point.z + ragged));
}

static Color paintLeg(Vector3 point) {
    float ragged = 0.2f * sinf(point.x * 7 + point.z * 5);
    return ColorLerp(COAT, SOOT, ramp(-1.9f, -2.7f, point.y + ragged));
}

static CharacterShape buildShape() {
    FoxBreed breed;
    breed.earLining = CREAM;
    breed.earMiddle = {214, 164, 140, 255};
    breed.pad = {88, 66, 64, 255};
    breed.toes = {34, 25, 26, 255};
    breed.whisker = {158, 122, 108, 255};
    breed.head = paintHead;
    breed.ear = paintEar;
    breed.body = paintBody;
    breed.leg = paintLeg;
    breed.tailCoat = paintTail;
    return foxShape(breed);
}

Character redFox() {
    return {"fox", "Maple", "Fox", {255, 138, 61, 255}, buildShape, animateCurious, 130, 340,
            {0.1f, 6.0f, 0.45f}};
}
