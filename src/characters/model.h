#pragma once

#include "animation/pose.h"
#include "graphics/mesh.h"
#include "raylib.h"

// Where each part attaches to the body.
struct Rig {
    float hipHeight;
    float scale;
    Vector3 head, tail;
    Vector3 limbs[4];  // same order as Pose::limbs
    float headSize = 6;  // frames the portrait
    Vector3 mouth = {};  // where it holds a ball, from the joint of the head
    float elbow = 0, knee = 0;  // how far down the limb they are, 0 without
};

enum class Surface { Voxels, Smooth, Drawn };

// Made without the graphics card, so that any thread can do it.
struct CharacterShape {
    Rig rig;
    Surface surface;
    MeshData body, head, headEyesClosed, tail, frontLimb, backLimb;
};

struct CharacterModel {
    Rig rig;
    Surface surface;
    Material material;
    Mesh body, head, headEyesClosed, tail, frontLimb, backLimb;
    Vector3 headTop;  // from the joint of the head
};

CharacterModel loadCharacter(CharacterShape shape);
void unloadCharacter(CharacterModel &model);
void drawCharacter(const CharacterModel &model, const Pose &pose, float yaw, bool eyesClosed);

// The back of the neck, where the character is picked up.
Vector3 gripPoint(const CharacterModel &model, const Pose &pose, float yaw);
Vector3 headTop(const CharacterModel &model, const Pose &pose, float yaw);
// The end of a front leg, 0 for the left one.
Vector3 pawPoint(const CharacterModel &model, const Pose &pose, float yaw, int paw);
Vector3 mouthPoint(const CharacterModel &model, const Pose &pose, float yaw);
