#include "graphics/voxel.h"

#include <utility>

void VoxelPart::box(int x, int y, int z, int width, int height, int depth, Color color) {
    for (int i = x; i < x + width; i++)
        for (int j = y; j < y + height; j++)
            for (int k = z; k < z + depth; k++) voxels[{i, j, k}] = color;
}

// Slight colour variation so individual voxels are visible.
static Color vary(Color color, const std::array<int, 3> &cell) {
    unsigned hash = cell[0] * 73856093u ^ cell[1] * 19349663u ^ cell[2] * 83492791u;
    hash = (hash ^ (hash >> 13)) * 1274126177u;
    return ColorBrightness(color, ((hash >> 16) % 5) * -0.02f);
}

Mesh VoxelPart::build() const {
    MeshData mesh;
    for (const auto &[cell, color] : voxels) {
        Color shade = vary(color, cell);
        for (int face = 0; face < 6; face++) {
            int axis = face / 2, side = face % 2;
            auto neighbour = cell;
            neighbour[axis] += side ? 1 : -1;
            if (voxels.count(neighbour)) continue;

            int u = (axis + 1) % 3, v = (axis + 2) % 3;
            if (!side) std::swap(u, v);
            const int corners[6][2] = {{0, 0}, {1, 0}, {1, 1}, {0, 0}, {1, 1}, {0, 1}};
            for (const auto &corner : corners) {
                float point[3] = {(float)cell[0], (float)cell[1], (float)cell[2]};
                float normal[3] = {};
                point[axis] += side;
                point[u] += corner[0];
                point[v] += corner[1];
                normal[axis] = side ? 1.0f : -1.0f;
                mesh.add({point[0], point[1], point[2]}, {normal[0], normal[1], normal[2]}, shade);
            }
        }
    }
    return mesh.upload();
}
