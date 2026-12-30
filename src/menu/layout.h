#pragma once

#include "menu/menu.h"
#include "raymath.h"

// Shared by the menu's logic and its drawing. Distances are from the centre.
const float RING_INNER = 96, RING_OUTER = 150;
const float DOCK_INNER = 156, DOCK_OUTER = MENU_RADIUS;
const float ACTION_DISTANCE = (RING_INNER + RING_OUTER) / 2;
const float DOCK_DISTANCE = (DOCK_INNER + DOCK_OUTER) / 2;
const float DOCK_STEP = 21;  // degrees between portraits
const int TEXT_SIZE = 13, ICON_SIZE = 20;

inline Vector2 onCircle(float degrees, float distance) {
    return {cosf(degrees * DEG2RAD) * distance, sinf(degrees * DEG2RAD) * distance};
}
