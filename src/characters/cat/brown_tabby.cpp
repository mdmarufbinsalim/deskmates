#include "characters/cat/breed.h"
#include "characters/furry.h"

const Color CREAM = {244, 230, 202, 255};
const Color SAND = {202, 179, 143, 255};
const Color UMBER = {150, 124, 93, 255};
const Color STRIPE = {66, 48, 37, 255};

// Uneven, from -1 to 1, so that no marking has a straight edge.
static float ragged(Vector3 point) {
    return 0.6f * sinf(point.x * 4.1f + point.y * 2.3f + point.z * 3.2f) +
           0.4f * sinf(point.y * 7.3f - point.z * 5.9f + point.x * 3.7f);
}

// Each hair has light and dark bands, which makes the coat look flecked.
static Color ticked(Color color, Vector3 point) {
    Vector3 bent = Vector3Add(point, Vector3Scale({sinf(point.y * 5.3f + point.z * 2.9f), sinf(point.z * 6.1f + point.x * 3.1f),
                                                   sinf(point.x * 5.7f + point.y * 4.3f)}, 0.22f));
    float fleck = sinf(bent.x * 17 + bent.y * 6) * sinf(bent.y * 9 - bent.z * 13) +
                  0.6f * sinf(bent.z * 25 + bent.x * 11 - bent.y * 8);
    fleck = Clamp(fleck, -1, 1);
    return fleck < 0 ? ColorLerp(color, STRIPE, -0.3f * fleck) : ColorLerp(color, CREAM, 0.28f * fleck);
}

// From 1 on the line to 0 beside it.
static float line(Vector2 point, Vector2 from, Vector2 to, float width) {
    Vector2 along = Vector2Subtract(to, from), offset = Vector2Subtract(point, from);
    float at = Clamp(Vector2DotProduct(offset, along) / Vector2LengthSqr(along), 0, 1);
    return ramp(width, width * 0.5f, Vector2Distance(offset, Vector2Scale(along, at)));
}

static Color paintHead(Vector3 point) {
    float side = fabsf(point.x);
    Color color = ticked(ColorLerp(SAND, UMBER, ramp(1.8f, 3.6f, point.y)), point);
    if (point.y > 3.7f && side > 1.1f) return ColorLerp(color, STRIPE, 0.5f * ramp(4.2f, 5.6f, point.y));

    Vector2 front = {side, point.y};
    float face = ramp(0.2f, 1.2f, point.z);
    float eye = Vector2Distance(Vector2Divide(front, {1, 1.05f}), {1.22f, 1.46f});
    float pale = fmaxf(ramp(1.3f, 0.95f, eye), ramp(0.75f, 0.4f, point.y) * ramp(1.7f, 1.2f, side));
    color = ColorLerp(color, CREAM, 0.9f * pale * face);
    float bridge = ramp(0.5f, 0.3f, side) * ramp(0.8f, 1, point.y) * ramp(2.3f, 1.7f, point.y);
    color = ColorLerp(color, {196, 146, 98, 255}, 0.8f * bridge * face);

    // The M on the forehead runs back over the crown.
    float wave = 0.06f * sinf(point.y * 6 + point.z * 3);
    float crown = ramp(2.35f, 2.7f, point.y);
    float dark = crown * fmaxf(ramp(0.13f, 0.06f, fabsf(side - 0.2f - wave)),
                               ramp(0.15f, 0.07f, fabsf(side - 0.62f - wave)));
    dark = fmaxf(dark, face * line(front, {0.95f, 2.5f}, {1.2f, 3.4f}, 0.17f));
    // From the eyes: down to the nose, and back over the cheeks.
    dark = fmaxf(dark, face * line(front, {0.52f, 1.12f}, {0.42f, 0.86f}, 0.13f));
    dark = fmaxf(dark, line(front, {2.02f, 1.6f}, {2.9f, 1.2f}, 0.2f));
    dark = fmaxf(dark, line(front, {1.85f, 0.75f}, {2.9f, 0.35f}, 0.18f));
    if (point.z > 2)
        for (Vector2 spot : {Vector2{0.72f, 0.56f}, Vector2{0.92f, 0.44f}, Vector2{0.74f, 0.34f}})
            dark = fmaxf(dark, 0.7f * ramp(0.1f, 0.05f, Vector2Distance(front, spot)));
    if (point.z > 2.4f && point.y < 1.12f && point.y > 0.6f && side < (point.y - 0.46f) * 0.95f) dark = 0.9f;
    return ColorLerp(color, STRIPE, 0.88f * dark);
}

static Color paintBody(Vector3 point) {
    float side = fabsf(point.x), rough = ragged(point);
    Color color = ticked(ColorLerp(SAND, UMBER, ramp(1, 3.4f, point.y + 0.3f * rough)), point);
    float chest = ramp(2.4f, 3.8f, point.z) * ramp(1.9f, 0.8f, side);
    color = ColorLerp(color, CREAM, 0.75f * fmaxf(chest, ramp(0.6f, -0.5f, point.y)));

    // Narrow stripes down the flanks that break up into spots, and a dark back.
    float stripes = ramp(0.45f, 0.85f, sinf(point.z * 4.6f + 0.5f * point.y + 0.7f * rough));
    float broken = ramp(-0.5f, 0.3f, sinf(point.y * 3.4f + point.z * 2.1f + (point.x > 0 ? 0 : 2)));
    float flank = 0.55f * stripes * broken * ramp(0.2f, 1.2f, point.y) * ramp(3, 2, point.z);
    float back = 0.8f * ramp(0.75f, 0.3f, side + 0.15f * rough) * ramp(2.6f, 3.2f, point.y) * ramp(3.6f, 2.4f, point.z);

    // Necklaces, across the axis of the neck.
    float up = (point.y - 2.7f) * 0.84f + (point.z - 2.7f) * 0.54f;
    float drop = 0.35f * ramp(1.4f, 0, side);
    float necklace = 0;
    for (float height : {0.15f, 1.1f})
        necklace = fmaxf(necklace, ramp(0.24f, 0.1f, fabsf(up - height + drop + 0.08f * rough)));
    necklace *= 0.85f * ramp(2.4f, 3.2f, point.z);
    return ColorLerp(color, STRIPE, fmaxf(fmaxf(flank, back), necklace));
}

static Color paintLeg(Vector3 point) {
    Color plain = ColorLerp(CREAM, SAND, ramp(-5.4f, -3.4f, point.y));
    Color color = ColorLerp(plain, ticked(plain, point), ramp(-4, -3.4f, point.y));
    // Strongest on the front, and thinner towards the paw.
    float bands = ramp(0.3f, 0.85f, sinf(point.y * 6.2f + 1.1f * ragged(Vector3Scale(point, 0.7f))));
    float strength = ramp(-4, -2.2f, point.y) * (0.65f + 0.35f * ramp(-0.6f, 0.4f, point.z));
    return ColorLerp(color, STRIPE, 0.82f * bands * strength);
}

static Color paintTail(Vector3 point) {
    Color color = ticked(ColorLerp(SAND, UMBER, ramp(-0.8f, 0.6f, point.y)), point);
    float rings = ramp(0, 0.6f, sinf(point.z * 5.2f + 0.3f * ragged(point)));
    return ColorLerp(color, STRIPE, fmaxf(0.8f * rings, 0.95f * ramp(-4.3f, -4.8f, point.z)));
}

static CharacterShape buildShape() {
    CatBreed breed;
    // Slim and short-haired, with a narrow face under large ears.
    breed.width = 0.88f;
    breed.cheeks = 0.86f;
    breed.earHeight = 1.3f;
    breed.earWidth = 1.2f;
    breed.tail = 0.68f;
    breed.fur = 0.42f;
    breed.tailFur = 0.35f;
    breed.pupil = 1.3f;
    breed.earHair = 0.75f;
    breed.detail = 0.55f;
    breed.left = breed.right = {{88, 94, 44, 255}, {196, 188, 104, 255}};
    breed.ear = {226, 160, 146, 255};
    breed.nose = {196, 116, 102, 255};
    breed.toes = {120, 92, 66, 255};
    breed.whisker = {255, 253, 246, 255};
    breed.eyeLine = {48, 34, 28, 255};
    breed.pupilColor = {20, 20, 24, 255};
    breed.head = paintHead;
    breed.body = paintBody;
    breed.leg = paintLeg;
    breed.tailCoat = paintTail;
    return catShape(breed);
}

Character brownTabby() {
    return {"brown-tabby", "Laddu", "Brown tabby", {226, 178, 104, 255}, buildShape, animateFeline,
            100, 320, {0.4f, 2.0f, 0.3f}, 14.6f};
}
