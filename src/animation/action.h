#pragma once

enum class Action {
    Idle, Walk, Run, Sit, Sleep, Hop,
    Pounce, Stretch, Groom, Dig, ChaseTail,
    Wave, Dance, Twirl,
};

const int ACTION_COUNT = (int)Action::Twirl + 1;

const float POUNCE_CROUCH_TIME = 0.9f;
const float POUNCE_LEAP_TIME = 0.6f;
const float HOP_TIME = 0.5f;

enum ActionFlags : unsigned {
    MOVES_TO_TARGET = 1 << 0,
    ENDS_ON_ARRIVAL = 1 << 1,
    SPINS = 1 << 2,
    EYES_CLOSED = 1 << 3,
};

struct ActionInfo {
    const char *label;
    int icon;  // Lucide codepoint
    float minSeconds, maxSeconds;
    unsigned flags;

    bool has(ActionFlags flag) const { return flags & flag; }
};

const ActionInfo &actionInfo(Action action);
