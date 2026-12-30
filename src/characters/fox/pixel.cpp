#include "characters/character.h"
#include "characters/quadruped.h"

const Color FUR = {240, 125, 45, 255};
const Color CREAM = {255, 240, 220, 255};

static Mesh buildHead(bool eyesClosed) {
    VoxelPart part;
    part.box(-4, 0, 0, 8, 6, 6, FUR);
    part.box(-4, 0, 3, 8, 2, 3, CREAM);
    part.box(-2, 0, 6, 4, 2, 2, CREAM);
    part.box(-1, 1, 6, 2, 1, 1, FUR);
    part.box(-1, 1, 7, 2, 1, 1, DARK);
    for (int x : {-3, 2}) part.box(x, 2, 5, 1, eyesClosed ? 1 : 2, 1, DARK);
    addPointedEars(part, FUR, DARK);
    return part.build();
}

static CharacterModel loadModel() {
    VoxelPart body, tail, leg;

    body.box(-3, 0, -5, 6, 5, 10, FUR);
    body.box(-2, 0, -4, 4, 1, 9, CREAM);
    body.box(-2, 0, 4, 4, 4, 2, CREAM);

    tail.box(-1, -1, -2, 2, 2, 3, FUR);
    tail.box(-2, -2, -7, 4, 4, 5, FUR);
    tail.box(-2, -2, -9, 4, 4, 2, CREAM);
    tail.box(-1, -1, -10, 2, 2, 1, CREAM);

    leg.box(-1, -4, -1, 2, 5, 2, FUR);
    leg.box(-1, -4, -1, 2, 2, 2, DARK);

    return {QUADRUPED_RIG, loadVoxelMaterial(), body.build(), buildHead(false), buildHead(true),
            tail.build(), leg.build(), leg.build()};
}

Character pixelFox() {
    return {"pixel-fox", "Rusty", "Pixel fox", {255, 138, 61, 255}, loadModel, animateQuadruped, 130, 340, {0.5f, 6.0f, 0.45f},
            {Action::Walk, Action::Walk, Action::Run, Action::Run, Action::Idle, Action::Sit,
             Action::Pounce, Action::Pounce, Action::Sleep}};
}
