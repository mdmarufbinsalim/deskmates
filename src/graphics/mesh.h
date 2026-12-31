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

// Curves whatever lies between `start` and `start + length` along an axis, turning
// what comes after it by `angle` towards another axis.
struct Bend {
    Vector3 along, towards;
    float start, length, angle;
};

// For everything drawn with the material until it is set again.
void setBend(const Material &material, const Bend &bend);
Vector3 bendPoint(const Bend &bend, Vector3 point);
// How far the bend has turned at a point.
float bendAngle(const Bend &bend, Vector3 point);

Material loadVoxelMaterial();
Material loadSmoothMaterial();
Material loadDrawnMaterial();
// Only for the drawn material. `width` is in the units of the mesh.
void drawOutline(const Mesh &mesh, const Material &material, Matrix place, float width);
