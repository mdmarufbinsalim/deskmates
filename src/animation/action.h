#pragma once

enum class Action {
    Idle, Walk, Run, Sit, Sleep, Hop,
    Pounce, Stretch, Groom, Dig, ChaseTail,
    Wave, Dance, Twirl, Scratch, ScratchScreen,
    Fetch, FetchChase, FetchPick, FetchCarry, FetchDrop,
    Dangle, Drop,
};

const int ACTION_COUNT = (int)Action::Drop + 1;

const float POUNCE_CROUCH_TIME = 0.9f;
const float POUNCE_LEAP_TIME = 0.6f;
const float HOP_TIME = 0.5f;
const float BALL_DROP_TIME = 0.45f;  // the part of FetchDrop with the head down
const float FALL_TIME = 0.2f;  // the first part of Drop

enum ActionFlags : unsigned {
    MOVES_TO_TARGET = 1 << 0,
    ENDS_ON_ARRIVAL = 1 << 1,
    SPINS = 1 << 2,
    EYES_CLOSED = 1 << 3,
    MIRRORED = 1 << 4,  // animated for facing right, swapped when facing left
    KEEPS_FACING = 1 << 5,  // the way it last moved
    FACES_VIEWER = 1 << 6,
};

struct ActionInfo {
    const char *label;
    int icon;  // Lucide codepoint, 0 for actions that are never in the menu
    float minSeconds, maxSeconds;
    unsigned flags;

    bool has(ActionFlags flag) const { return flags & flag; }
};

const ActionInfo &actionInfo(Action action);
