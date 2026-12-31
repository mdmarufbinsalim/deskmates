#include "characters/girl/look.h"

const Color TEAL = {28, 92, 112, 255};
const Color TEAL_FOLD = {18, 58, 88, 255};
const Color UNDER = {250, 246, 248, 255};
const Color OBI = {34, 48, 92, 255};
const Color CORD = {226, 66, 54, 255};
const Color GILT = {238, 194, 96, 255};

// Petals that fall over the cloth, more of them further down.
static Color cloth(Vector3 point, float around) {
    const Color petals[] = {{255, 150, 130, 255}, {255, 214, 204, 255}, {248, 196, 110, 255}};
    float x = around * 1.5f, y = point.y * 0.85f;
    int column = (int)floorf(x), row = (int)floorf(y);
    int number = abs(column * 11 + row * 17 + column * row * 5);
    float dx = x - column - 0.3f - 0.1f * (number % 4), dy = y - row - 0.3f - 0.12f * (number % 3);
    float turn = (float)number, c = cosf(turn), s = sinf(turn);
    Vector2 spot = {(dx * c - dy * s) / 0.3f, (dx * s + dy * c) / 0.16f};
    if (number % 3 != 0 && Vector2Length(spot) < 1) return petals[number % 3];
    return ColorLerp(TEAL, TEAL_FOLD, ramp(0, -7, point.y));
}

static Color paintTop(Vector3 point) {
    if (point.y > 4.8f) return Color{255, 226, 208, 255};
    if (point.y < 2.45f && point.y > 0.95f) return fabsf(point.y - 1.7f) < 0.14f ? CORD : OBI;
    if (point.y < 0.95f) return cloth(point, atan2f(point.x, point.z));
    if (point.z < 0) return point.y > 4.4f ? UNDER : cloth(point, atan2f(point.x, point.z));
    float side = fabsf(point.x), opening = (point.y - 3.7f) * 0.45f;
    if (side < opening) return Color{255, 226, 208, 255};
    float edge = point.y > 3.7f ? side - opening : fabsf(point.x + (3.7f - point.y) * 0.45f);
    if (edge < 0.17f) return UNDER;
    return edge < 0.38f ? TEAL_FOLD : cloth(point, atan2f(point.x, point.z));
}

static Color paintSleeve(Vector3 point) {
    return point.y < -4.55f ? CORD : cloth(point, atan2f(point.x, point.z) * 0.8f);
}

static Color paintSkirt(Vector3 point) {
    // The edge where it overlaps.
    if (point.y < -8.0f) return CORD;
    return cloth(point, atan2f(point.x, point.z) * 0.9f);
}

// Pinned up, with loose strands around the face.
static void addHair(Sculpture &hair) {
    addCap(hair);
    for (float side : {-1.0f, 1.0f}) {
        addLock(hair, {side * 0.15f, 3.9f, 0.7f}, {side * 0.85f, 3.05f, 1.22f}, {side * 1.45f, 1.9f, 0.85f}, 0.42f);
        addLock(hair, {side * 0.5f, 3.8f, 0.6f}, {side * 1.25f, 2.9f, 0.9f}, {side * 1.5f, 0.5f, 0.75f}, 0.36f);
        addLock(hair, {side * 1.4f, 2.4f, 0.2f}, {side * 1.6f, 1.2f, 0.3f}, {side * 1.5f, -0.4f, 0.55f}, 0.22f);
        addLock(hair, {side * 0.6f, 3.7f, -1.7f}, {side * 1.1f, 3.3f, -2.1f}, {side * 1.5f, 2.3f, -2.3f}, 0.28f);
    }
    addLock(hair, {0.1f, 3.8f, 0.8f}, {0.25f, 3.0f, 1.45f}, {0.55f, 2.05f, 1.6f}, 0.26f);
    hair.ellipsoid({0, 3.75f, -1.55f}, {1.05f, 0.95f, 0.9f}, 0.12f);
    hair.ellipsoid({0.35f, 4.2f, -1.5f}, {0.6f, 0.55f, 0.6f}, 0.05f);
}

static void addLongHair(Sculpture &hair) {
    for (float x : {-0.55f, 0.15f, 0.6f}) addLock(hair, {x * 0.8f, 0.7f, 0}, {x, 0, -0.1f}, {x * 1.5f, -1.5f, -0.15f}, 0.26f);
}

static void addFlower(MeshData &mesh, Vector3 centre, float size, Color petals, Color middle) {
    Sculpture flower, heart;
    for (int i = 0; i < 5; i++) {
        float turn = i * 2 * PI / 5;
        flower.ellipsoid({centre.x + sinf(turn) * size * 0.55f, centre.y + cosf(turn) * size * 0.55f, centre.z},
                         {size * 0.42f, size * 0.42f, size * 0.2f}, 0.02f);
    }
    heart.ellipsoid({centre.x, centre.y, centre.z + size * 0.15f}, {size * 0.24f, size * 0.24f, size * 0.2f}, 0);
    flower.addTo(mesh, 0.045f, [&](Vector3) { return petals; });
    heart.addTo(mesh, 0.04f, [&](Vector3) { return middle; });
}

static void addHairpin(MeshData &head) {
    addFlower(head, {-1.25f, 3.5f, 0.75f}, 0.55f, GILT, CORD);
    addFlower(head, {-1.62f, 2.85f, 0.65f}, 0.38f, {255, 168, 150, 255}, GILT);
    Sculpture tassel;
    tassel.limb({-1.78f, 2.5f, 0.7f}, {-1.85f, 1.5f, 0.75f}, 0.05f, 0.11f, 0);
    tassel.addTo(head, 0.045f, [](Vector3) { return CORD; });
}

static void addObi(MeshData &body) {
    addBow(body, {0, 1.9f, -1.0f}, 1.9f, CORD);
    addFlower(body, {0.3f, 1.7f, 0.95f}, 0.36f, {120, 150, 220, 255}, GILT);
    Sculpture cord;
    for (float x : {0.2f, 0.42f}) cord.limb({x, 1.5f, 0.98f}, {x * 1.3f, 0.3f, 1.25f}, 0.06f, 0.1f, 0);
    cord.addTo(body, 0.045f, [](Vector3) { return CORD; });
}

static CharacterShape buildShape() {
    GirlLook look;
    look.irisTop = {38, 70, 132, 255};
    look.irisBottom = {126, 194, 236, 255};
    look.hair = {58, 48, 54, 255};
    look.shine = {166, 132, 104, 255};
    look.gap = 0.1f;
    look.top = paintTop;
    look.sleeve = {0, 4.75f, 0.14f, 0.7f, paintSleeve};
    look.skirt = {0, 8.25f, 0.1f, 0.62f, paintSkirt};
    look.shoe = {250, 246, 248, 255};
    look.sole = {172, 112, 70, 255};
    look.addHair = addHair;
    look.addLongHair = addLongHair;
    look.addDetails = addObi;
    look.addToHead = addHairpin;
    return girlShape(look);
}

Character kimonoGirl() {
    return {"tsubaki", "Tsubaki", "Kimono", {70, 172, 190, 255}, buildShape, animateBiped, 80, 220, {0, 0, 0}};
}
