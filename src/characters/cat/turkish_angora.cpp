#include "characters/cat/breed.h"
#include "characters/furry.h"

const Color SNOW = {255, 253, 250, 255};
const Color GREY = {142, 148, 164, 255};
const Color ORANGE_COAT = {242, 160, 88, 255};

// How far a point is inside a patch with a ragged edge, from 0 to 1.
static float patch(Vector3 point, Vector3 centre, float radius) {
    float ragged = 0.18f * sinf(point.x * 3.1f + point.z * 4.3f) + 0.14f * sinf(point.y * 5.2f - point.z * 2.7f);
    return ramp(radius + 0.12f, radius - 0.12f, Vector3Distance(point, centre) + ragged);
}

static Color coat(float orange, float grey) {
    return ColorLerp(ColorLerp(SNOW, ORANGE_COAT, orange), GREY, grey);
}

// Orange over one eye and ear, grey over the other, with a white blaze between.
static Color paintHead(Vector3 point) {
    float mask = ramp(1.05f, 1.45f, point.y) * ramp(0.28f, 0.5f, fabsf(point.x) + 0.08f * sinf(point.y * 5));
    return point.x > 0 ? coat(mask, 0) : coat(0, mask);
}

static Color paintBody(Vector3 point) {
    float orange = fmaxf(patch(point, {1.5f, 3, -2.6f}, 2), patch(point, {-1.7f, 2.6f, 1.6f}, 1.6f));
    float grey = fmaxf(patch(point, {1.2f, 3.2f, 1.2f}, 1.7f), patch(point, {-1.6f, 2.8f, -2.2f}, 1.9f));
    return coat(orange, grey);
}

static Color paintLeg(Vector3) { return SNOW; }

static Color paintTail(Vector3 point) {
    float ragged = 0.2f * sinf(point.x * 6) + 0.2f * sinf(point.y * 5);
    return coat(ramp(-1.6f, -2, point.z + ragged), ramp(-3.7f, -4.1f, point.z + ragged));
}

static CharacterShape buildShape() {
    CatBreed breed;
    // Slender, with tall ears, silky hair and a plume of a tail.
    breed.width = 0.9f;
    breed.cheeks = 0.92f;
    breed.earHeight = 1.2f;
    breed.tail = 1.1f;
    breed.fur = 1.25f;
    breed.tailFur = 1.7f;
    // Two different eyes are common in this breed.
    breed.left = {{28, 98, 226, 255}, {112, 214, 255, 255}};
    breed.right = {{204, 112, 20, 255}, {255, 206, 88, 255}};
    breed.head = paintHead;
    breed.body = paintBody;
    breed.leg = paintLeg;
    breed.tailCoat = paintTail;
    return catShape(breed);
}

Character turkishAngora() {
    return {"turkish-angora", "Pamuk", "Turkish Angora", {255, 190, 110, 255}, buildShape, animateFeline,
            100, 320, {0.45f, 2.2f, 0.35f}, 14.6f};
}
