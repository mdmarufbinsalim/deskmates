#pragma once

#include "raymath.h"

// Helpers for shaping and painting the furry characters.

// From 0 to 1 as `value` goes from `from` to `to`.
inline float ramp(float from, float to, float value) {
    return Clamp((value - from) / (to - from), 0, 1);
}

// How hair lies: its direction and its length in one vector.
inline Vector3 lean(Vector3 direction, float length) {
    return Vector3Scale(Vector3Normalize(direction), length);
}

inline bool nearLine(Vector2 point, Vector2 from, Vector2 to, float width) {
    Vector2 line = Vector2Subtract(to, from), offset = Vector2Subtract(point, from);
    float along = Clamp(Vector2DotProduct(offset, line) / Vector2LengthSqr(line), 0, 1);
    return Vector2Distance(offset, Vector2Scale(line, along)) < width;
}
