#pragma once

#include "animation.h"
#include "model.h"
#include "mud.h"
#include "raylib.h"

#include <vector>

const int VIEW_SIZE = 220;
const int SMOOTHING = 2;
const Camera3D CAMERA = {{0, 19, 25}, {0, 9, 0}, {0, 1, 0}, 32, CAMERA_ORTHOGRAPHIC};

struct Character {
    const char *name;
    Color accent;
    CharacterModel (*load)();
    Pose (*animate)(Action action, float time, float stride, const TailStyle &tail);
    float walkSpeed;
    float runSpeed;
    TailStyle tail;
    std::vector<Action> habits;  // repeat an action to make it more likely
};

extern const std::vector<Character> CHARACTERS;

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
