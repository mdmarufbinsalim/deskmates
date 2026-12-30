#include "characters/dog/breed.h"
#include "characters/furry.h"

const Color BLACK_COAT = {62, 56, 62, 255};
const Color RUST = {178, 104, 58, 255};

// Rust on the muzzle and in a spot above each eye.
static Color paintHead(Vector3 point) {
    float side = fabsf(point.x);
    float muzzle = ramp(1.5f, 2, point.z) * ramp(1.3f, 1.05f, point.y);
    float cheek = ramp(0.9f, 0.6f, point.y) * ramp(0.2f, 0.7f, point.z);
    float spot = point.z > 0.6f ? ramp(0.32f, 0.2f, Vector2Distance({side, point.y}, {0.68f, 2.78f})) : 0;
    return ColorLerp(BLACK_COAT, RUST, fmaxf(spot, fmaxf(muzzle, cheek)));
}

// Two patches on the chest.
static Color paintBody(Vector3 point) {
    float patch = ramp(0.85f, 0.6f, Vector2Distance({fabsf(point.x), point.y * 0.8f}, {0.85f, 1.5f}));
    return ColorLerp(BLACK_COAT, RUST, patch * ramp(2.6f, 3.2f, point.z));
}

static Color paintLeg(Vector3 point) { return ColorLerp(BLACK_COAT, RUST, ramp(-2.4f, -2.8f, point.y)); }

static Color paintTail(Vector3) { return BLACK_COAT; }
static MeshData buildTail() { return hangingTail(0.42f, 0.16f, paintTail); }

static CharacterShape buildShape() {
    DogBreed breed;
    breed.scale = 1.36f;
    breed.girth = 0.84f;
    breed.legs = 0.9f;
    breed.muzzle = 1.2f;
    breed.earHeight = 2.3f;
    breed.earWidth = 0.85f;
    // Short and sleek.
    breed.headFur = 0.22f;
    breed.bodyFur = 0.3f;
    breed.feathers = 0;
    breed.ear = BLACK_COAT;
    breed.earLining = {168, 122, 108, 255};
    breed.iris = {150, 86, 36, 255};
    breed.toes = {128, 72, 40, 255};
    breed.head = paintHead;
    breed.body = paintBody;
    breed.leg = paintLeg;
    breed.tail = buildTail;
    return dogShape(breed);
}

Character doberman() {
    return {"doberman", "Duke", "Doberman", {206, 120, 70, 255}, buildShape, animateFeline,
            150, 420, {0.2f, 10.0f, 0.4f}};
}
