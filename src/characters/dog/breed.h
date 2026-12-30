#pragma once

#include "characters/character.h"

// What sets one furry dog apart from another. Points are in the space of the part,
// see the shapes in breed.cpp.
struct DogBreed {
    float scale = 1.3f;
    float girth = 1;  // thickness of the body
    float legs = 1;  // thickness of the legs
    float muzzle = 1;  // length
    float earHeight = 0;  // of upright ears, 0 for ears that hang
    float earWidth = 1;
    float headFur = 1;  // lengths, 1 is like a golden retriever
    float bodyFur = 1;
    float feathers = 1;  // the longer hair on the chest, the belly and the legs
    Color ear, earLining;
    Color iris;
    Color closedEye = {52, 34, 30, 255};
    Color toes;
    // The colour of the coat at a point.
    Color (*head)(Vector3 point);
    Color (*body)(Vector3 point);
    Color (*leg)(Vector3 point);
    MeshData (*tail)();
};

CharacterShape dogShape(const DogBreed &breed);

// Carried over the back in a ring.
MeshData curledTail(float thickness, float fur, Color (*paint)(Vector3 point));
// Hangs down and lifts at the tip.
MeshData hangingTail(float thickness, float fur, Color (*paint)(Vector3 point));
