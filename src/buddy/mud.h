#pragma once

#include "raylib.h"

#include <vector>

struct Clod {
    Vector3 position;
    Vector3 velocity;
    float size;
    float spin;
    float restTime;  // seconds since it landed
};

struct Mud {
    Material material;
    Mesh cube;
    std::vector<Clod> clods;
    float throwTimer;
};

Mud loadMud();
void unloadMud(Mud &mud);
void throwMud(Mud &mud, float yaw, float dt);
void updateMud(Mud &mud, Vector3 shift, float dt);
void drawMud(const Mud &mud);
