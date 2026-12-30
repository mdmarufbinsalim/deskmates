#pragma once

#include "raylib.h"

// Letters that float up from the head of a sleeper.
struct Snores {
    Texture2D letter;
    float time;
    float shown;  // 0 to 1
    Vector2 head;  // the top of it, in pixels from the buddy
    float side;  // 1 when they drift to the right, -1 to the left
};

Snores loadSnores();
void unloadSnores(Snores &snores);

void updateSnores(Snores &snores, bool asleep, Vector2 head, float side, float dt);
void drawSnores(const Snores &snores);
