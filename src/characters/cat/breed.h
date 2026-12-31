#pragma once

#include "characters/character.h"

struct Iris {
    Color top, bottom;
};

// What sets one furry cat apart from another. Points are in the space of the part,
// see the shapes in breed.cpp.
struct CatBreed {
    float width = 1;  // of the body and the legs
    float cheeks = 1;
    float earHeight = 1;
    float earWidth = 1;
    float tail = 1;  // thickness
    float fur = 1;  // lengths, 1 is like the white cat
    float tailFur = 1;
    float pupil = 1;  // size
    float earHair = 0;  // how much pale hair grows in the ears
    float detail = 1;  // size of the triangles, smaller for fine markings
    Iris left, right;  // as seen from the front
    Color ear = {248, 176, 176, 255};
    Color nose = {240, 138, 146, 255};
    Color toes = {214, 196, 200, 255};
    Color whisker = {176, 176, 194, 255};
    Color eyeLine = {58, 52, 78, 255};
    Color pupilColor = {14, 22, 62, 255};
    // The colour of the coat at a point.
    Color (*head)(Vector3 point);
    Color (*body)(Vector3 point);
    Color (*leg)(Vector3 point);
    Color (*tailCoat)(Vector3 point);
};

CharacterShape catShape(const CatBreed &breed);
