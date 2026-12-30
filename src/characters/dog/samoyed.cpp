#include "characters/dog/breed.h"
#include "characters/furry.h"

static Color paint(Vector3 point) {
    float tint = 0.5f + 0.5f * sinf(point.z * 1.3f + point.y * 0.9f);
    return ColorLerp({255, 254, 251, 255}, {252, 242, 226, 255}, 0.6f * tint);
}

static MeshData buildTail() { return curledTail(1.15f, 1.35f, paint); }

static CharacterShape buildShape() {
    DogBreed breed;
    breed.girth = 1.06f;
    breed.muzzle = 0.86f;
    breed.earHeight = 1.35f;
    breed.earWidth = 1.05f;
    breed.headFur = 1.7f;
    breed.bodyFur = 1.7f;
    breed.feathers = 1.5f;
    breed.ear = {252, 246, 238, 255};
    breed.earLining = {246, 208, 194, 255};
    breed.iris = {74, 46, 36, 255};
    breed.toes = {214, 204, 196, 255};
    breed.head = breed.body = breed.leg = paint;
    breed.tail = buildTail;
    return dogShape(breed);
}

Character samoyed() {
    return {"samoyed", "Misha", "Samoyed", {150, 200, 240, 255}, buildShape, animateFeline,
            120, 320, {0.1f, 10.0f, 0.35f}};
}
