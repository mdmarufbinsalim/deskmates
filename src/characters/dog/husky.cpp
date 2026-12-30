#include "characters/dog/breed.h"
#include "characters/furry.h"

const Color GREY = {112, 118, 134, 255};
const Color SNOW = {252, 251, 250, 255};

// A white face below a grey cap, which comes down between the eyes.
static Color paintHead(Vector3 point) {
    float side = fabsf(point.x), fromBrow = (side - 0.85f) / 0.42f;
    float edge = 2.05f + 0.85f * expf(-fromBrow * fromBrow);
    float cap = ramp(edge - 0.1f, edge + 0.1f, point.y);
    float stripe = ramp(0.2f, 0.1f, side) * ramp(1.35f, 1.6f, point.y);
    float back = fmaxf(ramp(1.6f, 1.85f, side) * ramp(0.8f, 1.2f, point.y), ramp(0.1f, -0.5f, point.z));
    return ColorLerp(SNOW, GREY, fmaxf(cap, fmaxf(stripe, back)));
}

static Color paintBody(Vector3 point) {
    float ragged = 0.18f * sinf(point.z * 4) + 0.1f * sinf(point.z * 10);
    float back = ramp(1.6f, 2.1f, point.y + ragged) * ramp(4.6f, 3.8f, point.z - point.y * 0.1f);
    return ColorLerp(SNOW, GREY, back);
}

static Color paintLeg(Vector3 point) { return ColorLerp(SNOW, GREY, 0.8f * ramp(-1.3f, -0.4f, point.y)); }

// Grey on the outside of the ring, white inside and at the tip.
static Color paintTail(Vector3 point) {
    float out = Vector2Length({point.z - 0.4f, point.y - 1.75f});
    float tip = ramp(-0.6f, 0.2f, point.z) * ramp(1.6f, 2.4f, point.y);
    return ColorLerp(SNOW, GREY, ramp(1.5f, 1.9f, out) * (1 - tip));
}

static MeshData buildTail() { return curledTail(1, 0.9f, paintTail); }

static CharacterShape buildShape() {
    DogBreed breed;
    breed.earHeight = 1.7f;
    breed.earWidth = 1.05f;
    breed.headFur = 1.1f;
    breed.bodyFur = 1.2f;
    breed.ear = GREY;
    breed.earLining = {244, 226, 220, 255};
    breed.iris = {96, 190, 255, 255};
    breed.toes = {196, 196, 204, 255};
    breed.head = paintHead;
    breed.body = paintBody;
    breed.leg = paintLeg;
    breed.tail = buildTail;
    return dogShape(breed);
}

Character husky() {
    return {"husky", "Storm", "Siberian husky", {118, 176, 236, 255}, buildShape, animateFeline,
            150, 400, {0.1f, 9.0f, 0.3f}};
}
