#include "characters/dog/breed.h"
#include "characters/furry.h"
#include "graphics/sculpture.h"

const Color COAT = {232, 170, 98, 255};
const Color DEEP = {204, 130, 64, 255};
const Color CREAM = {252, 226, 182, 255};
const Color EAR = {198, 122, 60, 255};

// Pale around the muzzle and the eyes, darker over the top.
static Color paintHead(Vector3 point) {
    float pale = fmaxf(ramp(1.6f, 3.2f, point.z) * 0.6f, ramp(1.2f, -0.2f, point.y) * 0.8f);
    Color coat = ColorLerp(COAT, DEEP, 0.55f * ramp(2.6f, 3.8f, point.y) * ramp(1.8f, 0.4f, point.z));
    return ColorLerp(coat, CREAM, pale);
}

// Dark along the back, pale on the chest, the belly and the seat.
static Color paintBody(Vector3 point) {
    float wave = 0.12f * sinf(point.z * 2.6f + point.y * 1.7f) + 0.08f * sinf(point.x * 4 - point.z * 5);
    float back = ramp(1.8f, 3.6f, point.y) * ramp(4.2f, 2.8f, point.z);
    float pale = fmaxf(ramp(1.2f, -0.2f, point.y), ramp(-3.6f, -4.7f, point.z) * ramp(3.2f, 2, point.y));
    pale = fmaxf(pale, 0.75f * ramp(3.2f, 4.4f, point.z) * ramp(5, 3, point.y));
    return ColorLerp(ColorLerp(COAT, DEEP, Clamp(back + wave, 0, 1)), CREAM, Clamp(pale + wave * 0.5f, 0, 1));
}

static float tailHeight(float z) {
    float along = ramp(0.8f, -5.6f, z);
    return -0.35f * sinf(along * PI) + 0.9f * along * along;
}

static Color paintTail(Vector3 point) {
    float below = tailHeight(point.z) - point.y;
    return ColorLerp(DEEP, CREAM, ramp(-0.35f, 0.35f, below + 0.25f * ramp(-3, -6, point.z)));
}

static MeshData buildTail() {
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
    return mesh;
}

static Color paintLeg(Vector3 point) {
    float down = ramp(-1.5f, -4, point.y);
    return ColorLerp(COAT, CREAM, fmaxf(0.75f * down, 0.8f * ramp(-0.2f, -0.9f, point.z)));
}

static CharacterShape buildShape() {
    DogBreed breed;
    breed.ear = EAR;
    breed.iris = {122, 72, 36, 255};
    breed.toes = {196, 158, 112, 255};
    breed.head = paintHead;
    breed.body = paintBody;
    breed.leg = paintLeg;
    breed.tail = buildTail;
    return dogShape(breed);
}

Character goldenRetriever() {
    return {"dog", "Biscuit", "Golden retriever", {245, 180, 60, 255}, buildShape, animateFeline,
            140, 360, {0.15f, 13.0f, 0.6f}};
}
