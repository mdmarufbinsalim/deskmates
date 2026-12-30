#pragma once

#include "raylib.h"

// Where each part attaches to the body.
struct Rig {
    float hipHeight;
    float scale;
    Vector3 head, tail;
    Vector3 limbs[4];  // same order as Pose::limbs
};

struct CharacterModel {
    Rig rig;
    Material material;
    Mesh body, head, headEyesClosed, tail, frontLimb, backLimb;
};

// Angles are in radians, distances in voxels.
struct Pose {
    float height;
    float bodyPitch;
    float bodySway;
    float headYaw, headPitch, headDrop;
    float tailYaw, tailPitch;
    float limbs[4];  // front left, front right, back left, back right
    float armRaise[2];  // sideways lift of the front limbs
};

CharacterModel loadFox();
CharacterModel loadCat();
CharacterModel loadDog();
CharacterModel loadGirl();
void unloadCharacter(CharacterModel &model);
void drawCharacter(const CharacterModel &model, const Pose &pose, float yaw, bool eyesClosed);
