#pragma once

#include "buddy/mud.h"
#include "buddy/scratch_post.h"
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
    ScratchPost scratchPost;
    bool held;  // stays at holdSpot while the menu is open
    Vector2 holdSpot;  // also follows the cursor while carried
    bool napping;  // sleeps at napSpot until woken
    Vector2 napSpot;
    float swing, swingSpeed;  // radians, around the grip
    float stretch, stretchSpeed;  // 0 is the normal height, 0.5 half as much again
};

Buddy createBuddy(const Character &character);
void startAction(Buddy &buddy, Action action);
void updateBuddy(Buddy &buddy, float dt);

// Until it is dropped, the buddy stays exactly at holdSpot.
void pickUp(Buddy &buddy);
void dropToSleep(Buddy &buddy, Vector2 spot);
void wake(Buddy &buddy);

void drawBuddy(const Buddy &buddy, const CharacterModel &model, RenderTexture2D canvas);

// Shows the drawn canvas, swinging and stretching.
void showBuddy(const Buddy &buddy, const CharacterModel &model, RenderTexture2D canvas,
               Vector2 centre);

// Distance in pixels from the buddy's position to a point of its model.
Vector2 screenOffset(Vector3 point);
Vector2 gripOffset(const Buddy &buddy, const CharacterModel &model);
