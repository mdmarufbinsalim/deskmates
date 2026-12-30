#pragma once

#include "animation/animation.h"
#include "characters/model.h"
#include "raylib.h"

#include <vector>

// One variant of a type.
struct Character {
    const char *id;  // for the command line and the settings, keep it as it is
    const char *name;
    const char *kind;  // shown below the name
    Color accent;
    CharacterModel (*load)();
    Animator animate;
    float walkSpeed;
    float runSpeed;
    TailStyle tail;
    std::vector<Action> habits;  // repeat an action to make it more likely
    float scratchTop = 0;  // height of its highest claw marks, if it scratches
};

// Such as a fox. The first variant is the one to start with.
struct CharacterType {
    const char *name;
    std::vector<Character> variants;
};
