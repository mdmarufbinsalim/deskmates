#include "characters/dog/breed.h"
#include "characters/furry.h"

const Color RUST = {170, 102, 58, 255};
const Color LIGHT_RUST = {198, 138, 88, 255};
const Color BLACK_COAT = {48, 41, 42, 255};

// A black face between red cheeks.
static Color paintHead(Vector3 point) {
    float side = fabsf(point.x);
    float ragged = 0.1f * sinf(point.y * 7) + 0.08f * sinf(point.x * 9);
    float mask = ramp(0.1f, 1.2f, point.z - 1.0f * fmaxf(side - 0.8f, 0) + ragged);
    float crown = ramp(2.2f, 3.1f, point.y + ragged) * ramp(2, 1.1f, side);
    return ColorLerp(RUST, BLACK_COAT, fmaxf(mask, crown));
}

// A black saddle that leaves the haunches and shoulders red, and dark hair down the chest.
static Color paintBody(Vector3 point) {
    float side = fabsf(point.x);
    float ragged = 0.2f * sinf(point.z * 4) + 0.12f * sinf(point.z * 9 + point.x * 3);
    float edge = 1.7f + 0.9f * ramp(-1.8f, -3.8f, point.z) + 0.6f * ramp(1.2f, 2.8f, point.z);
    float saddle = ramp(edge, edge + 0.6f, point.y + ragged) * ramp(3.9f, 2.9f, point.z - fmaxf(point.y - 3, 0) * 0.55f);
    float bib = 0.85f * ramp(1.7f, 0.3f, side + 0.2f * sinf(point.y * 5 + point.x * 4)) * ramp(2.9f, 4.1f, point.z) *
                ramp(-0.6f, 1.6f, point.y);
    Color coat = ColorLerp(RUST, LIGHT_RUST, 0.6f * ramp(0.8f, -0.2f, point.y));
    return ColorLerp(coat, BLACK_COAT, fmaxf(saddle, bib));
}

static Color paintLeg(Vector3 point) { return ColorLerp(RUST, LIGHT_RUST, 0.8f * ramp(-1.8f, -4, point.y)); }

static Color paintTail(Vector3 point) {
    float above = ramp(-0.8f, -0.1f, point.y + 2.1f * sinf(ramp(0.8f, -5, point.z) * 2.4f));
    return ColorLerp(RUST, BLACK_COAT, fmaxf(above, ramp(-2.6f, -3.8f, point.z)));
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
    breed.feathers = 1.1f;
    breed.ear = {58, 46, 44, 255};
    breed.earLining = {196, 132, 96, 255};
    breed.iris = {160, 94, 40, 255};
    breed.closedEye = {146, 98, 66, 255};
    breed.toes = {138, 80, 40, 255};
    breed.head = paintHead;
    breed.body = paintBody;
    breed.leg = paintLeg;
    breed.tail = buildTail;
    return dogShape(breed);
}

Character germanShepherd() {
    return {"german-shepherd", "Rex", "German Shepherd", {214, 128, 64, 255}, buildShape, animateFeline,
            150, 380, {0, 9.0f, 0.4f}};
}
