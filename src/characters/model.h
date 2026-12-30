#pragma once

#include "animation/pose.h"
#include "raylib.h"

// Where each part attaches to the body.
struct Rig {
    float hipHeight;
    float scale;
    Vector3 head, tail;
    Vector3 limbs[4];  // same order as Pose::limbs
    float headSize = 6;  // frames the portrait
};

struct CharacterModel {
    Rig rig;
    Material material;
    Mesh body, head, headEyesClosed, tail, frontLimb, backLimb;
};

void unloadCharacter(CharacterModel &model);
void drawCharacter(const CharacterModel &model, const Pose &pose, float yaw, bool eyesClosed);

// The back of the neck, where the character is picked up.
Vector3 gripPoint(const CharacterModel &model, const Pose &pose, float yaw);
