#pragma once

#include "animation/action.h"
#include "animation/pose.h"

struct TailStyle {
    float pitch;
    float wagSpeed;
    float wagSize;
};

// `time` is seconds since the action began, `stride` the angle of the walk cycle.
using Animator = Pose (*)(Action action, float time, float stride, const TailStyle &tail);

// One paw's part in scratching. The paws take turns.
struct Stroke {
    int count;  // begun so far
    float progress;  // 0 with the paw up, 1 with it down
};
const float STROKE_TIME = 0.32f;  // for one paw to rake down
const float SCRATCH_YAW = 2.1f;  // faces what it scratches, slightly away from the viewer
Stroke scratchStroke(float time, int paw);

// Scratching the screen: looks at it first, then rakes it with one paw after the other.
const int SCREEN_STROKES = 3;
const float SCREEN_RAKE_TIME = 0.24f;  // for one paw to come down
// How far one of the strokes has come, from 0 to 1. The left paw has the even ones.
float screenStroke(float time, int stroke);

// Actions a body can't do fall back to idling.
Pose animateQuadruped(Action action, float time, float stride, const TailStyle &tail);
// A quadruped with a supple spine that curls up to sleep.
Pose animateFeline(Action action, float time, float stride, const TailStyle &tail);
// The same, but tilts its head at the viewer when it stands or sits still.
Pose animateCurious(Action action, float time, float stride, const TailStyle &tail);
Pose animateBiped(Action action, float time, float stride, const TailStyle &tail);
