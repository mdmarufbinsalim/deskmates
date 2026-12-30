#include "characters/character.h"
#include "characters/quadruped.h"

const Color FUR = {150, 155, 170, 255};
const Color STRIPE = {95, 98, 115, 255};
const Color EYE = {120, 220, 110, 255};

static Mesh buildHead(bool eyesClosed) {
    VoxelPart part;
    part.box(-4, 0, 0, 8, 6, 6, FUR);
    for (int x : {-3, -1, 0, 2}) part.box(x, 5, 1, 1, 1, 5, STRIPE);
    for (int x : {-4, 3}) part.box(x, 2, 1, 1, 1, 3, STRIPE);
    part.box(-2, 0, 5, 4, 2, 2, WHITE);
    part.box(-1, 1, 6, 2, 1, 1, ROSE);
    if (eyesClosed) {
        for (int x : {-3, 1}) part.box(x, 2, 5, 2, 1, 1, DARK);
    } else {
        for (int x : {-3, 1}) part.box(x, 2, 5, 2, 2, 1, EYE);
        for (int x : {-2, 1}) part.box(x, 2, 5, 1, 2, 1, DARK);
    }
    addPointedEars(part, FUR, FUR);
    return part.build();
}

static CharacterModel loadModel() {
    VoxelPart body, tail, leg;

    body.box(-3, 0, -5, 6, 5, 10, FUR);
    for (int z : {-4, -2, 0, 2}) body.box(-3, 2, z, 6, 3, 1, STRIPE);
    body.box(-2, 0, -4, 4, 1, 9, WHITE);
    body.box(-2, 0, 4, 4, 3, 1, WHITE);

    tail.box(-1, -1, -11, 2, 2, 12, FUR);
    for (int z : {-4, -7}) tail.box(-1, -1, z, 2, 2, 1, STRIPE);
    tail.box(-1, -1, -11, 2, 2, 2, STRIPE);

    leg.box(-1, -4, -1, 2, 5, 2, FUR);
    leg.box(-1, -4, -1, 2, 1, 2, WHITE);

    return {QUADRUPED_RIG, loadVoxelMaterial(), body.build(), buildHead(false), buildHead(true),
            tail.build(), leg.build(), leg.build()};
}

Character tabbyCat() {
    return {"tabby", "Smokey", "Tabby cat", {129, 150, 255, 255}, loadModel, animateQuadruped, 100, 300, {1.1f, 2.0f, 0.3f},
            {Action::Walk, Action::Walk, Action::Run, Action::Idle, Action::Sit, Action::Groom,
             Action::Groom, Action::Scratch, Action::Scratch, Action::Stretch, Action::Sleep, Action::Sleep},
            11.6f};
}
