#include "characters/quadruped.h"

// Limbs sit just inside the body so the surfaces don't flicker against each other.
const Rig QUADRUPED_RIG = {4, 1, {0, 3.5f, 3.5f}, {0, 3.5f, -5},
                           {{1.9f, 0, 3}, {-1.9f, 0, 3}, {1.9f, 0, -3.5f}, {-1.9f, 0, -3.5f}}};

void addPointedEars(VoxelPart &part, Color fur, Color tip) {
    part.box(-4, 6, 2, 3, 1, 2, fur);
    part.box(-4, 7, 2, 2, 1, 2, fur);
    part.box(-4, 8, 2, 1, 1, 2, tip);
    part.box(1, 6, 2, 3, 1, 2, fur);
    part.box(2, 7, 2, 2, 1, 2, fur);
    part.box(3, 8, 2, 1, 1, 2, tip);
    for (int x : {-3, 2}) part.box(x, 6, 3, 1, 1, 1, ROSE);
}
