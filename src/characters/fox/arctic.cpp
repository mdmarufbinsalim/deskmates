#include "characters/fox/breed.h"
#include "characters/furry.h"

const Color SNOW = {255, 254, 252, 255};
const Color CREAM = {246, 230, 206, 255};

static Color paint(Vector3 point) {
    float patch = 0.5f + 0.5f * sinf(point.z * 0.8f + point.y * 0.6f);
    return ColorLerp(SNOW, CREAM, 0.45f * patch);
}

static Color paintHead(Vector3 point) { return ColorLerp(SNOW, CREAM, 0.6f * ramp(0.6f, -0.6f, point.z)); }
static Color paintEar(Vector3, float) { return SNOW; }

static CharacterShape buildShape() {
    FoxBreed breed;
    // Round all over, which keeps it warm.
    breed.girth = 1.12f;
    breed.earHeight = 0.5f;
    breed.earTip = 0.8f;
    breed.muzzle = 0.8f;
    breed.tail = 1.3f;
    breed.fur = 1.4f;
    breed.earLining = {250, 236, 228, 255};
    breed.earMiddle = {236, 204, 196, 255};
    breed.pad = {214, 196, 194, 255};
    breed.toes = {206, 198, 198, 255};
    breed.whisker = {196, 192, 194, 255};
    breed.head = paintHead;
    breed.ear = paintEar;
    breed.body = breed.leg = breed.tailCoat = paint;
    return foxShape(breed);
}

Character arcticFox() {
    return {"arctic-fox", "Frost", "Arctic fox", {150, 208, 255, 255}, buildShape, animateCurious, 120, 320,
            {0.1f, 5.0f, 0.4f}};
}
