#pragma once

#include "raylib.h"

#include <vector>

// Triangles, three vertices each.
struct MeshData {
    std::vector<float> vertices, normals;
    std::vector<unsigned char> colors;
    std::vector<float> hairs;  // for each vertex, the root of the hair and the height above it

    void add(Vector3 point, Vector3 normal, Color color);
    // `height` runs from 0 at the root to 1 at the longest tips.
    void addHair(Vector3 point, Vector3 normal, Color color, Vector3 root, float height);
    Mesh upload();
};

Material loadVoxelMaterial();
Material loadSmoothMaterial();
