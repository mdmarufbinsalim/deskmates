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

// Actions a body can't do fall back to idling.
Pose animateQuadruped(Action action, float time, float stride, const TailStyle &tail);
// A quadruped with a supple spine that curls up to sleep.
Pose animateFeline(Action action, float time, float stride, const TailStyle &tail);
Pose animateBiped(Action action, float time, float stride, const TailStyle &tail);
