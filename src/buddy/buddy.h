#pragma once

#include "buddy/ball.h"
#include "buddy/mud.h"
#include "buddy/scratch_post.h"
#include "buddy/screen_marks.h"
#include "buddy/snores.h"
#include "characters/character.h"
#include "raylib.h"

const int VIEW_SIZE = 220;
const float REACH_MARGIN = VIEW_SIZE / 4.0f;  // from the edge of a monitor, keeps it within reach
const Camera3D CAMERA = {{0, 19, 25}, {0, 9, 0}, {0, 1, 0}, 32, CAMERA_ORTHOGRAPHIC};

struct Buddy {
    const Character *character;
    Vector2 position;
    Vector2 target;
    Action action;
    float actionTime;
    float actionLength;
    bool asked;  // the user asked for this action, so following lets it finish
    float yaw;
    float restYaw;
    float stride;
    Pose pose;
    Mud mud;
    ScratchPost scratchPost;
    ScreenMarks screenMarks;
    Ball ball;
    Snores snores;
    Vector2 fetchStart;  // where to bring the ball back to
    bool held;  // stays at holdSpot while the menu is open
    Vector2 holdSpot;  // also follows the cursor while carried
    bool napping;  // sleeps at napSpot until woken
    Vector2 napSpot;
    bool following;  // runs after the cursor
    Vector2 cursor;  // on the whole desktop
    bool cursorSeen;  // otherwise it may have moved on
    float swing, swingSpeed;  // radians, around the grip
    float stretch, stretchSpeed;  // 0 is the normal height, 0.5 half as much again
};

Buddy createBuddy(const Character &character);
void startAction(Buddy &buddy, Action action);
void askFor(Buddy &buddy, Action action);
// The yaw for moving in a direction on the screen.
float facing(Vector2 direction);
// The nearest place at least `margin` away from the edges of the current monitor.
Vector2 fitOnMonitor(Vector2 position, float margin);
void updateBuddy(Buddy &buddy, const CharacterModel &model, float dt);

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
// The way along the ground that covers a distance in pixels.
Vector3 groundOffset(Vector2 pixels);
Vector2 gripOffset(const Buddy &buddy, const CharacterModel &model);
