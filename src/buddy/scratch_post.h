#pragma once

#include "raylib.h"

#include <vector>

struct ClawMark {
    float angle, top;  // where on the column
    float length;  // grows with the stroke
};

// Stands in front of a character that scratches. It keeps its marks.
struct ScratchPost {
    Material material;
    Mesh post, claws, ball;
    std::vector<ClawMark> marks;
    float shown;  // 0 to 1
    float time;  // moves the ball
    float side;  // 1 when it stands on the right, -1 on the left
    int strokes[2];  // seen so far, for each paw
};

ScratchPost loadScratchPost();
void unloadScratchPost(ScratchPost &post);

// `time` is seconds since the scratching began, `top` the height of the highest marks.
void scratch(ScratchPost &post, float time, float side, float top);
void updateScratchPost(ScratchPost &post, bool inUse, float dt);
void drawScratchPost(const ScratchPost &post);
