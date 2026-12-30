#pragma once

#include "characters/model.h"
#include "graphics/voxel.h"

// Shared by the four-legged characters.
const Color DARK = {55, 38, 38, 255};
const Color ROSE = {245, 165, 150, 255};

extern const Rig QUADRUPED_RIG;

void addPointedEars(VoxelPart &part, Color fur, Color tip);
