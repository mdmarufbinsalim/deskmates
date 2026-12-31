#include "characters/cat/breed.h"
#include "characters/furry.h"
#include "graphics/sculpture.h"
#include "raymath.h"

const Color MOUTH = {176, 118, 128, 255};

// The legs start inside the body, so that they swing from the shoulder and hip.
const float LEG_LENGTH = 4.8f;
const float NECK = 0.9f;  // how far the head sits above the joint it turns on
const Rig RIG = {4, 1.24f, {0, 4.4f - NECK, 4.4f}, {0, 2.7f, -4.3f},
                 {{1.3f, 0.8f, 2.7f}, {-1.3f, 0.8f, 2.7f},
                  {1.4f, 0.8f, -2.7f}, {-1.4f, 0.8f, -2.7f}}, 4};

// `x` and `y` run from -1 to 1 across the eye, with `x` growing outwards.
static Color eyeColor(const CatBreed &breed, const Iris &iris, float x, float y, bool shines) {
    if (x * x + y * y > (y > 0.1f ? 0.70f : 0.86f)) return breed.eyeLine;
    if (shines) return WHITE;
    float size = breed.pupil * breed.pupil;
    if (x * x / (0.13f * size) + y * y / (0.36f * size) < 1) return breed.pupilColor;
    return ColorLerp(iris.bottom, iris.top, Clamp(0.45f + y * 0.7f, 0, 1));
}

static Color paintHead(const CatBreed &breed, Vector3 point, bool eyesClosed) {
    float side = fabsf(point.x);
    if (point.y > 3.6f && point.z > 0.3f) {
        float up = (point.y - 3.6f) / (1.35f + 2.1f * (breed.earHeight - 1));
        float across = side - (1.88f + up * 0.35f), width = 0.55f * breed.earWidth * (1 - up);
        if (up < 1 && fabsf(across) < width) {
            // Grows from the inner edge, up and outwards.
            float strands = 0.6f + 0.4f * sinf((across - up * 0.8f) * 34);
            float hair = strands * ramp(0.5f, -0.8f, across / width) * ramp(0.9f, 0.4f, up);
            return ColorLerp(breed.ear, WHITE, breed.earHair * hair);
        }
    }
    if (point.z < 1) return breed.head(point);

    // The eyes, tilted up slightly at the outer corners.
    const Vector2 centre = {1.2f, 1.5f}, radius = {0.8f, 0.82f};
    float x = (side - centre.x) / radius.x;
    float y = (point.y - centre.y - (side - centre.x) * 0.16f) / radius.y;
    if (eyesClosed) {
        if (fabsf(x) < 0.95f && fabsf(y - (x * x * 0.45f - 0.4f)) < 0.13f) return breed.eyeLine;
    } else if (x * x + y * y < 1) {
        // Light comes from one side, so this isn't mirrored.
        Vector2 glint = {(point.x - (point.x < 0 ? -centre.x : centre.x)) / radius.x, y};
        bool shines = Vector2Distance(glint, {0.24f, 0.36f}) < 0.25f ||
                      Vector2Distance(glint, {-0.28f, -0.4f}) < 0.13f;
        return eyeColor(breed, point.x < 0 ? breed.left : breed.right, x, y, shines);
    }

    if (point.z < 2.4f) return breed.head(point);
    if (point.y < 1.02f && point.y > 0.62f && side < (point.y - 0.56f) * 0.95f) return breed.nose;
    Vector2 front = {side, point.y};
    if (nearLine(front, {0, 0.65f}, {0, 0.35f}, 0.06f) ||
        nearLine(front, {0, 0.35f}, {0.3f, 0.12f}, 0.07f) ||
        nearLine(front, {0.3f, 0.12f}, {0.66f, 0.24f}, 0.07f))
        return MOUTH;
    return breed.head(point);
}

static MeshData buildHead(const CatBreed &breed, bool eyesClosed) {
    Sculpture head;
    head.ellipsoid({0, 1.75f, 0.5f}, {2.75f, 2.25f, 2.4f}, 0);
    for (float side : {-1.0f, 1.0f}) {
        head.ellipsoid({side * 1.45f, 0.75f, 0.8f}, {1.75f * breed.cheeks, 1.35f * breed.cheeks, 1.65f}, 0.8f);
        head.limb({side * 1.65f, 3.0f, 0.3f}, {side * 2.25f, 3 + 2.1f * breed.earHeight, 0.2f}, 1.15f * breed.earWidth, 0.12f, 0.35f, 0.5f / breed.earWidth);
    }
    head.ellipsoid({0, 1.1f, 2.3f}, {0.8f, 0.8f, 0.75f}, 0.6f);
    for (float side : {-1.0f, 1.0f})
        head.ellipsoid({side * 0.48f, 0.42f, 2.7f}, {0.78f, 0.58f, 0.62f}, 0.3f);
    head.ellipsoid({0, -0.05f, 2.45f}, {0.62f, 0.42f, 0.6f}, 0.3f);
    head.ellipsoid({0, 0.86f, 3.1f}, {0.32f, 0.2f, 0.22f}, 0.15f);

    MeshData mesh;
    head.addTo(mesh, 0.09f * breed.detail, [&](Vector3 point) { return paintHead(breed, point, eyesClosed); });
    // Short around the face and on the ears, longest on the cheeks.
    head.addFurTo(mesh, 0.38f * breed.detail, breed.head, [&](Vector3 point) {
        float side = fabsf(point.x);
        float cheek = ramp(1.2f, 2.6f, side) * ramp(2.6f, 0.8f, point.y);
        float length = (0.3f + 1.2f * cheek) * ramp(2.0f, 0.9f, point.z) * breed.fur;
        if (point.y > 3.4f && side > 0.9f) length = point.z > 0.3f ? 0 : 0.2f;
        return lean({point.x * 0.5f, -0.7f, -0.8f}, length);
    });
    for (float side : {-1.0f, 1.0f})
        for (float row : {-1.0f, 0.0f, 1.0f})
            addWhisker(mesh, {side * 0.9f, 0.45f + row * 0.14f, 3.1f},
                       {side * 3.7f, 0.5f + row * 0.65f, 2.7f}, breed.whisker);
    for (size_t i = 1; i < mesh.vertices.size(); i += 3) mesh.vertices[i] += NECK;
    return mesh;
}

static MeshData buildBody(const CatBreed &breed) {
    const float width = breed.width;
    Sculpture body;
    body.ellipsoid({0, 1.6f, -2.6f}, {2.2f * width, 2.2f * width, 2.1f}, 0);
    body.ellipsoid({0, 1.3f, 0}, {2.2f * width, 2.15f * width, 3.3f}, 1.5f);
    body.ellipsoid({0, 1.6f, 2.5f}, {2.05f * width, 2.3f * width, 1.7f}, 1.5f);
    body.limb({0, 2.7f, 2.7f}, {0, 4.9f, 4.1f}, 1.8f * width, 1.8f * width, 1.2f);

    MeshData mesh;
    body.addTo(mesh, 0.25f * breed.detail, breed.body);
    // Longest on the chest and the belly.
    body.addFurTo(mesh, 0.45f * breed.detail, breed.body, [&](Vector3 point) {
        float chest = ramp(2.2f, 3.8f, point.z) * ramp(5, 3, point.y);
        float belly = ramp(2.2f, 0, point.y);
        return lean({0, -1, -0.35f * (1 - chest)}, (0.7f + 0.75f * fmaxf(chest, belly)) * breed.fur);
    });
    return mesh;
}

static MeshData buildTail(const CatBreed &breed) {
    // Droops a little, then lifts at the tip.
    Sculpture tail;
    const int joints = 9;
    auto point = [](float along) {
        return Vector3{0, -0.9f * sinf(along * PI) + 0.9f * along * along, 0.8f - along * 6.4f};
    };
    auto radius = [&](float along) {
        return (0.65f + 0.4f * sinf(along * 2.6f) - 0.4f * along * along) * breed.tail;
    };
    for (int i = 0; i < joints; i++) {
        float from = (float)i / joints, to = (float)(i + 1) / joints;
        tail.limb(point(from), point(to), radius(from), radius(to), 0.3f);
    }
    MeshData mesh;
    tail.addTo(mesh, 0.18f * breed.detail, breed.tailCoat);
    tail.addFurTo(mesh, 0.32f * breed.detail, breed.tailCoat, [&](Vector3 point) {
        return lean({0, -0.25f, -1}, (1.15f - 0.3f * ramp(-3, -6, point.z)) * breed.tailFur);
    });
    return mesh;
}

// Furry down to the wrist, with a smooth paw below. `knee` moves the middle of
// the leg forwards, which gives the back legs their hock.
static MeshData buildLeg(const CatBreed &breed, float thickness, float knee) {
    thickness *= breed.width;
    Sculpture leg;
    leg.floor = -LEG_LENGTH;
    leg.ellipsoid({0, -0.6f, knee * 0.4f}, {thickness, 1.7f, thickness * 1.2f}, 0);
    leg.limb({0, -1.6f, knee}, {0, -3.1f, -knee * 0.8f}, 0.85f, 0.66f, 0.7f);
    leg.limb({0, -3.1f, -knee * 0.8f}, {0, 0.6f - LEG_LENGTH, 0}, 0.66f, 0.66f, 0.3f);
    leg.ellipsoid({0, 0.42f - LEG_LENGTH, 0.4f}, {0.95f, 0.66f, 1.1f}, 0.4f);

    auto paint = [&](Vector3 point) {
        PawPart part = pawPart(point, LEG_LENGTH);
        return part == PawPart::Pad ? breed.ear : part == PawPart::ToeGap ? breed.toes : breed.leg(point);
    };
    MeshData mesh;
    leg.addTo(mesh, 0.13f * breed.detail, paint);
    leg.addFurTo(mesh, 0.32f * breed.detail, breed.leg, [&](Vector3 point) {
        return lean({0, -1, -0.2f}, 0.6f * breed.fur * ramp(0.7f - LEG_LENGTH, 1.8f - LEG_LENGTH, point.y));
    });
    return mesh;
}

CharacterShape catShape(const CatBreed &breed) {
    return {RIG, Surface::Smooth, buildBody(breed), buildHead(breed, false), buildHead(breed, true),
            buildTail(breed), buildLeg(breed, 0.95f, 0), buildLeg(breed, 1.15f, 0.4f)};
}
