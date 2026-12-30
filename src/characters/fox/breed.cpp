#include "characters/fox/breed.h"
#include "characters/furry.h"
#include "graphics/sculpture.h"
#include "raymath.h"

const Color NOSE = {36, 30, 34, 255};
const Color NOSE_SHINE = {118, 112, 122, 255};
const Color MOUTH = {112, 70, 62, 255};
const Color EYE_LINE = {40, 24, 24, 255};
const Color IRIS = {62, 36, 28, 255};
const Color PUPIL = {18, 13, 17, 255};

// The legs start inside the body, so that they swing from the shoulder and hip.
const float LEG_LENGTH = 4.8f;
const float NECK = 0.9f;  // how far the head sits above the joint it turns on
const Rig RIG = {4, 1.2f, {0, 4.5f - NECK, 3.7f}, {0, 2.5f, -3.8f},
                 {{1.25f, 0.8f, 2.2f}, {-1.25f, 0.8f, 2.2f},
                  {1.35f, 0.8f, -2.4f}, {-1.35f, 0.8f, -2.4f}}, 5.2f};

const Vector3 EYE = {1.16f, 1.72f, 1.88f};
const Vector3 GAZE = {0.36f, 0.05f, 0.932f};
const float EYE_RADIUS = 0.6f;
const float EAR_BOTTOM = 3.3f, EAR_LENGTH = 2.45f;
const float MUZZLE = 1.9f;  // where it begins

static Color paintEar(const FoxBreed &breed, Vector3 point) {
    float up = ramp(EAR_BOTTOM, EAR_BOTTOM + EAR_LENGTH * breed.earHeight, point.y);
    float middle = 1.64f + up * 1.0f * breed.earHeight, half = 1.25f * (1 - up);
    float across = fabsf(fabsf(point.x) - middle) / fmaxf(half, 0.01f);
    // Pale hair lines the inside, down to bare skin in the middle.
    if (point.z > 0.42f - up * 0.2f && up < 0.84f && across < 0.72f)
        return ColorLerp(breed.earMiddle, breed.earLining, ramp(0.15f, 0.6f, across));
    return breed.ear(point, up);
}

static Color paintCoat(const FoxBreed &breed, Vector3 point) {
    bool ear = point.y > EAR_BOTTOM && fabsf(point.x) > 0.85f;
    return ear ? paintEar(breed, point) : breed.head(point);
}

static Color paintHead(const FoxBreed &breed, Vector3 point, bool eyesClosed) {
    // As if the muzzle had the usual length.
    if (point.z > MUZZLE && breed.muzzle != 1) point.z = MUZZLE + (point.z - MUZZLE) / breed.muzzle;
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
    return paintCoat(breed, point);
}

static MeshData buildHead(const FoxBreed &breed, bool eyesClosed) {
    auto along = [&](float z) { return breed.muzzle == 1 ? z : MUZZLE + (z - MUZZLE) * breed.muzzle; };
    Sculpture head;
    head.ellipsoid({0, 1.85f, 0.3f}, {2.5f, 2.1f, 2.15f}, 0);
    for (float side : {-1.0f, 1.0f}) {
        head.ellipsoid({side * 1.4f, 1.0f, 0.75f}, {1.55f, 1.2f, 1.4f}, 0.7f);
        head.limb({side * 1.6f, 3.0f, 0.2f}, {side * (1.6f + 1.05f * breed.earHeight), 3 + 2.45f * breed.earHeight, 0.1f}, 1.5f, breed.earTip, 0.35f, 0.38f);
    }
    head.limb({0, 0.95f, 1.9f}, {0, 0.88f, along(3.0f)}, 0.95f, 0.56f, 0.6f);
    head.ellipsoid({0, 0.4f, along(2.5f)}, {0.5f, 0.32f, 0.75f * breed.muzzle}, 0.25f);
    head.ellipsoid({0, 1.08f, along(3.42f)}, {0.4f, 0.32f, 0.28f}, 0.1f);
    for (float side : {-1.0f, 1.0f})
        head.ellipsoid({side * EYE.x, EYE.y, EYE.z}, {EYE_RADIUS, EYE_RADIUS, EYE_RADIUS * 0.8f}, 0.12f);

    MeshData mesh;
    head.addTo(mesh, 0.09f, [&](Vector3 point) { return paintHead(breed, point, eyesClosed); });
    // Fluffy cheeks and crown, short around the eyes and none on the muzzle.
    head.addFurTo(mesh, 0.36f, [&](Vector3 point) { return paintCoat(breed, point); }, [&](Vector3 point) {
        float side = fabsf(point.x);
        if (point.y > EAR_BOTTOM && side > 0.85f) return lean({point.x * 0.2f, 0.6f, 0}, 0.28f);
        float cheek = ramp(1.3f, 2.6f, side) * ramp(2.6f, 0.8f, point.y);
        float length = (0.5f + 1.1f * cheek) * ramp(2.1f, 0.9f, point.z) * breed.fur;
        return lean({point.x * 0.6f, -0.5f, -0.8f}, length);
    });
    for (float side : {-1.0f, 1.0f})
        for (float row : {-1.0f, 0.0f, 1.0f})
            addWhisker(mesh, {side * 0.5f, 0.75f + row * 0.1f, along(2.9f)},
                       {side * 2.7f, 0.65f + row * 0.55f, 2.6f}, breed.whisker);
    for (size_t i = 1; i < mesh.vertices.size(); i += 3) mesh.vertices[i] += NECK;
    return mesh;
}

static MeshData buildBody(const FoxBreed &breed) {
    const float girth = breed.girth;
    Sculpture body;
    body.ellipsoid({0, 1.6f, -2.2f}, {2.05f * girth, 2.05f * girth, 1.95f}, 0);
    body.ellipsoid({0, 1.5f, 0}, {1.95f * girth, 1.95f * girth, 2.8f}, 1.4f);
    body.ellipsoid({0, 1.6f, 2.0f}, {1.95f * girth, 2.2f * girth, 1.7f}, 1.4f);
    body.limb({0, 2.6f, 2.2f}, {0, 4.8f, 3.4f}, 1.75f, 1.7f, 1.2f);

    MeshData mesh;
    body.addTo(mesh, 0.25f, breed.body);
    // Woolly all over, longest on the chest.
    body.addFurTo(mesh, 0.42f, breed.body, [&](Vector3 point) {
        float chest = ramp(1.9f, 3.3f, point.z) * ramp(5, 3, point.y);
        float belly = ramp(1.8f, 0, point.y);
        return lean({0, -1, -0.4f * (1 - chest)}, (0.8f + 0.65f * fmaxf(chest, belly)) * breed.fur);
    });
    return mesh;
}

static MeshData buildTail(const FoxBreed &breed) {
    // A brush: thin at the root, thickest past the middle.
    Sculpture tail;
    const int joints = 9;
    auto point = [](float along) {
        return Vector3{0, -0.7f * sinf(along * PI) + 0.7f * along * along, 0.8f - along * 6.2f};
    };
    auto radius = [&](float along) {
        return (0.5f + 0.75f * sinf(along * 2.5f) - 0.55f * along * along) * breed.tail;
    };
    for (int i = 0; i < joints; i++) {
        float from = (float)i / joints, to = (float)(i + 1) / joints;
        tail.limb(point(from), point(to), radius(from), radius(to), 0.3f);
    }
    MeshData mesh;
    tail.addTo(mesh, 0.18f, breed.tailCoat);
    tail.addFurTo(mesh, 0.32f, breed.tailCoat, [&](Vector3 point) {
        return lean({0, -0.25f, -1}, (1.2f - 0.3f * ramp(-3, -6, point.z)) * breed.fur);
    });
    return mesh;
}

// `knee` moves the middle of the leg forwards, which gives the back legs their hock.
static MeshData buildLeg(const FoxBreed &breed, float thickness, float knee) {
    Sculpture leg;
    leg.floor = -LEG_LENGTH;
    leg.ellipsoid({0, -0.6f, knee * 0.4f}, {thickness, 1.7f, thickness * 1.2f}, 0);
    leg.limb({0, -1.6f, knee}, {0, -3.1f, -knee * 0.8f}, 0.82f, 0.64f, 0.7f);
    leg.limb({0, -3.1f, -knee * 0.8f}, {0, 0.6f - LEG_LENGTH, 0}, 0.64f, 0.66f, 0.3f);
    leg.ellipsoid({0, 0.42f - LEG_LENGTH, 0.35f}, {0.92f, 0.64f, 1.05f}, 0.4f);

    auto paint = [&](Vector3 point) {
        PawPart part = pawPart(point, LEG_LENGTH);
        return part == PawPart::Pad ? breed.pad : part == PawPart::ToeGap ? breed.toes : breed.leg(point);
    };
    MeshData mesh;
    leg.addTo(mesh, 0.13f, paint);
    leg.addFurTo(mesh, 0.32f, paint, [&](Vector3 point) {
        return lean({0, -1, -0.2f}, 0.65f * breed.fur * ramp(0.7f - LEG_LENGTH, 1.8f - LEG_LENGTH, point.y));
    });
    return mesh;
}

CharacterShape foxShape(const FoxBreed &breed) {
    return {RIG, Surface::Smooth, buildBody(breed), buildHead(breed, false), buildHead(breed, true),
            buildTail(breed), buildLeg(breed, 0.95f, 0), buildLeg(breed, 1.15f, 0.4f)};
}
