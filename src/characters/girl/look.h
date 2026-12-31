#pragma once

#include "characters/character.h"
#include "characters/furry.h"
#include "graphics/sculpture.h"

// Part of the clothes around an arm or a leg, from `start` down to `end`.
struct Garment {
    float start = 0, end = 0;  // no garment without an end
    float topGap = 0, endGap = 0;  // how far it stands off the skin
    Color (*paint)(Vector3 point) = nullptr;
};

// What sets one girl apart from another. Points are in the space of the part, see
// the shapes in look.cpp.
struct GirlLook {
    Color skin = {255, 226, 208, 255};
    Color irisTop, irisBottom;
    Color hair, shine;
    float gap = 0.07f;  // how far the top stands off the body
    Color (*top)(Vector3 point);  // the body from the hips to the neck, skin included
    float hem = 0.5f;  // how far the top hangs down from the hips
    Garment sleeve, leg;
    Garment skirt;  // split between the legs, so that it falls over them when they move
    Color shoe, sole;
    float boot = 0;  // height of the shaft
    void (*addHair)(Sculpture &hair);  // moves with the head
    void (*addLongHair)(Sculpture &hair);  // hangs down from the neck and swings
    void (*addDetails)(MeshData &body) = nullptr;  // such as a bow
    void (*addToHead)(MeshData &head) = nullptr;  // such as ribbons
};

CharacterShape girlShape(const GirlLook &look);

// The hair that covers the skull.
void addCap(Sculpture &hair);
// A lock of hair that ends in a point.
void addLock(Sculpture &hair, Vector3 root, Vector3 middle, Vector3 tip, float thickness);
// Locks over the forehead, from one temple to the other.
void addFringe(Sculpture &hair, float height);
// Two loops, a knot and two ends.
void addBow(MeshData &mesh, Vector3 centre, float size, Color color);

// Where cloth folds around the body, from 0 to 1.
float pleat(Vector3 point, float count);
