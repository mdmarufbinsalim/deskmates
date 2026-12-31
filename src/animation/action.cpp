#include "animation/action.h"

#include <cmath>

const float TRAVEL_LIMIT = 60;  // travelling normally ends on arrival
const float POUNCE_TIME = POUNCE_CROUCH_TIME + POUNCE_LEAP_TIME;

// In the order of the Action enum.
static const ActionInfo ACTIONS[] = {
    {"Look around", 0xe0ba, 3, 6, 0},
    {"Walk", 0xe3b9, TRAVEL_LIMIT, TRAVEL_LIMIT, MOVES_TO_TARGET | ENDS_ON_ARRIVAL},
    {"Run", 0xe1b4, TRAVEL_LIMIT, TRAVEL_LIMIT, MOVES_TO_TARGET | ENDS_ON_ARRIVAL},
    {"Sit", 0xe2c0, 3, 6, 0},
    {"Sleep", 0xe11e, 10, 20, EYES_CLOSED | MIRRORED},
    {"Jump", 0xe04a, HOP_TIME, HOP_TIME, 0},
    {"Pounce", 0xe0ac, POUNCE_TIME, POUNCE_TIME, MOVES_TO_TARGET},
    {"Stretch", 0xe1c6, 2.5f, 2.5f, EYES_CLOSED},
    {"Groom", 0xe412, 3, 6, 0},
    {"Dig", 0xe15d, 3, 6, 0},
    {"Chase tail", 0xe145, 3, 6, SPINS},
    {"Wave", 0xe1d7, 3, 6, 0},
    {"Dance", 0xe122, 3, 6, 0},
    {"Twirl", 0xe1b0, 3, 6, SPINS},
    {"Scratch", 0xe4f5, 5, 9, MIRRORED},
    {"Scratch screen", 0xe11d, 6.8f, 6.8f, FACES_VIEWER},
    {"Fetch", 0xe8b6, 1.3f, 1.3f, 0},
    {"Chase ball", 0, TRAVEL_LIMIT, TRAVEL_LIMIT, MOVES_TO_TARGET | ENDS_ON_ARRIVAL},
    {"Pick up ball", 0, 0.5f, 0.5f, KEEPS_FACING},
    {"Carry ball", 0, TRAVEL_LIMIT, TRAVEL_LIMIT, MOVES_TO_TARGET | ENDS_ON_ARRIVAL},
    {"Drop ball", 0, 0.8f, 0.8f, 0},
    {"Dangle", 0, INFINITY, INFINITY, 0},
    {"Drop", 0, 0.6f, 0.6f, 0},
};
static_assert(sizeof(ACTIONS) / sizeof(ACTIONS[0]) == ACTION_COUNT, "every action needs a row");

const ActionInfo &actionInfo(Action action) {
    return ACTIONS[(int)action];
}
