#pragma once

#include "buddy/mud.h"
#include "characters/character.h"
#include "raylib.h"

const int VIEW_SIZE = 220;
const Camera3D CAMERA = {{0, 19, 25}, {0, 9, 0}, {0, 1, 0}, 32, CAMERA_ORTHOGRAPHIC};

struct Buddy {
    const Character *character;
    Vector2 position;
    Vector2 target;
    Action action;
    float actionTime;
    float actionLength;
    float yaw;
    float restYaw;
    float stride;
    Pose pose;
    Mud mud;
    bool held;  // stays at holdSpot while the menu is open
    Vector2 holdSpot;
};

Buddy createBuddy(const Character &character);
void startAction(Buddy &buddy, Action action);
void updateBuddy(Buddy &buddy, float dt);
void drawBuddy(const Buddy &buddy, const CharacterModel &model, RenderTexture2D canvas);
