#pragma once

#include "raylib.h"

#include <vector>

// Left by one paw.
struct ScreenMark {
    Vector2 top;  // in pixels from the buddy
    float slant;  // degrees
    float side;  // -1 mirrors it
    float age;
};

// What claws leave on the glass of the screen, in front of everything. It fades.
struct ScreenMarks {
    Texture2D claws;
    std::vector<ScreenMark> marks;
    int strokes;  // seen so far
    float shown;  // 0 to 1, for all of them
};

ScreenMarks loadScreenMarks();
void unloadScreenMarks(ScreenMarks &screen);

// `time` is seconds since the action began, `paws` where the front paws are.
void scratchScreen(ScreenMarks &screen, float time, const Vector2 paws[2]);
// `moved` is how far the buddy went, which leaves the marks behind.
void updateScreenMarks(ScreenMarks &screen, bool inUse, Vector2 moved, float dt);
// `centre` is where the buddy is in the window.
void drawScreenMarks(const ScreenMarks &screen, Vector2 centre);
