#include "characters/dog/breed.h"
#include "characters/furry.h"
#include "graphics/sculpture.h"
#include "raymath.h"

const Color NOSE = {44, 38, 42, 255};
const Color NOSE_SHINE = {112, 104, 112, 255};
const Color MOUTH = {92, 58, 50, 255};
const Color EYE_LINE = {52, 34, 30, 255};
const Color PUPIL = {24, 16, 16, 255};
const Color PAD = {92, 72, 70, 255};

// The legs start inside the body, so that they swing from the shoulder and hip.
const float LEG_LENGTH = 4.8f;
const float NECK = 0.9f;  // how far the head sits above the joint it turns on
const float MUZZLE = 1.6f;  // where it begins
const float EAR_BOTTOM = 3.3f, EAR_IN = 1.2f, EAR_OUT = 1.6f;  // upright ears
const float RING = 1.75f;  // radius of a curled tail
const Vector3 EYE = {0.92f, 2.0f, 1.5f};
const Vector3 GAZE = {0.42f, 0.05f, 0.906f};
const float EYE_RADIUS = 0.54f;

static bool isEar(const DogBreed &breed, Vector3 point) {
    float side = fabsf(point.x);
    if (breed.earHeight > 0) return point.y > EAR_BOTTOM && side > 0.62f;
    return side > 1.78f && point.z < 1.4f;
}

static Color paintEar(const DogBreed &breed, Vector3 point) {
    if (breed.earHeight == 0) return breed.ear;
    float up = ramp(EAR_BOTTOM, EAR_BOTTOM + breed.earHeight, point.y);
    float across = fabsf(fabsf(point.x) - Lerp(EAR_IN, EAR_OUT, up)) / (0.9f * breed.earWidth * (1.05f - up));
    if (point.y < EAR_BOTTOM + 0.35f) return ColorLerp(breed.head(point), breed.ear, ramp(0, 0.35f, point.y - EAR_BOTTOM));
    return point.z > 0.2f && across < 0.62f && up < 0.85f ? breed.earLining : breed.ear;
}

static Color paintHead(const DogBreed &breed, Vector3 point, bool eyesClosed) {
    if (isEar(breed, point)) return paintEar(breed, point);
    float side = fabsf(point.x);
    // As if the muzzle had the usual length.
    if (point.z > MUZZLE && breed.muzzle != 1) point.z = MUZZLE + (point.z - MUZZLE) / breed.muzzle;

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
            if (fabsf(x) < 1 && fabsf(y - (x * x * 0.4f - 0.3f)) < 0.2f) return breed.closedEye;
        } else if (reach < 1) {
            // Light comes from one side, so this isn't mirrored.
            Vector2 glint = {across.x * (point.x < 0 ? -1 : 1), across.y};
            if (Vector2Distance(glint, {0.12f, 0.17f}) < 0.13f) return WHITE;
            return reach > 0.84f ? EYE_LINE : reach > 0.52f ? breed.iris : PUPIL;
        }
    }

    // Down from the nose, then back along the lips and up at the corners.
    if (point.z > 3.4f && side < 0.06f && point.y < 1.03f && point.y > 0.3f) return MOUTH;
    float lips = 0.28f - 0.22f * sinf(ramp(4.0f, 1.8f, point.z) * PI * 0.8f);
    if (point.z > 1.9f && fabsf(point.y - lips) < 0.07f) return MOUTH;

    return breed.head(point);
}

static MeshData buildHead(const DogBreed &breed, bool eyesClosed) {
    auto along = [&](float z) { return breed.muzzle == 1 ? z : MUZZLE + (z - MUZZLE) * breed.muzzle; };
    Sculpture head;
    head.ellipsoid({0, 1.9f, 0.1f}, {1.95f, 1.8f, 1.95f}, 0);
    head.ellipsoid({0, 2.35f, 0.9f}, {1.45f, 1.05f, 1.1f}, 0.5f);
    for (float side : {-1.0f, 1.0f})
        head.ellipsoid({side * 0.85f, 0.95f, 0.8f}, {1.05f, 1.1f, 1.3f}, 0.6f);
    head.limb({0, 1.0f, 1.6f}, {0, 0.92f, along(3.2f)}, 1.2f, 0.95f, 0.5f);
    for (float side : {-1.0f, 1.0f})
        head.ellipsoid({side * 0.46f, 0.46f, along(3.0f)}, {0.66f, 0.62f, 0.95f * breed.muzzle}, 0.3f);
    head.ellipsoid({0, -0.06f, along(2.3f)}, {0.78f, 0.45f, 1.3f * breed.muzzle}, 0.25f);
    head.ellipsoid({0, 1.32f, along(4.0f)}, {0.5f, 0.38f, 0.34f}, 0.1f);
    for (float side : {-1.0f, 1.0f})
        head.ellipsoid({side * EYE.x, EYE.y, EYE.z}, {EYE_RADIUS, EYE_RADIUS, EYE_RADIUS}, 0.15f);
    for (float side : {-1.0f, 1.0f}) {
        if (breed.earHeight > 0) {
            head.limb({side * EAR_IN, EAR_BOTTOM - 0.2f, 0}, {side * EAR_OUT, EAR_BOTTOM + breed.earHeight - 0.2f, -0.05f},
                      0.95f * breed.earWidth, 0.2f, 0.3f, 0.4f);
            continue;
        }
        // These fold over and hang beside the cheeks.
        head.ellipsoid({side * 1.75f, 2.7f, -0.05f}, {0.5f, 0.55f, 0.85f}, 0.35f);
        head.ellipsoid({side * 2.12f, 1.45f, 0.1f}, {0.36f, 1.6f, 1.0f}, 0.3f);
    }

    MeshData mesh;
    head.addTo(mesh, 0.09f, [&](Vector3 point) { return paintHead(breed, point, eyesClosed); });
    // Short on the face, wavy on the ears, long under the jaw and behind.
    head.addFurTo(mesh, 0.36f, [&](Vector3 point) {
        return paintHead(breed, {point.x, point.y, fminf(point.z, 0.7f)}, false);
    }, [&](Vector3 point) {
        if (isEar(breed, point) && breed.earHeight > 0) return lean({point.x * 0.2f, 0.6f, 0}, 0.22f);
        if (isEar(breed, point)) return lean({point.x * 0.2f, -1, -0.2f}, 0.45f + 0.3f * ramp(1.2f, 0, point.y));
        float length = (0.4f + 0.7f * ramp(1.5f, 0, point.y)) * ramp(1.7f, 0.6f, point.z) * breed.headFur;
        return lean({point.x * 0.3f, -0.8f, -0.8f}, length);
    });
    for (size_t i = 1; i < mesh.vertices.size(); i += 3) mesh.vertices[i] += NECK;
    return mesh;
}

static MeshData buildBody(const DogBreed &breed) {
    const float girth = breed.girth;
    Sculpture body;
    body.ellipsoid({0, 1.95f, -3.1f}, {2.0f * girth, 1.85f * girth, 2.0f}, 0);
    body.ellipsoid({0, 2.0f, -0.2f}, {1.95f * girth, 1.7f * girth, 3.4f}, 1.4f);
    body.ellipsoid({0, 1.7f, 2.5f}, {2.1f * girth, 2.25f, 2.0f}, 1.4f);  // deep chest
    body.limb({0, 2.4f, 2.8f}, {0, 5.4f, 4.3f}, 2.0f * girth, 1.65f * girth, 1.2f);

    MeshData mesh;
    body.addTo(mesh, 0.25f, breed.body);
    // A ruff on the neck and chest, and feathers along the belly and seat.
    body.addFurTo(mesh, 0.42f, breed.body, [&](Vector3 point) {
        float ruff = ramp(2.4f, 3.9f, point.z) * ramp(5.6f, 3.4f, point.y);
        float belly = ramp(1.5f, 0.2f, point.y);
        float seat = ramp(-3.4f, -4.4f, point.z) * ramp(3.2f, 1.8f, point.y);
        return lean({0, -1, -0.7f * (1 - ruff)}, 0.6f * breed.bodyFur + 0.8f * breed.feathers * fmaxf(ruff, fmaxf(belly, seat)));
    });
    return mesh;
}

// Feathered behind, down to a smooth paw. `knee` moves the middle of the leg
// forwards, which gives the back legs their hock.
static MeshData buildLeg(const DogBreed &breed, float thickness, float knee) {
    const float slim = breed.legs;
    Sculpture leg;
    leg.floor = -LEG_LENGTH;
    leg.ellipsoid({0, -0.6f, knee * 0.4f}, {thickness * slim, 1.8f, thickness * 1.25f * slim}, 0);
    leg.limb({0, -1.6f, knee}, {0, -3.2f, -knee * 0.9f}, 0.82f * slim, 0.62f * slim, 0.7f);
    leg.limb({0, -3.2f, -knee * 0.9f}, {0, 0.6f - LEG_LENGTH, 0}, 0.62f * slim, 0.64f * slim, 0.3f);
    leg.ellipsoid({0, 0.42f - LEG_LENGTH, 0.4f}, {0.92f * slim, 0.64f, 1.12f}, 0.4f);

    auto paint = [&](Vector3 point) {
        PawPart part = pawPart(point, LEG_LENGTH);
        return part == PawPart::Pad ? PAD : part == PawPart::ToeGap ? breed.toes : breed.leg(point);
    };
    MeshData mesh;
    leg.addTo(mesh, 0.13f, paint);
    leg.addFurTo(mesh, 0.32f, paint, [&](Vector3 point) {
        float above = ramp(0.7f - LEG_LENGTH, 1.8f - LEG_LENGTH, point.y);
        float behind = ramp(-0.1f, -0.7f, point.z);
        return lean({0, -1, -0.2f - 0.5f * behind}, (0.45f * breed.bodyFur + 0.75f * breed.feathers * behind) * above);
    });
    return mesh;
}

static MeshData buildTail(Vector3 (*path)(float along), float (*radius)(float along), float thickness,
                          float fur, Color (*paint)(Vector3 point), bool ring) {
    Sculpture tail;
    const int joints = 12;
    for (int i = 0; i < joints; i++) {
        float from = (float)i / joints, to = (float)(i + 1) / joints;
        tail.limb(path(from), path(to), radius(from) * thickness, radius(to) * thickness, 0.25f);
    }
    MeshData mesh;
    tail.addTo(mesh, 0.17f, paint);
    if (fur > 0)
        tail.addFurTo(mesh, 0.3f, paint, [&](Vector3 point) {
            if (!ring) return lean({0, -0.35f, -1}, fur);
            // Combed along the ring and outwards.
            float y = point.y - RING, z = point.z;
            return lean({point.x * 0.5f, y - z, z + y}, fur);
        });
    return mesh;
}

MeshData curledTail(float thickness, float fur, Color (*paint)(Vector3)) {
    auto path = [](float along) {
        float angle = along * 4.3f;
        return Vector3{0, RING - RING * cosf(angle), 0.4f - RING * sinf(angle)};
    };
    auto radius = [](float along) { return 0.55f + 0.4f * sinf(along * 2.6f); };
    return buildTail(path, radius, thickness, fur, paint, true);
}

MeshData hangingTail(float thickness, float fur, Color (*paint)(Vector3)) {
    auto path = [](float along) {
        return Vector3{0, -2.1f * sinf(along * 2.4f) + 0.3f * along, 0.8f - along * 5.8f};
    };
    auto radius = [](float along) { return 0.6f + 0.35f * sinf(along * 2.8f) - 0.35f * along * along; };
    return buildTail(path, radius, thickness, fur, paint, false);
}

CharacterShape dogShape(const DogBreed &breed) {
    Rig rig = {4, breed.scale, {0, 5.0f - NECK, 4.6f}, {0, 2.9f, -4.7f},
               {{1.35f, 0.8f, 2.7f}, {-1.35f, 0.8f, 2.7f},
                {1.4f, 0.8f, -3.3f}, {-1.4f, 0.8f, -3.3f}}, 4 + breed.earHeight * 0.4f,
               {0, 0.1f + NECK, MUZZLE + 2.6f * breed.muzzle}};
    return {rig, Surface::Smooth, buildBody(breed), buildHead(breed, false), buildHead(breed, true),
            breed.tail(), buildLeg(breed, 0.95f, 0), buildLeg(breed, 1.15f, 0.45f)};
}
