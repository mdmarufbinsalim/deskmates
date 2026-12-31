#include "characters/girl/look.h"

const Color NAVY = {46, 62, 106, 255};
const Color NAVY_FOLD = {28, 38, 74, 255};
const Color SCARF = {226, 58, 62, 255};
const float SKIRT_END = 3.75f;

// A wide collar with white lines around it.
static Color paintTop(Vector3 point) {
    float side = fabsf(point.x);
    if (point.y > 4.75f) return Color{255, 226, 208, 255};
    float opening = (point.y - 3.5f) * 0.55f;
    if (point.z > 0 && side < opening) return Color{255, 226, 208, 255};
    // Pointed at the front, square at the back.
    float inside = point.z > 0 ? (point.y - 3.0f) * 0.95f - side : fminf(point.y - 3.1f, 1.15f - side);
    if (inside > 0) return (inside > 0.1f && inside < 0.18f) || (inside > 0.26f && inside < 0.34f) ? WHITE : NAVY_FOLD;
    if (point.y < -0.42f) return NAVY_FOLD;
    return NAVY;
}

static Color paintSleeve(Vector3 point) {
    if (fabsf(point.y + 4.45f) < 0.05f || fabsf(point.y + 4.65f) < 0.05f) return WHITE;
    return point.y < -4.25f ? NAVY_FOLD : NAVY;
}

static Color paintSkirt(Vector3 point) { return pleat(point, 12) > 0.5f ? NAVY_FOLD : NAVY; }

static Color paintSocks(Vector3) { return {38, 40, 56, 255}; }

static void addHair(Sculpture &hair) {
    addCap(hair);
    addFringe(hair, 2.15f);
    for (float side : {-1.0f, 1.0f}) {
        addLock(hair, {side * 1.35f, 2.9f, 0.5f}, {side * 1.55f, 1.1f, 0.6f}, {side * 1.75f, -2.2f, 0.7f}, 0.36f);
        addLock(hair, {side * 1.2f, 3.0f, 0.8f}, {side * 1.42f, 1.8f, 0.9f}, {side * 1.25f, 0.4f, 1.05f}, 0.24f);
    }
}

// Blown slightly to one side.
static void addLongHair(Sculpture &hair) {
    for (int i = 0; i < 5; i++) {
        float x = -1.15f + 0.575f * i;
        addLock(hair, {x * 0.9f, 1.6f, -0.1f}, {x * 1.15f, -1.4f, -0.4f}, {x * 1.3f + 0.6f, -3.7f - (i % 2) * 0.6f, -0.6f}, 0.7f);
    }
}

static void addScarf(MeshData &body) { addBow(body, {0, 3.2f, 1.08f}, 1.0f, SCARF); }

static void addClip(MeshData &head) {
    Sculpture clip;
    for (float up : {0.0f, 0.22f}) clip.limb({1.2f, 2.72f + up, 1.42f}, {1.62f, 2.6f + up, 1.0f}, 0.07f, 0.07f, 0);
    clip.addTo(head, 0.045f, [](Vector3) { return SCARF; });
}

static CharacterShape buildShape() {
    GirlLook look;
    look.irisTop = {104, 58, 36, 255};
    look.irisBottom = {240, 176, 98, 255};
    look.hair = {112, 72, 58, 255};
    look.shine = {216, 168, 132, 255};
    look.gap = 0.12f;
    look.top = paintTop;
    look.sleeve = {0, 4.85f, 0.12f, 0.2f, paintSleeve};
    look.boot = 0.75f;
    look.leg = {4.6f, 8.4f, 0.05f, 0.05f, paintSocks};
    look.skirt = {0, SKIRT_END, 0.12f, 0.8f, paintSkirt};
    look.shoe = {112, 62, 46, 255};
    look.sole = {64, 38, 34, 255};
    look.addHair = addHair;
    look.addLongHair = addLongHair;
    look.addDetails = addScarf;
    look.addToHead = addClip;
    return girlShape(look);
}

Character sailorGirl() {
    return {"hinata", "Hinata", "Sailor uniform", {120, 146, 226, 255}, buildShape, animateBiped, 90, 240, {0, 0, 0}};
}
