#include "characters/girl/look.h"

const Color SILK = {252, 250, 252, 255};
const Color SCARLET = {214, 40, 52, 255};
const Color SCARLET_FOLD = {158, 22, 42, 255};
const Color SASH = {52, 46, 58, 255};
const Color GILT = {246, 198, 84, 255};
const float SKIRT_END = 3.7f;

// Crossed over the chest, with red and white bands along the neck.
static Color paintTop(Vector3 point) {
    if (point.y < 1.35f) return pleat(point, 18) > 0.5f ? SCARLET_FOLD : SCARLET;
    if (point.y < 2.0f) return SASH;
    if (point.y > 4.75f) return Color{255, 226, 208, 255};
    if (point.z < 0) return point.y > 4.45f ? SCARLET : SILK;
    float side = fabsf(point.x), opening = (point.y - 3.25f) * 0.5f;
    if (side < opening) return Color{255, 226, 208, 255};
    // Below the neck only the upper side goes on, to the hip.
    float edge = point.y > 3.25f ? side - opening : fabsf(point.x + (3.25f - point.y) * 0.5f);
    if (edge < 0.13f) return SCARLET;
    return edge < 0.2f ? Color{206, 202, 216, 255} : SILK;
}

// Wide, with a red cord through the edge.
static Color paintSleeve(Vector3 point) {
    float around = atan2f(point.x, point.z) * 12 / (2 * PI);
    bool stitch = around - floorf(around) < 0.55f;
    if (stitch && (fabsf(point.y + 4.55f) < 0.1f || fabsf(point.y + 1.45f) < 0.08f)) return SCARLET;
    return SILK;
}

static Color paintSkirt(Vector3 point) {
    if (point.y < 0.28f - SKIRT_END) return pleat(point, 14) > 0.5f ? Color{214, 208, 222, 255} : SILK;
    float around = atan2f(point.x, point.z) * 13 / (2 * PI);
    if (fabsf(point.y + SKIRT_END - 0.62f) < 0.06f && around - floorf(around) < 0.6f) return SILK;
    return pleat(point, 10) > 0.5f ? SCARLET_FOLD : SCARLET;
}

static Color paintSocks(Vector3) { return {46, 40, 50, 255}; }

static void addHair(Sculpture &hair) {
    addCap(hair);
    addFringe(hair, 2.1f);
    for (float side : {-1.0f, 1.0f}) {
        addLock(hair, {side * 1.35f, 2.9f, 0.5f}, {side * 1.52f, 1.2f, 0.62f}, {side * 1.3f, -1.5f, 0.85f}, 0.32f);
        addLock(hair, {side * 1.45f, 2.6f, 0.1f}, {side * 1.7f, 0.9f, 0.1f}, {side * 1.75f, -0.8f, 0.3f}, 0.36f);
    }
}

// Down to the hips.
static void addLongHair(Sculpture &hair) {
    for (int i = 0; i < 5; i++) {
        float x = -1.2f + 0.6f * i;
        addLock(hair, {x * 0.9f, 1.6f, -0.1f}, {x * 1.15f, -2, -0.45f}, {x * 1.45f, -5.2f - (i % 2) * 0.7f, -0.5f}, 0.72f);
    }
}

static void addSash(MeshData &body) {
    addBow(body, {0, 1.68f, 1.0f}, 1.25f, SASH);
    // A plaited cord with a tassel.
    Sculpture cord;
    for (float side : {-1.0f, 1.0f})
        for (int i = 0; i < 4; i++)
            cord.ellipsoid({side * (0.62f - 0.17f * i), 3.42f - 0.12f * i, 1.02f + 0.03f * i}, {0.13f, 0.1f, 0.09f}, 0.02f);
    cord.ellipsoid({0, 2.95f, 1.14f}, {0.13f, 0.13f, 0.1f}, 0.02f);
    cord.limb({0, 2.8f, 1.12f}, {0, 2.3f, 1.08f}, 0.06f, 0.14f, 0.02f, 0.6f);
    cord.addTo(body, 0.045f, [](Vector3) { return GILT; });
}

static void addRibbons(MeshData &head) {
    for (float side : {-1.0f, 1.0f}) addBow(head, {side * 1.55f, 3.35f, 0.15f}, 0.95f, SCARLET);
}

static CharacterShape buildShape() {
    GirlLook look;
    look.irisTop = {112, 50, 36, 255};
    look.irisBottom = {250, 150, 84, 255};
    look.hair = {50, 44, 62, 255};
    look.shine = {138, 134, 176, 255};
    look.top = paintTop;
    look.hem = 0.7f;
    look.sleeve = {1.5f, 4.8f, 0.1f, 0.75f, paintSleeve};
    look.leg = {3.9f, 8.3f, 0.05f, 0.05f, paintSocks};
    look.skirt = {0, SKIRT_END, 0.12f, 0.85f, paintSkirt};
    look.shoe = {128, 78, 54, 255};
    look.sole = {82, 48, 38, 255};
    look.boot = 1.9f;
    look.addHair = addHair;
    look.addLongHair = addLongHair;
    look.addDetails = addSash;
    look.addToHead = addRibbons;
    return girlShape(look);
}

// Took over the id of the first girl.
Character shrineMaiden() {
    return {"girl", "Akari", "Shrine maiden", {240, 84, 92, 255}, buildShape, animateBiped, 90, 230, {0, 0, 0}};
}
