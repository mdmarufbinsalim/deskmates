#pragma once

#include "raylib.h"

#include <array>
#include <map>

struct VoxelPart {
    std::map<std::array<int, 3>, Color> voxels;

    void box(int x, int y, int z, int width, int height, int depth, Color color);
    Mesh build() const;
};

Material loadVoxelMaterial();
