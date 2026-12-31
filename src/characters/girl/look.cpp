#include "characters/girl/look.h"
#include "raymath.h"

const float LEG_LENGTH = 8.8f;
const Rig RIG = {LEG_LENGTH, 1.25f, {0, 5.35f, -0.05f}, {0, 6.2f, -0.95f},
                 {{1.5f, 4.05f, -0.05f}, {-1.5f, 4.05f, -0.05f}, {0.7f, 0, 0}, {-0.7f, 0, 0}},
                 2.9f, {}, 2.75f, 4.3f};

const Color INK = {52, 32, 42, 255};
const Color BLUSH = {255, 158, 150, 255};

static Color mix(Color from, Color to, float amount) { return ColorLerp(from, to, Clamp(amount, 0, 1)); }

static Color darker(Color color, float amount) {
    Color dark = {(unsigned char)(color.r * 0.5f), (unsigned char)(color.g * 0.4f), (unsigned char)(color.b * 0.5f), 255};
    return mix(color, dark, amount);
}

float pleat(Vector3 point, float count) {
    float turn = atan2f(point.x, point.z) * count / (2 * PI);
    return ramp(0.72f, 0.9f, turn - floorf(turn));
}

void addCap(Sculpture &hair) { hair.ellipsoid({0, 2.4f, -0.32f}, {1.72f, 1.72f, 1.74f}, 0); }

void addLock(Sculpture &hair, Vector3 root, Vector3 middle, Vector3 tip, float thickness) {
    hair.limb(root, middle, thickness * 0.8f, thickness, 0.12f);
    hair.limb(middle, tip, thickness, 0.03f, 0.05f);
}

void addFringe(Sculpture &hair, float height) {
    const float places[] = {-1.2f, -0.78f, -0.36f, 0.08f, 0.5f, 0.9f, 1.26f};
    for (int i = 0; i < 7; i++) {
        float x = places[i], front = sqrtf(fmaxf(2.7f - x * x, 0));
        float tip = height + (i % 2 ? 0.22f : 0) - 0.35f * fmaxf(fabsf(x) - 0.8f, 0);
        addLock(hair, {x * 0.55f, 3.42f, 0.75f}, {x * 0.95f, 3.0f, front - 0.12f}, {x * 1.02f + 0.1f, tip, front + 0.02f}, 0.36f);
    }
}

void addBow(MeshData &mesh, Vector3 centre, float size, Color color) {
    Sculpture bow;
    for (float side : {-1.0f, 1.0f}) {
        auto at = [&](float x, float y, float z) { return Vector3Add(centre, Vector3Scale({side * x, y, z}, size)); };
        bow.limb(at(0.12f, 0, 0), at(0.75f, 0.2f, 0), 0.1f * size, 0.3f * size, 0.05f, 0.5f);
        bow.limb(at(0.08f, -0.1f, 0), at(0.4f, -0.95f, 0.05f), 0.1f * size, 0.17f * size, 0.05f, 0.4f);
    }
    bow.ellipsoid(centre, {0.18f * size, 0.18f * size, 0.17f * size}, 0.02f);
    bow.addTo(mesh, 0.05f, [&](Vector3) { return color; });
}

// Tall and round, with heavy lashes. `x` grows outwards, `glint` always to the right.
static Color paintEye(const GirlLook &look, float x, float y, float glint, Color skin) {
    const float width = 0.48f, tall = 0.6f;
    float along = x / width, open = 1 - along * along;
    y -= 0.05f * along;
    float upper = open > 0 ? tall * powf(open, 0.42f) : 0, lower = open > 0 ? -tall * 0.86f * powf(open, 0.55f) : 0;
    // Thicker towards the outer corner, where they flick up.
    float lash = 0.075f + 0.035f * along;
    bool flick = along > 0.75f && along < 1.4f && fabsf(y - 0.12f - (along - 0.8f) * 0.3f) < 0.13f * (1.42f - along);
    if (flick || (open > 0 && y > upper - lash && y < upper + 0.05f)) return INK;
    if (open <= 0 || y > upper) {
        bool crease = open > 0.25f && fabsf(y - upper - 0.14f) < 0.02f;
        return crease ? darker(skin, 0.45f) : skin;
    }
    if (y < lower) return lower - y < 0.035f && along > -0.2f ? darker(skin, 0.75f) : skin;

    if (Vector2Distance({glint, y * 0.85f}, {0.12f, 0.22f}) < 0.13f || Vector2Distance({glint, y}, {-0.14f, -0.27f}) < 0.07f)
        return WHITE;
    float reach = sqrtf(x * x / 0.125f + (y - 0.02f) * (y - 0.02f) / 0.26f);
    if (reach > 1) return mix({255, 253, 252, 255}, {206, 196, 216, 255}, ramp(0.12f, 0.3f, y));
    if (reach > 0.88f) return darker(look.irisTop, 0.9f);
    if (sqrtf(x * x / 0.026f + (y - 0.03f) * (y - 0.03f) / 0.07f) < 1) return darker(look.irisTop, 1);
    return mix(look.irisBottom, look.irisTop, ramp(-0.34f, 0.2f, y));
}

static Color paintFace(const GirlLook &look, Vector3 point, bool eyesClosed) {
    float side = fabsf(point.x);
    Color skin = look.skin;
    if (point.z < 0.35f) return skin;
    float blush = 0.5f * ramp(0.42f, 0.12f, Vector2Distance({side, point.y * 1.6f}, {0.86f, 0.86f * 1.6f}));
    skin = mix(skin, BLUSH, blush);
    if (point.z > 1.2f && Vector2Distance({side * 0.7f, point.y}, {0, 0.96f}) < 0.045f) return darker(skin, 0.4f);

    // A small open smile.
    if (point.z > 0.8f && side < 0.27f) {
        float x = side / 0.24f, line = 0.57f + 0.06f * x * x;
        if (fabsf(point.y - line) < 0.026f) return {150, 62, 66, 255};
        if (x < 0.62f && point.y < line && point.y > line - 0.13f * (1 - x * x * 2.2f)) return {236, 112, 112, 255};
    }
    // Thin brows that show through the fringe.
    float along = (side - 0.3f) / 0.62f;
    if (along > 0 && along < 1 && fabsf(point.y - 2.38f - 0.09f * sinf(along * 2.4f)) < 0.032f) return darker(look.hair, 0.4f);

    const Vector2 eye = {0.7f, 1.5f};
    float x = side - eye.x, y = point.y - eye.y;
    if (fabsf(x) > 0.7f || fabsf(y) > 0.85f) return skin;
    if (eyesClosed) {
        float curve = -0.2f + 1.1f * x * x;
        bool lash = fabsf(x) < 0.45f && fabsf(y - curve) < 0.055f;
        return lash ? INK : skin;
    }
    // Light comes from one side, so this isn't mirrored.
    return paintEye(look, x, y, point.x < 0 ? -x : x, skin);
}

// Flat, with darker strands towards the ends and a zigzag of light around the head.
static Color paintHair(const GirlLook &look, Vector3 point) {
    float around = atan2f(point.x, point.z + 0.3f) + 0.1f * point.x;
    float strand = ramp(0.55f, 0.9f, sinf(around * 19 + sinf(point.y * 0.9f)));
    Color color = darker(look.hair, 0.4f * strand * ramp(3.2f, 1.6f, point.y));
    float edge = 0.16f * asinf(sinf(around * 13)) / 1.57f;
    float band = fabsf(point.y - 3.18f - edge);
    return mix(color, look.shine, ramp(0.2f, 0.14f, band) * ramp(-0.9f, -0.2f, cosf(around)));
}

static MeshData buildHead(const GirlLook &look, bool eyesClosed) {
    Sculpture head;
    head.ellipsoid({0, 2.3f, -0.2f}, {1.5f, 1.5f, 1.55f}, 0);
    head.ellipsoid({0, 1.45f, 0.25f}, {1.3f, 1.15f, 1.15f}, 0.5f);
    head.ellipsoid({0, 0.45f, 0.75f}, {0.34f, 0.32f, 0.42f}, 0.8f);
    head.ellipsoid({0, 1.0f, 1.32f}, {0.07f, 0.1f, 0.16f}, 0.14f);
    for (float side : {-1.0f, 1.0f}) head.ellipsoid({side * 1.5f, 1.5f, -0.2f}, {0.14f, 0.38f, 0.26f}, 0.08f);
    head.limb({0, -0.9f, -0.15f}, {0, 0.9f, -0.15f}, 0.46f, 0.5f, 0.2f);

    MeshData mesh;
    head.addTo(mesh, 0.045f, [&](Vector3 point) { return paintFace(look, point, eyesClosed); });
    Sculpture hair;
    look.addHair(hair);
    hair.addTo(mesh, 0.065f, [&](Vector3 point) { return paintHair(look, point); });
    if (look.addToHead) look.addToHead(mesh);
    return mesh;
}

static MeshData buildLongHair(const GirlLook &look) {
    Sculpture hair;
    look.addLongHair(hair);
    MeshData mesh;
    hair.addTo(mesh, 0.08f, [&](Vector3 point) { return paintHair(look, point); });
    return mesh;
}

static MeshData buildBody(const GirlLook &look) {
    const float gap = look.gap;
    Sculpture body;
    body.ellipsoid({0, 0.15f, -0.08f}, {1.38f + gap, 1.1f, 0.95f + gap}, 0);
    body.ellipsoid({0, 1.7f, 0}, {0.95f + gap, 1.3f, 0.7f + gap}, 0.7f);
    body.ellipsoid({0, 3.1f, 0}, {1.18f + gap, 1.35f, 0.8f + gap}, 0.7f);
    body.ellipsoid({0, 3.15f, 0.34f}, {0.98f + gap, 0.7f, 0.6f + gap}, 0.5f);
    for (float side : {-1.0f, 1.0f})
        body.limb({0, 4.35f, -0.1f}, {side * 1.22f, 3.98f, -0.08f}, 0.4f + gap, 0.38f + gap, 0.5f);
    body.limb({0, 4.5f, -0.12f}, {0, 5.8f, -0.12f}, 0.5f, 0.45f, 0.4f);
    MeshData mesh;
    body.addTo(mesh, 0.06f, look.top);
    Sculpture hem;
    hem.floor = -look.hem;
    hem.limb({0, 0.25f, -0.03f}, {0, -look.hem, -0.03f}, 1.53f + gap * 0.6f, 1.6f + gap * 0.6f, 0, 0.75f);
    hem.addTo(mesh, 0.06f, look.top);
    if (look.addDetails) look.addDetails(mesh);
    return mesh;
}

// The thickness of a limb at three places: its top, its joint and its end.
struct Limb {
    float joint, length;
    float top, middle, end;

    float at(float down) const {
        return down < joint ? Lerp(top, middle, down / joint) : Lerp(middle, end, fminf((down - joint) / (length - joint), 1));
    }
};
const Limb ARM = {2.75f, 4.9f, 0.4f, 0.3f, 0.19f};
const Limb LEG = {4.3f, 8.1f, 0.78f, 0.44f, 0.25f};

// Around the limb, straight at the end.
static void addGarment(MeshData &mesh, const Garment &garment, const Limb &limb, float calf) {
    if (garment.end == 0) return;
    Sculpture cloth;
    cloth.floor = -garment.end;
    auto radius = [&](float down) {
        return limb.at(down) + Lerp(garment.topGap, garment.endGap, (down - garment.start) / (garment.end - garment.start));
    };
    float half = Clamp(limb.joint, garment.start, garment.end);
    if (half > garment.start) cloth.limb({0, -garment.start, 0}, {0, -half, 0}, radius(garment.start), radius(half), 0);
    if (garment.end > half) cloth.limb({0, -half, 0}, {0, -garment.end, 0}, radius(half), radius(garment.end), 0.3f);
    if (calf > 0 && garment.end > limb.joint + 1)
        cloth.ellipsoid({0, -5.4f, -0.14f}, {calf + garment.endGap, 1.3f, calf + 0.04f + garment.endGap}, 0.4f);
    // Dark inside, seen from below.
    float inside = radius(garment.end) - 0.1f;
    cloth.addTo(mesh, 0.07f, [&](Vector3 point) {
        bool lining = point.y < 0.03f - garment.end && Vector2Length({point.x, point.z}) < inside;
        return lining ? darker(garment.paint({point.x, 0.8f - garment.end, point.z}), 0.8f) : garment.paint(point);
    });
}

static MeshData buildArm(const GirlLook &look) {
    Sculpture arm;
    arm.limb({0, 0, 0}, {0, -ARM.joint, 0}, ARM.top, ARM.middle, 0);
    arm.limb({0, -ARM.joint, 0}, {0, -ARM.length, 0.05f}, ARM.middle, ARM.end, 0.3f);
    arm.ellipsoid({0, -5.3f, 0.08f}, {0.16f, 0.42f, 0.26f}, 0.2f);
    for (int finger = 0; finger < 4; finger++) {
        float z = -0.1f + 0.125f * finger, longer = finger == 1 || finger == 2 ? 0.12f : 0;
        arm.limb({0, -5.5f, z}, {0, -5.92f - longer, z + 0.03f}, 0.085f, 0.06f, 0.05f);
    }
    arm.limb({0, -5.05f, 0.25f}, {0, -5.5f, 0.5f}, 0.09f, 0.07f, 0.1f);
    MeshData mesh;
    arm.addTo(mesh, 0.07f, [&](Vector3) { return look.skin; });
    addGarment(mesh, look.sleeve, ARM, 0);
    return mesh;
}

static MeshData buildLeg(const GirlLook &look) {
    const float calf = 0.38f;
    Sculpture leg;
    leg.limb({0, 0, 0}, {0, -LEG.joint, 0.05f}, LEG.top, LEG.middle, 0);
    leg.limb({0, -LEG.joint, 0.05f}, {0, -LEG.length, -0.1f}, LEG.middle, LEG.end, 0.3f);
    leg.ellipsoid({0, -5.4f, -0.14f}, {calf, 1.15f, calf + 0.04f}, 0.4f);
    MeshData mesh;
    leg.addTo(mesh, 0.085f, [&](Vector3) { return look.skin; });
    addGarment(mesh, look.leg, LEG, calf);
    addGarment(mesh, look.skirt, LEG, 0);

    Sculpture shoe;
    shoe.floor = -LEG_LENGTH;
    shoe.ellipsoid({0, -8.45f, -0.1f}, {0.42f, 0.5f, 0.5f}, 0);
    shoe.ellipsoid({0, -8.55f, 0.6f}, {0.44f, 0.38f, 0.76f}, 0.4f);
    if (look.boot > 0) shoe.limb({0, -8.4f, -0.1f}, {0, look.boot - 8.8f, -0.1f}, 0.42f, 0.5f, 0.3f);
    shoe.addTo(mesh, 0.07f, [&](Vector3 point) { return point.y < 0.2f - LEG_LENGTH ? look.sole : look.shoe; });
    return mesh;
}

CharacterShape girlShape(const GirlLook &look) {
    return {RIG, Surface::Drawn, buildBody(look), buildHead(look, false), buildHead(look, true),
            buildLongHair(look), buildArm(look), buildLeg(look)};
}
