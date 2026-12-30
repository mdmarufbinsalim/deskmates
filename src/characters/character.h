#pragma once

#include "animation/animation.h"
#include "characters/model.h"
#include "raylib.h"

#include <vector>

struct Character {
    const char *name;
    Color accent;
    CharacterModel (*load)();
    Animator animate;
    float walkSpeed;
    float runSpeed;
    TailStyle tail;
    std::vector<Action> habits;  // repeat an action to make it more likely
};
