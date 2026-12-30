#include "characters/character.h"
#include "characters/furry.h"
#include "graphics/sculpture.h"
#include "raymath.h"

const Color COAT = {242, 138, 56, 255};
const Color DEEP = {214, 102, 36, 255};
const Color CREAM = {255, 240, 220, 255};
const Color SOOT = {66, 48, 46, 255};
const Color EAR = {214, 164, 140, 255};
const Color NOSE = {36, 30, 34, 255};
const Color NOSE_SHINE = {118, 112, 122, 255};
const Color MOUTH = {112, 70, 62, 255};
const Color EYE_LINE = {40, 24, 24, 255};
const Color IRIS = {62, 36, 28, 255};
const Color PUPIL = {18, 13, 17, 255};
const Color PAD = {88, 66, 64, 255};
const Color TOES = {34, 25, 26, 255};
const Color WHISKER = {158, 122, 108, 255};

// The legs start inside the body, so that they swing from the shoulder and hip.
const float LEG_LENGTH = 4.8f;
const float NECK = 0.9f;  // how far the head sits above the joint it turns on
const Rig RIG = {4, 1.2f, {0, 4.5f - NECK, 3.7f}, {0, 2.5f, -3.8f},
                 {{1.25f, 0.8f, 2.2f}, {-1.25f, 0.8f, 2.2f},
                  {1.35f, 0.8f, -2.4f}, {-1.35f, 0.8f, -2.4f}}, 5.2f};

const Vector3 EYE = {1.16f, 1.72f, 1.88f};
const Vector3 GAZE = {0.36f, 0.05f, 0.932f};
const float EYE_RADIUS = 0.6f;
const float EAR_BOTTOM = 3.3f, EAR_TOP = 5.75f;

static Color paintEar(Vector3 point) {
    float up = ramp(EAR_BOTTOM, EAR_TOP, point.y);
    float middle = 1.64f + up * 1.0f, half = 1.25f * (1 - up);
    float across = fabsf(fabsf(point.x) - middle) / fmaxf(half, 0.01f);
    // Pale hair lines the inside, down to bare skin in the middle.
    if (point.z > 0.42f - up * 0.2f && up < 0.84f && across < 0.72f)
        return ColorLerp(EAR, CREAM, ramp(0.15f, 0.6f, across));
    float black = fmaxf(ramp(0.62f, 0.78f, up), ramp(0.1f, -0.1f, point.z) * ramp(0.15f, 0.4f, up));
    return ColorLerp(COAT, SOOT, black);
}

static Color paintCoat(Vector3 point) {
    if (point.y > EAR_BOTTOM && fabsf(point.x) > 0.85f) return paintEar(point);
    float side = fabsf(point.x);
    // White cheeks and sides of the muzzle, with the orange running down the nose.
    float cheek = ramp(1.15f, 0.65f, point.y + 0.12f * sinf(point.x * 6)) * ramp(-0.4f, 0.5f, point.z);
    float muzzle = ramp(2.2f, 2.7f, point.z) * ramp(1.35f, 1.1f, point.y) * ramp(0.12f, 0.4f, side);
    float crown = 0.55f * ramp(2.2f, 3.6f, point.y);
    return ColorLerp(ColorLerp(COAT, DEEP, crown), CREAM, fmaxf(cheek, muzzle));
}

static Color paintHead(Vector3 point, bool eyesClosed) {
    float side = fabsf(point.x);
    if (point.z > 3.3f && point.y > 0.8f && side < 0.5f) {
        bool shines = point.y > 1.24f && side < 0.24f;
        return shines ? NOSE_SHINE : NOSE;
    }

    // The eyeball bulges out slightly, so measure from its middle.
    Vector3 out = Vector3Subtract({side, point.y, point.z}, EYE);
    if (Vector3Length(out) < EYE_RADIUS * 1.35f) {
        Vector3 across = Vector3Subtract(out, Vector3Scale(GAZE, Vector3DotProduct(out, GAZE)));
        float x = across.x / EYE_RADIUS, y = across.y / EYE_RADIUS;
        float reach = Vector3Length(across) / EYE_RADIUS;
        if (eyesClosed) {
            if (fabsf(x) < 1 && fabsf(y - (x * x * 0.45f - 0.35f)) < 0.16f) return EYE_LINE;
        } else if (reach < 1) {
            // Light comes from one side, so this isn't mirrored.
            Vector2 glint = {x * (point.x < 0 ? -1 : 1), y};
            if (Vector2Distance(glint, {0.26f, 0.38f}) < 0.27f ||
                Vector2Distance(glint, {-0.3f, -0.36f}) < 0.13f)
                return WHITE;
            return reach > 0.86f ? EYE_LINE : ColorLerp(PUPIL, IRIS, ramp(0.1f, -0.8f, y));
        }
    }

    Vector2 front = {side, point.y};
    if (point.z > 2.7f && (nearLine(front, {0, 0.85f}, {0, 0.55f}, 0.05f) ||
                           nearLine(front, {0, 0.55f}, {0.42f, 0.42f}, 0.06f)))
        return MOUTH;
    if (point.z > 2.0f && point.z <= 3.0f && side > 0.3f && fabsf(point.y - 0.45f) < 0.055f) return MOUTH;
    return paintCoat(point);
}

static Mesh buildHead(bool eyesClosed) {
    Sculpture head;
    head.ellipsoid({0, 1.85f, 0.3f}, {2.5f, 2.1f, 2.15f}, 0);
    for (float side : {-1.0f, 1.0f}) {
        head.ellipsoid({side * 1.4f, 1.0f, 0.75f}, {1.55f, 1.2f, 1.4f}, 0.7f);
        head.limb({side * 1.6f, 3.0f, 0.2f}, {side * 2.65f, 5.45f, 0.1f}, 1.5f, 0.3f, 0.35f, 0.38f);
    }
    head.limb({0, 0.95f, 1.9f}, {0, 0.88f, 3.0f}, 0.95f, 0.56f, 0.6f);
    head.ellipsoid({0, 0.4f, 2.5f}, {0.5f, 0.32f, 0.75f}, 0.25f);
    head.ellipsoid({0, 1.08f, 3.42f}, {0.4f, 0.32f, 0.28f}, 0.1f);
    for (float side : {-1.0f, 1.0f})
        head.ellipsoid({side * EYE.x, EYE.y, EYE.z}, {EYE_RADIUS, EYE_RADIUS, EYE_RADIUS * 0.8f}, 0.12f);

    MeshData mesh;
    head.addTo(mesh, 0.09f, [&](Vector3 point) { return paintHead(point, eyesClosed); });
    // Fluffy cheeks and crown, short around the eyes and none on the muzzle.
    head.addFurTo(mesh, 0.36f, paintCoat, [](Vector3 point) {
        float side = fabsf(point.x);
        if (point.y > EAR_BOTTOM && side > 0.85f) return lean({point.x * 0.2f, 0.6f, 0}, 0.28f);
        float cheek = ramp(1.3f, 2.6f, side) * ramp(2.6f, 0.8f, point.y);
        float length = (0.5f + 1.1f * cheek) * ramp(2.1f, 0.9f, point.z);
        return lean({point.x * 0.6f, -0.5f, -0.8f}, length);
    });
    for (float side : {-1.0f, 1.0f})
        for (float row : {-1.0f, 0.0f, 1.0f})
            addWhisker(mesh, {side * 0.5f, 0.75f + row * 0.1f, 2.9f},
                       {side * 2.7f, 0.65f + row * 0.55f, 2.6f}, WHISKER);
    for (size_t i = 1; i < mesh.vertices.size(); i += 3) mesh.vertices[i] += NECK;
    return mesh.upload();
}

static Color paintBody(Vector3 point) {
    float wave = 0.15f * sinf(point.z * 2.6f + point.y * 1.7f);
    float back = ramp(2.0f, 3.8f, point.y) * ramp(4, 2.6f, point.z);
    float bib = ramp(2.4f, 3.3f, point.z) * ramp(1.9f, 1.3f, fabsf(point.x) + 0.15f * sinf(point.y * 5));
    float pale = fmaxf(bib, ramp(0.6f, -0.6f, point.y));
    return ColorLerp(ColorLerp(COAT, DEEP, Clamp(back + wave, 0, 1)), CREAM, pale);
}

static Mesh buildBody() {
    Sculpture body;
    body.ellipsoid({0, 1.6f, -2.2f}, {2.05f, 2.05f, 1.95f}, 0);
    body.ellipsoid({0, 1.5f, 0}, {1.95f, 1.95f, 2.8f}, 1.4f);
    body.ellipsoid({0, 1.6f, 2.0f}, {1.95f, 2.2f, 1.7f}, 1.4f);
    body.limb({0, 2.6f, 2.2f}, {0, 4.8f, 3.4f}, 1.75f, 1.7f, 1.2f);

    MeshData mesh;
    body.addTo(mesh, 0.25f, paintBody);
    // Woolly all over, longest on the chest.
    body.addFurTo(mesh, 0.42f, paintBody, [](Vector3 point) {
        float chest = ramp(1.9f, 3.3f, point.z) * ramp(5, 3, point.y);
        float belly = ramp(1.8f, 0, point.y);
        return lean({0, -1, -0.4f * (1 - chest)}, 0.8f + 0.65f * fmaxf(chest, belly));
    });
    return mesh.upload();
}

static Color paintTail(Vector3 point) {
    float ragged = 0.18f * sinf(point.x * 7) + 0.18f * sinf(point.y * 6);
    Color coat = ColorLerp(COAT, SOOT, 0.6f * ramp(-2.2f, -4.0f, point.z + ragged));
    return ColorLerp(coat, CREAM, ramp(-4.1f, -4.5f, point.z + ragged));
}

static Mesh buildTail() {
    // A brush: thin at the root, thickest past the middle.
    Sculpture tail;
    const int joints = 9;
    auto point = [](float along) {
        return Vector3{0, -0.7f * sinf(along * PI) + 0.7f * along * along, 0.8f - along * 6.2f};
    };
    auto radius = [](float along) { return 0.5f + 0.75f * sinf(along * 2.5f) - 0.55f * along * along; };
    for (int i = 0; i < joints; i++) {
        float from = (float)i / joints, to = (float)(i + 1) / joints;
        tail.limb(point(from), point(to), radius(from), radius(to), 0.3f);
    }
    MeshData mesh;
    tail.addTo(mesh, 0.18f, paintTail);
    tail.addFurTo(mesh, 0.32f, paintTail, [](Vector3 point) {
        return lean({0, -0.25f, -1}, 1.2f - 0.3f * ramp(-3, -6, point.z));
    });
    return mesh.upload();
}

static Color paintLeg(Vector3 point) {
    float ragged = 0.2f * sinf(point.x * 7 + point.z * 5);
    Color coat = ColorLerp(COAT, SOOT, ramp(-1.9f, -2.7f, point.y + ragged));
    PawPart part = pawPart(point, LEG_LENGTH);
    return part == PawPart::Pad ? PAD : part == PawPart::ToeGap ? TOES : coat;
}

// `knee` moves the middle of the leg forwards, which gives the back legs their hock.
static Mesh buildLeg(float thickness, float knee) {
    Sculpture leg;
    leg.floor = -LEG_LENGTH;
    leg.ellipsoid({0, -0.6f, knee * 0.4f}, {thickness, 1.7f, thickness * 1.2f}, 0);
    leg.limb({0, -1.6f, knee}, {0, -3.1f, -knee * 0.8f}, 0.82f, 0.64f, 0.7f);
    leg.limb({0, -3.1f, -knee * 0.8f}, {0, 0.6f - LEG_LENGTH, 0}, 0.64f, 0.66f, 0.3f);
    leg.ellipsoid({0, 0.42f - LEG_LENGTH, 0.35f}, {0.92f, 0.64f, 1.05f}, 0.4f);

    MeshData mesh;
    leg.addTo(mesh, 0.13f, paintLeg);
    leg.addFurTo(mesh, 0.32f, paintLeg, [](Vector3 point) {
        return lean({0, -1, -0.2f}, 0.65f * ramp(0.7f - LEG_LENGTH, 1.8f - LEG_LENGTH, point.y));
    });
    return mesh.upload();
}

static CharacterModel loadModel() {
    return {RIG, loadSmoothMaterial(), buildBody(), buildHead(false), buildHead(true),
            buildTail(), buildLeg(0.95f, 0), buildLeg(1.15f, 0.4f)};
}

Character fluffyFox() {
    return {"fox", "Maple", "Fox", {255, 138, 61, 255}, loadModel, animateCurious, 130, 340,
            {0.1f, 6.0f, 0.45f},
            {Action::Walk, Action::Walk, Action::Run, Action::Run, Action::Idle, Action::Sit,
             Action::Pounce, Action::Pounce, Action::Sleep}};
}
