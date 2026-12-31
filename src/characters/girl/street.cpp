#include "characters/girl/look.h"

const Color JACKET = {54, 56, 68, 255};
const Color RIB = {38, 38, 48, 255};
const Color RED_SHELL = {226, 48, 44, 255};
const Color ZIP = {214, 200, 164, 255};

// Patches in all colours, each with a pale edge and some lettering.
static Color patches(Vector3 point, float around, float offset) {
    const Color colors[] = {{232, 70, 58, 255}, {240, 196, 84, 255}, {66, 164, 172, 255}, {238, 230, 212, 255},
                            {226, 110, 150, 255}, {70, 96, 168, 255}};
    float x = around * 1.25f + offset, y = point.y * 0.85f + offset * 0.4f;
    int column = (int)floorf(x), row = (int)floorf(y);
    int number = abs(column * 7 + row * 13 + column * row * 3);
    if (number % 5 < 2) return JACKET;
    float left = x - column, up = y - row;
    float width = 0.36f + 0.08f * (number % 2), height = 0.3f + 0.12f * (number % 3 == 0);
    float dx = fabsf(left - 0.5f), dy = fabsf(up - 0.5f);
    if (dx > width || dy > height) return JACKET;
    if (dx > width - 0.07f || dy > height - 0.07f) return {248, 240, 222, 255};
    bool letters = dx < width - 0.16f && dy < height - 0.14f && (sinf(left * 40 + number) > 0.35f || sinf(up * 34) > 0.75f);
    return letters ? RIB : colors[number % 6];
}

static Color paintTop(Vector3 point) {
    if (point.y > 5.05f) return Color{255, 226, 208, 255};
    if (point.y > 4.4f || point.y < -0.2f) return RIB;
    float side = fabsf(point.x);
    if (point.z > 0 && side < 0.05f) return ZIP;
    if (point.z > 0 && side < 0.13f) return RIB;
    if (point.z > 0 && side < 0.42f) return JACKET;
    return patches(point, atan2f(point.x, point.z) * 1.4f, 3.3f);
}

static Color paintSleeve(Vector3 point) {
    return point.y < -4.5f ? RIB : patches(point, atan2f(point.x, point.z) * 0.7f, 0.5f);
}

static Color paintTrousers(Vector3 point) {
    // A red stripe down the side.
    return fabsf(point.z) < 0.11f ? RED_SHELL : Color{44, 44, 54, 255};
}

// Short, and flicked out at the back.
static void addHair(Sculpture &hair) {
    addCap(hair);
    addFringe(hair, 2.02f);
    for (float side : {-1.0f, 1.0f}) {
        addLock(hair, {side * 1.3f, 2.9f, 0.6f}, {side * 1.5f, 1.6f, 0.75f}, {side * 1.12f, 0.2f, 1.0f}, 0.34f);
        addLock(hair, {side * 1.45f, 2.6f, 0}, {side * 1.6f, 1.3f, 0.2f}, {side * 1.4f, 0, 0.5f}, 0.42f);
        addLock(hair, {side * 1.3f, 2.4f, -0.8f}, {side * 1.45f, 1.1f, -0.8f}, {side * 1.75f, 0.1f, -1.05f}, 0.52f);
        addLock(hair, {side * 0.6f, 2.2f, -1.4f}, {side * 0.7f, 1.0f, -1.5f}, {side * 0.95f, 0.05f, -2.1f}, 0.55f);
    }
}

static void addLongHair(Sculpture &hair) {
    for (float x : {-0.5f, 0.0f, 0.5f}) addLock(hair, {x, 0.6f, 0}, {x, 0, -0.1f}, {x * 1.4f, -1, -0.1f}, 0.45f);
}

static void addHeadphones(MeshData &head) {
    Sculpture band, shells, cushions;
    for (int i = 0; i < 14; i++) {
        float from = (i / 14.0f - 0.5f) * 2.9f, to = ((i + 1) / 14.0f - 0.5f) * 2.9f;
        band.limb({sinf(from) * 1.95f, 2.25f + cosf(from) * 2.08f, -0.05f}, {sinf(to) * 1.95f, 2.25f + cosf(to) * 2.08f, -0.05f},
                  0.17f, 0.17f, 0.02f, 1.7f);
    }
    for (float side : {-1.0f, 1.0f}) {
        shells.ellipsoid({side * 2.12f, 1.75f, 0}, {0.3f, 0.78f, 0.78f}, 0);
        cushions.ellipsoid({side * 1.84f, 1.75f, 0}, {0.26f, 0.72f, 0.72f}, 0);
    }
    band.addTo(head, 0.06f, [](Vector3) { return RED_SHELL; });
    cushions.addTo(head, 0.07f, [](Vector3) { return RIB; });
    shells.addTo(head, 0.05f, [](Vector3 point) {
        float reach = Vector2Distance({point.y, point.z}, {1.75f, 0});
        if (reach < 0.2f) return RIB;
        return reach > 0.42f && reach < 0.5f ? Color{255, 170, 150, 255} : RED_SHELL;
    });
}

static CharacterShape buildShape() {
    GirlLook look;
    look.irisTop = {82, 34, 34, 255};
    look.irisBottom = {224, 108, 78, 255};
    look.hair = {44, 48, 62, 255};
    look.shine = {120, 150, 170, 255};
    look.gap = 0.2f;
    look.top = paintTop;
    look.sleeve = {0, 4.85f, 0.18f, 0.24f, paintSleeve};
    look.leg = {0, 8.1f, 0.05f, 0.14f, paintTrousers};
    look.shoe = {236, 62, 54, 255};
    look.sole = {250, 246, 240, 255};
    look.boot = 0.9f;
    look.addHair = addHair;
    look.addLongHair = addLongHair;
    look.addDetails = [](MeshData &body) {
        Sculpture collar;
        collar.limb({0, 4.55f, -0.08f}, {0, 4.95f, -0.08f}, 0.72f, 0.66f, 0);
        collar.floor = 4.3f;
        collar.addTo(body, 0.06f, [](Vector3 point) { return point.z > 0 && fabsf(point.x) < 0.05f ? ZIP : RIB; });
    };
    look.addToHead = addHeadphones;
    return girlShape(look);
}

Character streetGirl() {
    return {"rin", "Rin", "Street style", {236, 74, 66, 255}, buildShape, animateBiped, 95, 260, {0, 0, 0}};
}
