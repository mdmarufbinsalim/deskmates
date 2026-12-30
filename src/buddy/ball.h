#pragma once

#include "raylib.h"

// A tennis ball that lies on the desktop, flies across it or is carried.
struct Ball {
    Material material;
    Mesh mesh;
    Vector2 spot;  // the ground below it, in desktop pixels
    float height;  // above the ground
    Quaternion turn;
    float shown;  // 0 to 1
    float grip;  // 0 on the ground, 1 in the mouth
    Vector2 from, landing;
    float flightTime;
};

Ball loadBall();
void unloadBall(Ball &ball);

void throwBall(Ball &ball, Vector2 landing, float seconds);
// `time` is seconds since it was thrown.
void flyBall(Ball &ball, float time);
// Hops on the spot, lower each time.
void bounceBall(Ball &ball, float time, float height);
void updateBall(Ball &ball, bool inUse, bool gripped, float dt);

// Both places are relative to the buddy.
void drawBall(const Ball &ball, Vector3 ground, Vector3 mouth);
