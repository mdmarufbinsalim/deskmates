#pragma once

#include "model.h"

enum class Action {
    Idle, Walk, Run, Sit, Sleep, Hop,
    Pounce, Stretch, Groom, Dig, ChaseTail,
    Wave, Dance, Twirl,
};

const float POUNCE_CROUCH_TIME = 0.9f;
const float POUNCE_LEAP_TIME = 0.6f;
const float HOP_TIME = 0.5f;

struct TailStyle {
    float pitch;
    float wagSpeed;
    float wagSize;
};

// `time` is seconds since the action began, `stride` the angle of the walk cycle.
Pose animate(Action action, float time, float stride, const TailStyle &tail);
Pose animateGirl(Action action, float time, float stride, const TailStyle &tail);
Pose blend(const Pose &from, const Pose &to, float amount);
