#include "characters/dog/breed.h"
#include "characters/furry.h"

const Color GOLDEN_TAN = {190, 124, 62, 255};
const Color PALE_TAN = {222, 160, 98, 255};
const Color MAHOGANY = {138, 70, 30, 255};
const Color BLACK_COAT = {30, 25, 27, 255};

// `depth` runs from 0 for gold over 1 for mahogany to 2 for black.
static Color shade(float depth) {
    depth = Clamp(depth, 0, 2);
    return depth < 1 ? ColorLerp(GOLDEN_TAN, MAHOGANY, depth) : ColorLerp(MAHOGANY, BLACK_COAT, depth - 1);
}

// Locks of darker hair that hang down around the neck, from -1 to 1.
static float locks(Vector3 point, float middle) {
    float around = atan2f(point.x, point.z - middle);
    return 0.65f * sinf(around * 8 + point.y * 0.7f) + 0.35f * sinf(around * 13 - point.y * 0.9f + 1);
}

// A black face between streaked cheeks.
static Color paintHead(Vector3 point) {
    float side = fabsf(point.x);
    float ragged = 0.1f * sinf(point.y * 7) + 0.08f * sinf(point.x * 9);
    float mask = ramp(0.1f, 1.2f, point.z - fmaxf(side - 0.8f, 0) + ragged);
    float crown = ramp(2.1f, 3, point.y + ragged) * ramp(2, 1.1f, side);
    float cheek = 0.55f + 0.5f * locks(point, 0) + 0.4f * ramp(1.2f, 2.6f, point.y);
    return shade(fmaxf(cheek, 2 * fmaxf(mask, crown)));
}

// A black saddle that fades through mahogany into golden haunches, and a dark mane.
static Color paintBody(Vector3 point) {
    float side = fabsf(point.x);
    float ragged = 0.2f * sinf(point.z * 4) + 0.12f * sinf(point.z * 9 + point.x * 3);
    float edge = 1.5f + 0.9f * ramp(-2, -3.8f, point.z);
    float above = point.y + ragged - edge;
    float saddle = ramp(-1.3f, 0, above) + ramp(0, 0.45f, above);
    float mane = ramp(1.8f, 3, point.z + 0.2f * point.y);
    float throat = ramp(1.8f, 0.2f, side) * ramp(3, 4.2f, point.z);
    float nape = ramp(1.2f, -0.6f, point.z - 2.4f - 0.63f * (point.y - 2.4f));
    float neck = 0.55f + 0.75f * locks(point, 3) + 1.1f * throat + 1.1f * nape * ramp(1.6f, 3, point.y);
    neck *= ramp(-0.9f, 1.4f, point.y);
    return shade(Lerp(saddle, neck, mane));
}

static Color paintLeg(Vector3 point) {
    return ColorLerp(shade(0.45f * ramp(-1.8f, 0.2f, point.y)), PALE_TAN, ramp(-1.2f, -3.8f, point.y));
}

static Color paintTail(Vector3 point) {
    float above = ramp(-1, 0, point.y + 2.1f * sinf(ramp(0.8f, -5, point.z) * 2.4f));
    return shade(0.9f + 1.1f * fmaxf(above, ramp(-2.4f, -3.8f, point.z)));
}

static MeshData buildTail() { return hangingTail(1, 1.15f, paintTail); }

static CharacterShape buildShape() {
    DogBreed breed;
    breed.scale = 1.34f;
    breed.girth = 0.95f;
    breed.muzzle = 1.12f;
    breed.earHeight = 2.1f;
    breed.earWidth = 1.15f;
    breed.bodyFur = 0.95f;
    breed.feathers = 1.35f;
    breed.headFur = 1.35f;
    breed.ear = {40, 32, 32, 255};
    breed.earLining = {204, 154, 130, 255};
    breed.iris = {122, 72, 38, 255};
    breed.closedEye = {146, 98, 66, 255};
    breed.toes = {150, 98, 52, 255};
    breed.head = paintHead;
    breed.body = paintBody;
    breed.leg = paintLeg;
    breed.tail = buildTail;
    return dogShape(breed);
}

Character germanShepherd() {
    return {"german-shepherd", "Rex", "German Shepherd", {214, 144, 76, 255}, buildShape, animateFeline,
            150, 380, {0, 9.0f, 0.4f}};
}
