#include "characters/cat/breed.h"
#include "characters/furry.h"

// Silver on top, where the light catches the short coat.
static Color paint(Vector3 point) {
    return ColorLerp({126, 142, 168, 255}, {150, 165, 190, 255}, ramp(0.5f, 3.5f, point.y));
}

static CharacterShape buildShape() {
    CatBreed breed;
    breed.width = 0.92f;
    breed.cheeks = 0.95f;
    breed.earHeight = 1.18f;
    breed.tail = 0.72f;
    breed.fur = 0.45f;
    breed.tailFur = 0.4f;
    breed.left = breed.right = {{30, 146, 84, 255}, {142, 236, 140, 255}};
    breed.ear = {206, 180, 190, 255};
    breed.nose = {106, 104, 124, 255};
    breed.toes = {96, 108, 132, 255};
    breed.head = breed.body = breed.leg = breed.tailCoat = paint;
    return catShape(breed);
}

Character russianBlue() {
    return {"russian-blue", "Anya", "Russian Blue", {126, 206, 160, 255}, buildShape, animateFeline,
            100, 320, {0.4f, 1.8f, 0.3f}, 14.6f};
}
