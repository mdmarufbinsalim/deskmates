#include "characters/character.h"
#include "characters/quadruped.h"

const Color FUR = {232, 178, 95, 255};
const Color LIGHT = {250, 215, 150, 255};
const Color EAR = {200, 135, 60, 255};
const Color COLLAR = {215, 50, 55, 255};

static Mesh buildHead(bool eyesClosed) {
    VoxelPart part;
    part.box(-4, 0, 0, 8, 6, 6, FUR);
    part.box(-3, 6, 1, 6, 1, 4, FUR);
    part.box(-4, 0, 4, 8, 2, 2, LIGHT);
    part.box(-2, 0, 6, 4, 3, 3, LIGHT);
    part.box(-1, 2, 8, 2, 1, 1, DARK);
    for (int x : {-3, 2}) part.box(x, 3, 5, 1, eyesClosed ? 1 : 2, 1, DARK);
    for (int x : {-5, 4}) {
        part.box(x, 1, 1, 1, 5, 3, EAR);
        part.box(x, 0, 2, 1, 1, 2, EAR);
    }
    return part.build();
}

static CharacterModel loadModel() {
    VoxelPart body, tail, leg;

    body.box(-3, 0, -5, 6, 5, 10, FUR);
    body.box(-3, 0, -4, 6, 1, 7, LIGHT);
    body.box(-2, -1, -2, 4, 1, 4, LIGHT);
    body.box(-3, 0, 3, 6, 5, 1, COLLAR);
    body.box(-2, 0, 4, 4, 4, 2, LIGHT);

    // Feathered tail: golden on top, long pale fur hanging below.
    tail.box(-1, 0, -8, 2, 1, 9, FUR);
    tail.box(-1, -1, -9, 2, 1, 10, FUR);
    tail.box(-1, -2, -8, 2, 1, 6, LIGHT);
    tail.box(-1, -3, -7, 2, 1, 4, LIGHT);

    leg.box(-1, -4, -1, 2, 5, 2, FUR);
    leg.box(-1, -4, -1, 2, 1, 2, LIGHT);

    return {QUADRUPED_RIG, loadVoxelMaterial(), body.build(), buildHead(false), buildHead(true),
            tail.build(), leg.build(), leg.build()};
}

Character pixelDog() {
    return {"pixel-dog", "Toffee", "Pixel dog", {245, 180, 60, 255}, loadModel, animateQuadruped, 140, 360, {0.8f, 13.0f, 0.6f},
            {Action::Walk, Action::Walk, Action::Run, Action::Run, Action::Idle, Action::Sit,
             Action::Dig, Action::Dig, Action::ChaseTail, Action::ChaseTail, Action::Sleep}};
}
