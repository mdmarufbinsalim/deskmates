#pragma once

#include "menu/menu.h"
#include "raymath.h"

// Shared by the menu's logic and its drawing. Distances are from the centre.
const float RING_INNER = 96, RING_OUTER = 150;
const float ACTION_DISTANCE = (RING_INNER + RING_OUTER) / 2;
const float DOCK_DISTANCE = 184;
const float DOCK_STEP = 21;  // degrees between buttons
const int TEXT_SIZE = 13, TITLE_SIZE = 24, ICON_SIZE = 20;

// The character page.
const float PAGE_RADIUS = 208;
const float BACK_Y = -179;
const float NAME_Y = 46, KIND_Y = 73;  // tops of the text
const float TYPE_Y = 119, TYPE_STEP = 48, TYPES_WIDTH = 270;
const float VARIANT_DISTANCE = 164, VARIANT_STEP = 50;
const int VARIANTS_PER_SIDE = 4;
const float SELECT_Y = 169;

inline Vector2 onCircle(float degrees, float distance) {
    return {cosf(degrees * DEG2RAD) * distance, sinf(degrees * DEG2RAD) * distance};
}
