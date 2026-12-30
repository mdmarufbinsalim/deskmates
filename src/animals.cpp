#include "model.h"
#include "voxel.h"

const Color DARK = {55, 38, 38, 255};
const Color CREAM = {255, 240, 220, 255};
const Color ROSE = {245, 165, 150, 255};

// Limbs sit just inside the body so the surfaces don't flicker against each other.
const Rig FOUR_LEGS = {4, 1, {0, 3.5f, 3.5f}, {0, 3.5f, -5},
                       {{1.9f, 0, 3}, {-1.9f, 0, 3}, {1.9f, 0, -3.5f}, {-1.9f, 0, -3.5f}}};

static void addEars(VoxelPart &part, Color fur, Color tip) {
    part.box(-4, 6, 2, 3, 1, 2, fur);
    part.box(-4, 7, 2, 2, 1, 2, fur);
    part.box(-4, 8, 2, 1, 1, 2, tip);
    part.box(1, 6, 2, 3, 1, 2, fur);
    part.box(2, 7, 2, 2, 1, 2, fur);
    part.box(3, 8, 2, 1, 1, 2, tip);
    for (int x : {-3, 2}) part.box(x, 6, 3, 1, 1, 1, ROSE);
}

static Mesh foxHead(bool eyesClosed) {
    const Color FUR = {240, 125, 45, 255};
    VoxelPart part;
    part.box(-4, 0, 0, 8, 6, 6, FUR);
    part.box(-4, 0, 3, 8, 2, 3, CREAM);
    part.box(-2, 0, 6, 4, 2, 2, CREAM);
    part.box(-1, 1, 6, 2, 1, 1, FUR);
    part.box(-1, 1, 7, 2, 1, 1, DARK);
    for (int x : {-3, 2}) part.box(x, 2, 5, 1, eyesClosed ? 1 : 2, 1, DARK);
    addEars(part, FUR, DARK);
    return part.build();
}

CharacterModel loadFox() {
    const Color FUR = {240, 125, 45, 255};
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

    return {FOUR_LEGS, loadVoxelMaterial(), body.build(), foxHead(false), foxHead(true),
            tail.build(), leg.build(), leg.build()};
}

static Mesh catHead(bool eyesClosed) {
    const Color FUR = {150, 155, 170, 255};
    const Color STRIPE = {95, 98, 115, 255};
    const Color EYE = {120, 220, 110, 255};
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
    addEars(part, FUR, FUR);
    return part.build();
}

CharacterModel loadCat() {
    const Color FUR = {150, 155, 170, 255};
    const Color STRIPE = {95, 98, 115, 255};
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

    return {FOUR_LEGS, loadVoxelMaterial(), body.build(), catHead(false), catHead(true),
            tail.build(), leg.build(), leg.build()};
}

static Mesh retrieverHead(bool eyesClosed) {
    const Color FUR = {232, 178, 95, 255};
    const Color LIGHT = {250, 215, 150, 255};
    const Color EAR = {200, 135, 60, 255};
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

CharacterModel loadDog() {
    const Color FUR = {232, 178, 95, 255};
    const Color LIGHT = {250, 215, 150, 255};
    const Color COLLAR = {215, 50, 55, 255};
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

    return {FOUR_LEGS, loadVoxelMaterial(), body.build(), retrieverHead(false), retrieverHead(true),
            tail.build(), leg.build(), leg.build()};
}
