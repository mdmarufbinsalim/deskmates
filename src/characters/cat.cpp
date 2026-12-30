#include "characters/character.h"
#include "graphics/sculpture.h"
#include "raymath.h"

const Color FUR = {255, 252, 248, 255};
const Color EAR = {248, 176, 176, 255};
const Color NOSE = {240, 138, 146, 255};
const Color MOUTH = {176, 118, 128, 255};
const Color TOES = {214, 196, 200, 255};
const Color EYE_LINE = {58, 52, 78, 255};
const Color PUPIL = {14, 22, 62, 255};
const Color IRIS_TOP = {28, 98, 226, 255};
const Color IRIS_BOTTOM = {112, 214, 255, 255};
const Color WHISKER = {176, 176, 194, 255};

// The legs start inside the body, so that they swing from the shoulder and hip.
const float LEG_LENGTH = 4.8f;
const float NECK = 0.9f;  // how far the head sits above the joint it turns on
const Rig RIG = {4, 1.24f, {0, 4.4f - NECK, 4.4f}, {0, 2.7f, -4.3f},
                 {{1.3f, 0.8f, 2.7f}, {-1.3f, 0.8f, 2.7f},
                  {1.4f, 0.8f, -2.7f}, {-1.4f, 0.8f, -2.7f}}};

static bool nearLine(Vector2 point, Vector2 from, Vector2 to, float width) {
    Vector2 line = Vector2Subtract(to, from), offset = Vector2Subtract(point, from);
    float along = Clamp(Vector2DotProduct(offset, line) / Vector2LengthSqr(line), 0, 1);
    return Vector2Distance(offset, Vector2Scale(line, along)) < width;
}

// `x` and `y` run from -1 to 1 across the eye, with `x` growing outwards.
static Color eyeColor(float x, float y, bool shines) {
    if (x * x + y * y > (y > 0.1f ? 0.70f : 0.86f)) return EYE_LINE;
    if (shines) return WHITE;
    if (x * x / 0.13f + y * y / 0.36f < 1) return PUPIL;
    return ColorLerp(IRIS_BOTTOM, IRIS_TOP, Clamp(0.45f + y * 0.7f, 0, 1));
}

static Color paintHead(Vector3 point, bool eyesClosed) {
    float side = fabsf(point.x);
    if (point.y > 3.6f && point.z > 0.3f) {
        float up = (point.y - 3.6f) / 1.35f;
        if (up < 1 && fabsf(side - (1.88f + up * 0.35f)) < 0.55f * (1 - up)) return EAR;
    }
    if (point.z < 1) return FUR;

    // The eyes, tilted up slightly at the outer corners.
    const Vector2 centre = {1.2f, 1.5f}, radius = {0.8f, 0.82f};
    float x = (side - centre.x) / radius.x;
    float y = (point.y - centre.y - (side - centre.x) * 0.16f) / radius.y;
    if (eyesClosed) {
        if (fabsf(x) < 0.95f && fabsf(y - (x * x * 0.45f - 0.4f)) < 0.13f) return EYE_LINE;
    } else if (x * x + y * y < 1) {
        // Light comes from one side, so this isn't mirrored.
        Vector2 glint = {(point.x - (point.x < 0 ? -centre.x : centre.x)) / radius.x, y};
        bool shines = Vector2Distance(glint, {0.24f, 0.36f}) < 0.25f ||
                      Vector2Distance(glint, {-0.28f, -0.4f}) < 0.13f;
        return eyeColor(x, y, shines);
    }

    if (point.z < 2.4f) return FUR;
    if (point.y < 1.02f && point.y > 0.62f && side < (point.y - 0.56f) * 0.95f) return NOSE;
    Vector2 front = {side, point.y};
    if (nearLine(front, {0, 0.65f}, {0, 0.35f}, 0.06f) ||
        nearLine(front, {0, 0.35f}, {0.3f, 0.12f}, 0.07f) ||
        nearLine(front, {0.3f, 0.12f}, {0.66f, 0.24f}, 0.07f))
        return MOUTH;
    return FUR;
}

static void addWhisker(MeshData &mesh, Vector3 from, Vector3 to) {
    const float width = 0.07f;
    Vector3 up = {0, width, 0};
    Vector3 corners[3] = {Vector3Add(from, up), Vector3Subtract(from, up), to};
    // Both sides, as each triangle is only visible from the front.
    for (int i : {0, 1, 2, 2, 1, 0}) mesh.add(corners[i], {0, 0.6f, 0.8f}, WHISKER);
}

static Color plainFur(Vector3) { return FUR; }

static Vector3 lean(Vector3 direction, float length) {
    return Vector3Scale(Vector3Normalize(direction), length);
}

static float ramp(float from, float to, float value) {
    return Clamp((value - from) / (to - from), 0, 1);
}

static Mesh buildHead(bool eyesClosed) {
    Sculpture head;
    head.ellipsoid({0, 1.75f, 0.5f}, {2.75f, 2.25f, 2.4f}, 0);
    for (float side : {-1.0f, 1.0f}) {
        head.ellipsoid({side * 1.45f, 0.75f, 0.8f}, {1.75f, 1.35f, 1.65f}, 0.8f);
        head.limb({side * 1.65f, 3.0f, 0.3f}, {side * 2.25f, 5.1f, 0.2f}, 1.15f, 0.12f, 0.35f, 0.5f);
    }
    head.ellipsoid({0, 1.1f, 2.3f}, {0.8f, 0.8f, 0.75f}, 0.6f);
    for (float side : {-1.0f, 1.0f})
        head.ellipsoid({side * 0.48f, 0.42f, 2.7f}, {0.78f, 0.58f, 0.62f}, 0.3f);
    head.ellipsoid({0, -0.05f, 2.45f}, {0.62f, 0.42f, 0.6f}, 0.3f);
    head.ellipsoid({0, 0.86f, 3.1f}, {0.32f, 0.2f, 0.22f}, 0.15f);

    MeshData mesh;
    head.addTo(mesh, 0.09f, [&](Vector3 point) { return paintHead(point, eyesClosed); });
    // Short around the face and on the ears, longest on the cheeks.
    head.addFurTo(mesh, 0.38f, plainFur, [](Vector3 point) {
        float side = fabsf(point.x);
        float cheek = ramp(1.2f, 2.6f, side) * ramp(2.6f, 0.8f, point.y);
        float length = (0.3f + 1.2f * cheek) * ramp(2.0f, 0.9f, point.z);
        if (point.y > 3.4f && side > 0.9f) length = point.z > 0.3f ? 0 : 0.2f;
        return lean({point.x * 0.5f, -0.7f, -0.8f}, length);
    });
    for (float side : {-1.0f, 1.0f})
        for (float row : {-1.0f, 0.0f, 1.0f})
            addWhisker(mesh, {side * 0.9f, 0.45f + row * 0.14f, 3.1f},
                       {side * 3.7f, 0.5f + row * 0.65f, 2.7f});
    for (size_t i = 1; i < mesh.vertices.size(); i += 3) mesh.vertices[i] += NECK;
    return mesh.upload();
}

static Mesh buildBody() {
    Sculpture body;
    body.ellipsoid({0, 1.6f, -2.6f}, {2.2f, 2.2f, 2.1f}, 0);
    body.ellipsoid({0, 1.3f, 0}, {2.2f, 2.15f, 3.3f}, 1.5f);
    body.ellipsoid({0, 1.6f, 2.5f}, {2.05f, 2.3f, 1.7f}, 1.5f);
    body.limb({0, 2.7f, 2.7f}, {0, 4.9f, 4.1f}, 1.8f, 1.8f, 1.2f);

    MeshData mesh;
    body.addTo(mesh, 0.25f, plainFur);
    // Longest on the chest and the belly.
    body.addFurTo(mesh, 0.45f, plainFur, [](Vector3 point) {
        float chest = ramp(2.2f, 3.8f, point.z) * ramp(5, 3, point.y);
        float belly = ramp(2.2f, 0, point.y);
        return lean({0, -1, -0.35f * (1 - chest)}, 0.7f + 0.75f * fmaxf(chest, belly));
    });
    return mesh.upload();
}

static Mesh buildTail() {
    // Droops a little, then lifts at the tip.
    Sculpture tail;
    const int joints = 9;
    auto point = [](float along) {
        return Vector3{0, -0.9f * sinf(along * PI) + 0.9f * along * along, 0.8f - along * 6.4f};
    };
    auto radius = [](float along) { return 0.65f + 0.4f * sinf(along * 2.6f) - 0.4f * along * along; };
    for (int i = 0; i < joints; i++) {
        float from = (float)i / joints, to = (float)(i + 1) / joints;
        tail.limb(point(from), point(to), radius(from), radius(to), 0.3f);
    }
    MeshData mesh;
    tail.addTo(mesh, 0.18f, plainFur);
    tail.addFurTo(mesh, 0.32f, plainFur, [](Vector3 point) {
        return lean({0, -0.25f, -1}, 1.15f - 0.3f * ramp(-3, -6, point.z));
    });
    return mesh.upload();
}

static Color paintPaw(Vector3 point) {
    if (point.y < 0.04f - LEG_LENGTH) {
        // The pads, seen when a paw is lifted.
        if (Vector2Distance({point.x, point.z}, {0, 0.25f}) < 0.42f) return EAR;
        for (float toe : {-0.5f, 0.0f, 0.5f})
            if (Vector2Distance({point.x, point.z}, {toe, 0.98f - toe * toe * 0.6f}) < 0.17f) return EAR;
        return FUR;
    }
    bool gap = point.z > 1.0f && point.y < 0.65f - LEG_LENGTH && fabsf(fabsf(point.x) - 0.28f) < 0.07f;
    return gap ? TOES : FUR;
}

// Furry down to the wrist, with a smooth paw below. `knee` moves the middle of
// the leg forwards, which gives the back legs their hock.
static Mesh buildLeg(float thickness, float knee) {
    Sculpture leg;
    leg.floor = -LEG_LENGTH;
    leg.ellipsoid({0, -0.6f, knee * 0.4f}, {thickness, 1.7f, thickness * 1.2f}, 0);
    leg.limb({0, -1.6f, knee}, {0, -3.1f, -knee * 0.8f}, 0.85f, 0.66f, 0.7f);
    leg.limb({0, -3.1f, -knee * 0.8f}, {0, 0.6f - LEG_LENGTH, 0}, 0.66f, 0.66f, 0.3f);
    leg.ellipsoid({0, 0.42f - LEG_LENGTH, 0.4f}, {0.95f, 0.66f, 1.1f}, 0.4f);

    MeshData mesh;
    leg.addTo(mesh, 0.13f, paintPaw);
    leg.addFurTo(mesh, 0.32f, plainFur, [](Vector3 point) {
        return lean({0, -1, -0.2f}, 0.6f * ramp(0.7f - LEG_LENGTH, 1.8f - LEG_LENGTH, point.y));
    });
    return mesh.upload();
}

static CharacterModel loadModel() {
    return {RIG, loadSmoothMaterial(), buildBody(), buildHead(false), buildHead(true),
            buildTail(), buildLeg(0.95f, 0), buildLeg(1.15f, 0.4f)};
}

Character cat() {
    return {"cat", "Yuki", "White cat", {96, 165, 255, 255}, loadModel, animateFeline, 100, 300, {0.4f, 2.0f, 0.3f},
            {Action::Walk, Action::Walk, Action::Run, Action::Idle, Action::Sit, Action::Groom,
             Action::Groom, Action::Scratch, Action::Scratch, Action::Stretch, Action::Sleep, Action::Sleep},
            14.6f};
}
