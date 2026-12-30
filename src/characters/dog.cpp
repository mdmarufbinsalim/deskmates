#include "characters/character.h"
#include "characters/furry.h"
#include "graphics/sculpture.h"
#include "raymath.h"

const Color COAT = {232, 170, 98, 255};
const Color DEEP = {204, 130, 64, 255};
const Color CREAM = {252, 226, 182, 255};
const Color EAR = {198, 122, 60, 255};
const Color NOSE = {44, 38, 42, 255};
const Color NOSE_SHINE = {112, 104, 112, 255};
const Color MOUTH = {92, 58, 50, 255};
const Color EYE_LINE = {52, 34, 30, 255};
const Color IRIS = {122, 72, 36, 255};
const Color PUPIL = {24, 16, 16, 255};
const Color PAD = {92, 72, 70, 255};
const Color TOES = {196, 158, 112, 255};

// The legs start inside the body, so that they swing from the shoulder and hip.
const float LEG_LENGTH = 4.8f;
const float NECK = 0.9f;  // how far the head sits above the joint it turns on
const Rig RIG = {4, 1.3f, {0, 5.0f - NECK, 4.6f}, {0, 2.9f, -4.7f},
                 {{1.35f, 0.8f, 2.7f}, {-1.35f, 0.8f, 2.7f},
                  {1.4f, 0.8f, -3.3f}, {-1.4f, 0.8f, -3.3f}}, 4};

const Vector3 EYE = {0.92f, 2.0f, 1.5f};
const Vector3 GAZE = {0.42f, 0.05f, 0.906f};
const float EYE_RADIUS = 0.54f;

static Color paintHead(Vector3 point, bool eyesClosed) {
    float side = fabsf(point.x);
    if (side > 1.78f && point.z < 1.4f) return EAR;

    if (point.z > 3.88f && point.y > 1.0f && side < 0.58f) {
        bool shines = point.y > 1.52f && point.z > 4.0f && side < 0.3f;
        return shines ? NOSE_SHINE : NOSE;
    }

    // The eyeball bulges out slightly, so measure from its middle.
    Vector3 out = Vector3Subtract({side, point.y, point.z}, EYE);
    if (Vector3Length(out) < EYE_RADIUS * 1.35f) {
        Vector3 across = Vector3Subtract(out, Vector3Scale(GAZE, Vector3DotProduct(out, GAZE)));
        float reach = Vector3Length(across) / EYE_RADIUS;
        if (eyesClosed) {
            float x = across.x / EYE_RADIUS, y = across.y / EYE_RADIUS;
            if (fabsf(x) < 1 && fabsf(y - (x * x * 0.4f - 0.3f)) < 0.2f) return EYE_LINE;
        } else if (reach < 1) {
            // Light comes from one side, so this isn't mirrored.
            Vector2 glint = {across.x * (point.x < 0 ? -1 : 1), across.y};
            if (Vector2Distance(glint, {0.12f, 0.17f}) < 0.13f) return WHITE;
            return reach > 0.84f ? EYE_LINE : reach > 0.52f ? IRIS : PUPIL;
        }
    }

    // Down from the nose, then back along the lips and up at the corners.
    if (point.z > 3.4f && side < 0.06f && point.y < 1.03f && point.y > 0.3f) return MOUTH;
    float lips = 0.28f - 0.22f * sinf(ramp(4.0f, 1.8f, point.z) * PI * 0.8f);
    if (point.z > 1.9f && fabsf(point.y - lips) < 0.07f) return MOUTH;

    // Pale around the muzzle and the eyes, darker over the top.
    float pale = fmaxf(ramp(1.6f, 3.2f, point.z) * 0.6f, ramp(1.2f, -0.2f, point.y) * 0.8f);
    Color coat = ColorLerp(COAT, DEEP, 0.55f * ramp(2.6f, 3.8f, point.y) * ramp(1.8f, 0.4f, point.z));
    return ColorLerp(coat, CREAM, pale);
}

static Color paintHeadFur(Vector3 point) { return paintHead({point.x, point.y, fminf(point.z, 0.7f)}, false); }

static Mesh buildHead(bool eyesClosed) {
    Sculpture head;
    head.ellipsoid({0, 1.9f, 0.1f}, {1.95f, 1.8f, 1.95f}, 0);
    head.ellipsoid({0, 2.35f, 0.9f}, {1.45f, 1.05f, 1.1f}, 0.5f);
    for (float side : {-1.0f, 1.0f})
        head.ellipsoid({side * 0.85f, 0.95f, 0.8f}, {1.05f, 1.1f, 1.3f}, 0.6f);
    head.limb({0, 1.0f, 1.6f}, {0, 0.92f, 3.2f}, 1.2f, 0.95f, 0.5f);
    for (float side : {-1.0f, 1.0f})
        head.ellipsoid({side * 0.46f, 0.46f, 3.0f}, {0.66f, 0.62f, 0.95f}, 0.3f);
    head.ellipsoid({0, -0.06f, 2.3f}, {0.78f, 0.45f, 1.3f}, 0.25f);
    head.ellipsoid({0, 1.32f, 4.0f}, {0.5f, 0.38f, 0.34f}, 0.1f);
    for (float side : {-1.0f, 1.0f})
        head.ellipsoid({side * EYE.x, EYE.y, EYE.z}, {EYE_RADIUS, EYE_RADIUS, EYE_RADIUS}, 0.15f);
    // Ears that fold over and hang beside the cheeks.
    for (float side : {-1.0f, 1.0f}) {
        head.ellipsoid({side * 1.75f, 2.7f, -0.05f}, {0.5f, 0.55f, 0.85f}, 0.35f);
        head.ellipsoid({side * 2.12f, 1.45f, 0.1f}, {0.36f, 1.6f, 1.0f}, 0.3f);
    }

    MeshData mesh;
    head.addTo(mesh, 0.09f, [&](Vector3 point) { return paintHead(point, eyesClosed); });
    // Short on the face, wavy on the ears, long under the jaw and behind.
    head.addFurTo(mesh, 0.36f, paintHeadFur, [](Vector3 point) {
        float side = fabsf(point.x);
        if (side > 1.78f) return lean({point.x * 0.2f, -1, -0.2f}, 0.45f + 0.3f * ramp(1.2f, 0, point.y));
        float length = (0.4f + 0.7f * ramp(1.5f, 0, point.y)) * ramp(1.7f, 0.6f, point.z);
        return lean({point.x * 0.3f, -0.8f, -0.8f}, length);
    });
    for (size_t i = 1; i < mesh.vertices.size(); i += 3) mesh.vertices[i] += NECK;
    return mesh.upload();
}

// Dark along the back, pale on the chest, the belly and the seat.
static Color paintBody(Vector3 point) {
    float wave = 0.12f * sinf(point.z * 2.6f + point.y * 1.7f) + 0.08f * sinf(point.x * 4 - point.z * 5);
    float back = ramp(1.8f, 3.6f, point.y) * ramp(4.2f, 2.8f, point.z);
    float pale = fmaxf(ramp(1.2f, -0.2f, point.y), ramp(-3.6f, -4.7f, point.z) * ramp(3.2f, 2, point.y));
    pale = fmaxf(pale, 0.75f * ramp(3.2f, 4.4f, point.z) * ramp(5, 3, point.y));
    return ColorLerp(ColorLerp(COAT, DEEP, Clamp(back + wave, 0, 1)), CREAM, Clamp(pale + wave * 0.5f, 0, 1));
}

static Mesh buildBody() {
    Sculpture body;
    body.ellipsoid({0, 1.95f, -3.1f}, {2.0f, 1.85f, 2.0f}, 0);
    body.ellipsoid({0, 2.0f, -0.2f}, {1.95f, 1.7f, 3.4f}, 1.4f);
    body.ellipsoid({0, 1.7f, 2.5f}, {2.1f, 2.25f, 2.0f}, 1.4f);  // deep chest
    body.limb({0, 2.4f, 2.8f}, {0, 5.4f, 4.3f}, 2.0f, 1.65f, 1.2f);

    MeshData mesh;
    body.addTo(mesh, 0.25f, paintBody);
    // A ruff on the neck and chest, and feathers along the belly and seat.
    body.addFurTo(mesh, 0.42f, paintBody, [](Vector3 point) {
        float ruff = ramp(2.4f, 3.9f, point.z) * ramp(5.6f, 3.4f, point.y);
        float belly = ramp(1.5f, 0.2f, point.y);
        float seat = ramp(-3.4f, -4.4f, point.z) * ramp(3.2f, 1.8f, point.y);
        return lean({0, -1, -0.7f * (1 - ruff)}, 0.6f + 0.8f * fmaxf(ruff, fmaxf(belly, seat)));
    });
    return mesh.upload();
}

static float tailHeight(float z) {
    float along = ramp(0.8f, -5.6f, z);
    return -0.35f * sinf(along * PI) + 0.9f * along * along;
}

static Color paintTail(Vector3 point) {
    float below = tailHeight(point.z) - point.y;
    return ColorLerp(DEEP, CREAM, ramp(-0.35f, 0.35f, below + 0.25f * ramp(-3, -6, point.z)));
}

static Mesh buildTail() {
    Sculpture tail;
    const int joints = 9;
    auto point = [](float along) {
        float z = 0.8f - along * 6.4f;
        return Vector3{0, tailHeight(z), z};
    };
    auto radius = [](float along) { return 0.72f - 0.3f * along; };
    for (int i = 0; i < joints; i++) {
        float from = (float)i / joints, to = (float)(i + 1) / joints;
        tail.limb(point(from), point(to), radius(from), radius(to), 0.3f);
    }
    // The plume has a core of its own, so that its hair stays dense.
    tail.limb({0, -0.55f, -1.4f}, {0, -0.75f, -3.6f}, 0.35f, 0.5f, 0.5f);
    tail.limb({0, -0.75f, -3.6f}, {0, 0.15f, -5.4f}, 0.5f, 0.3f, 0.5f);
    MeshData mesh;
    tail.addTo(mesh, 0.16f, paintTail);
    // A plume that hangs from the underside.
    tail.addFurTo(mesh, 0.26f, paintTail, [](Vector3 point) {
        float below = ramp(-0.2f, 0.4f, tailHeight(point.z) - point.y);
        float plume = ramp(0.4f, -1.6f, point.z);
        return lean({0, -0.3f - 0.7f * below, -0.9f}, 0.75f + 0.75f * below * plume);
    });
    return mesh.upload();
}

static Color paintLeg(Vector3 point) {
    float down = ramp(-1.5f, 0.8f - LEG_LENGTH, point.y);
    Color coat = ColorLerp(COAT, CREAM, fmaxf(0.75f * down, 0.8f * ramp(-0.2f, -0.9f, point.z)));
    if (point.y < 0.04f - LEG_LENGTH) {
        // The pads, seen when a paw is lifted.
        if (Vector2Distance({point.x, point.z}, {0, 0.25f}) < 0.42f) return PAD;
        for (float toe : {-0.5f, 0.0f, 0.5f})
            if (Vector2Distance({point.x, point.z}, {toe, 0.98f - toe * toe * 0.6f}) < 0.17f) return PAD;
        return coat;
    }
    bool gap = point.z > 1.0f && point.y < 0.65f - LEG_LENGTH && fabsf(fabsf(point.x) - 0.28f) < 0.07f;
    return gap ? TOES : coat;
}

// Feathered behind, down to a smooth paw. `knee` moves the middle of the leg
// forwards, which gives the back legs their hock.
static Mesh buildLeg(float thickness, float knee) {
    Sculpture leg;
    leg.floor = -LEG_LENGTH;
    leg.ellipsoid({0, -0.6f, knee * 0.4f}, {thickness, 1.8f, thickness * 1.25f}, 0);
    leg.limb({0, -1.6f, knee}, {0, -3.2f, -knee * 0.9f}, 0.82f, 0.62f, 0.7f);
    leg.limb({0, -3.2f, -knee * 0.9f}, {0, 0.6f - LEG_LENGTH, 0}, 0.62f, 0.64f, 0.3f);
    leg.ellipsoid({0, 0.42f - LEG_LENGTH, 0.4f}, {0.92f, 0.64f, 1.12f}, 0.4f);

    MeshData mesh;
    leg.addTo(mesh, 0.13f, paintLeg);
    leg.addFurTo(mesh, 0.32f, paintLeg, [](Vector3 point) {
        float above = ramp(0.7f - LEG_LENGTH, 1.8f - LEG_LENGTH, point.y);
        float behind = ramp(-0.1f, -0.7f, point.z);
        return lean({0, -1, -0.2f - 0.5f * behind}, (0.45f + 0.75f * behind) * above);
    });
    return mesh.upload();
}

static CharacterModel loadModel() {
    return {RIG, loadSmoothMaterial(), buildBody(), buildHead(false), buildHead(true),
            buildTail(), buildLeg(0.95f, 0), buildLeg(1.15f, 0.45f)};
}

Character dog() {
    return {"dog", "Biscuit", "Golden retriever", {245, 180, 60, 255}, loadModel, animateFeline,
            140, 360, {0.15f, 13.0f, 0.6f},
            {Action::Walk, Action::Walk, Action::Run, Action::Run, Action::Idle, Action::Sit,
             Action::Dig, Action::Dig, Action::ChaseTail, Action::ChaseTail, Action::Sleep}};
}
