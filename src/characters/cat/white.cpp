#include "characters/cat/breed.h"

static Color paint(Vector3) { return {255, 252, 248, 255}; }

static CharacterShape buildShape() {
    CatBreed breed;
    breed.left = breed.right = {{28, 98, 226, 255}, {112, 214, 255, 255}};
    breed.head = breed.body = breed.leg = breed.tailCoat = paint;
    return catShape(breed);
}

Character whiteCat() {
    return {"cat", "Yuki", "White cat", {96, 165, 255, 255}, buildShape, animateFeline, 100, 300, {0.4f, 2.0f, 0.3f}, 14.6f};
}
