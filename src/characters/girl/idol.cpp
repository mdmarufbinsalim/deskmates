#include "characters/girl/look.h"

const Color PEARL = {255, 250, 252, 255};
const Color ROSE = {255, 142, 178, 255};
const Color ROSE_FOLD = {232, 100, 148, 255};
const Color MINT = {120, 220, 214, 255};
const Color GILT = {250, 206, 100, 255};
const float SKIRT_END = 3.7f;

// A white jacket with gold buttons and pink edges.
static Color paintTop(Vector3 point) {
    float side = fabsf(point.x);
    if (point.y > 4.75f) return Color{255, 226, 208, 255};
    if (point.y > 4.4f) return ROSE;
    if (point.y < 1.3f) return pleat(point, 14) > 0.5f ? ROSE_FOLD : ROSE;
    if (point.y < 1.62f) return GILT;
    if (point.z > 0) {
        for (float y : {2.1f, 2.75f, 3.4f})
            if (Vector2Distance({side, point.y}, {0.36f, y}) < 0.11f) return GILT;
        if (side < 0.05f || fabsf(side - 0.68f) < 0.06f) return ROSE;
    }
    return PEARL;
}

static Color paintSleeve(Vector3 point) {
    if (point.y < -4.2f) return ROSE;
    return point.y < -4.0f ? GILT : PEARL;
}

// Two layers with ruffles.
static Color paintSkirt(Vector3 point) {
    float wave = 0.07f * sinf(atan2f(point.x, point.z) * 12);
    if (point.y < 0.4f - SKIRT_END + wave) return PEARL;
    if (point.y < 0.55f - SKIRT_END + wave) return GILT;
    return pleat(point, 9) > 0.5f ? ROSE_FOLD : ROSE;
}

static Color paintSocks(Vector3 point) { return point.y > -5.1f ? ROSE : PEARL; }

// Two long tails that start high on the head.
static void addHair(Sculpture &hair) {
    addCap(hair);
    addFringe(hair, 2.1f);
    for (float side : {-1.0f, 1.0f}) {
        addLock(hair, {side * 1.3f, 2.9f, 0.6f}, {side * 1.5f, 1.6f, 0.75f}, {side * 1.32f, -0.2f, 0.95f}, 0.3f);
        hair.ellipsoid({side * 1.75f, 3.5f, -0.45f}, {0.5f, 0.5f, 0.5f}, 0.1f);
        addLock(hair, {side * 1.9f, 3.45f, -0.5f}, {side * 2.75f, 1.4f, -0.55f}, {side * 2.5f, -3.4f, -0.3f}, 0.68f);
        addLock(hair, {side * 1.9f, 3.45f, -0.6f}, {side * 2.95f, 1.0f, -0.85f}, {side * 3.3f, -2.4f, -0.7f}, 0.5f);
        addLock(hair, {side * 1.9f, 3.4f, -0.4f}, {side * 2.45f, 0.8f, -0.25f}, {side * 1.95f, -2.2f, 0.05f}, 0.44f);
    }
}

static void addLongHair(Sculpture &hair) {
    for (float x : {-0.7f, 0.0f, 0.7f}) addLock(hair, {x, 0.7f, 0}, {x, 0.1f, -0.1f}, {x * 1.2f, -0.8f, 0}, 0.4f);
}

static void addRibbon(MeshData &body) { addBow(body, {0, 4.1f, 0.92f}, 0.85f, MINT); }

static void addTies(MeshData &head) {
    for (float side : {-1.0f, 1.0f}) addBow(head, {side * 1.85f, 3.75f, 0.1f}, 0.85f, MINT);
    // A star in the hair.
    Sculpture star;
    for (int i = 0; i < 5; i++) {
        float turn = i * 2 * PI / 5;
        star.limb({0.95f, 3.05f, 1.62f}, {0.95f + sinf(turn) * 0.36f, 3.05f + cosf(turn) * 0.36f, 1.58f}, 0.16f, 0.03f, 0.03f);
    }
    star.addTo(head, 0.04f, [](Vector3) { return GILT; });
}

static CharacterShape buildShape() {
    GirlLook look;
    look.irisTop = {104, 62, 168, 255};
    look.irisBottom = {238, 150, 226, 255};
    look.hair = {196, 172, 232, 255};
    look.shine = {250, 240, 255, 255};
    look.top = paintTop;
    look.hem = 0.7f;
    look.sleeve = {0, 4.75f, 0.16f, 0.26f, paintSleeve};
    look.leg = {4.7f, 8.3f, 0.05f, 0.05f, paintSocks};
    look.skirt = {0, SKIRT_END, 0.14f, 1.0f, paintSkirt};
    look.shoe = {255, 236, 242, 255};
    look.sole = ROSE_FOLD;
    look.boot = 1.5f;
    look.addHair = addHair;
    look.addLongHair = addLongHair;
    look.addDetails = addRibbon;
    look.addToHead = addTies;
    return girlShape(look);
}

Character idol() {
    return {"yumi", "Yumi", "Pop idol", {206, 160, 255, 255}, buildShape, animateBiped, 95, 250, {0, 0, 0}};
}
