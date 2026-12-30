#pragma once

#include "characters/character.h"

// What sets one furry fox apart from another. Points are in the space of the part,
// see the shapes in breed.cpp.
struct FoxBreed {
    float girth = 1;
    float earHeight = 1;
    float earTip = 0.3f;  // larger is rounder
    float muzzle = 1;  // length
    float tail = 1;  // thickness
    float fur = 1;  // length, 1 is like the red fox
    Color earLining, earMiddle;
    Color pad, toes, whisker;
    // The colour of the coat at a point. Ears have their own.
    Color (*head)(Vector3 point);
    Color (*ear)(Vector3 point, float up);  // `up` is 1 at the tip
    Color (*body)(Vector3 point);
    Color (*leg)(Vector3 point);
    Color (*tailCoat)(Vector3 point);
};

CharacterShape foxShape(const FoxBreed &breed);
