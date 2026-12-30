#include "characters/dog/breed.h"
#include "characters/furry.h"

const Color TAN = {214, 158, 98, 255};
const Color PALE = {238, 204, 156, 255};
const Color BLACK_COAT = {58, 49, 48, 255};

// A dark muzzle and forehead.
static Color paintHead(Vector3 point) {
    float mask = 0.82f * ramp(1.7f, 3.3f, point.z);
    float crown = 0.7f * ramp(2.7f, 3.5f, point.y) + 0.5f * ramp(0, -1, point.z);
    Color coat = ColorLerp(TAN, PALE, ramp(1.4f, 0.4f, point.y));
    return ColorLerp(coat, BLACK_COAT, Clamp(fmaxf(mask, crown), 0, 1));
}

// A black saddle.
static Color paintBody(Vector3 point) {
    float ragged = 0.2f * sinf(point.z * 4) + 0.12f * sinf(point.z * 9 + point.x * 3);
    float saddle = ramp(1.5f, 2.2f, point.y + ragged) * ramp(4.6f, 3.4f, point.z - point.y * 0.12f);
    Color coat = ColorLerp(TAN, PALE, fmaxf(ramp(0.8f, -0.2f, point.y), 0.7f * ramp(3.4f, 4.2f, point.z)));
    return ColorLerp(coat, BLACK_COAT, saddle);
}

static Color paintLeg(Vector3 point) { return ColorLerp(TAN, PALE, 0.6f * ramp(-2, -4.2f, point.y)); }

static Color paintTail(Vector3 point) {
    float dark = fmaxf(ramp(-0.3f, 0.4f, point.y + 2.1f * sinf(ramp(0.8f, -5, point.z) * 2.4f)),
                       ramp(-3.8f, -4.8f, point.z));
    return ColorLerp(TAN, BLACK_COAT, dark);
}

static MeshData buildTail() { return hangingTail(1, 0.95f, paintTail); }

static CharacterShape buildShape() {
    DogBreed breed;
    breed.scale = 1.34f;
    breed.girth = 0.95f;
    breed.muzzle = 1.12f;
    breed.earHeight = 2.1f;
    breed.earWidth = 1.15f;
    breed.bodyFur = 0.85f;
    breed.feathers = 0.75f;
    breed.ear = {82, 65, 56, 255};
    breed.earLining = {214, 176, 146, 255};
    breed.iris = {142, 84, 36, 255};
    breed.toes = {150, 104, 62, 255};
    breed.head = paintHead;
    breed.body = paintBody;
    breed.leg = paintLeg;
    breed.tail = buildTail;
    return dogShape(breed);
}

Character germanShepherd() {
    return {"german-shepherd", "Rex", "German Shepherd", {214, 150, 84, 255}, buildShape, animateFeline,
            150, 380, {0, 9.0f, 0.4f}};
}
