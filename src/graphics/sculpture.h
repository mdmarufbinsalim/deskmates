#pragma once

#include "graphics/mesh.h"
#include "raylib.h"

#include <functional>
#include <vector>

// A smooth body made of shapes that melt into each other.
struct Sculpture {
    struct Shape {
        Vector3 from, to;
        float fromRadius, toRadius;
        Vector3 stretch;
        float melt;
    };
    std::vector<Shape> shapes;
    float floor = -1000;  // cut flat below this height

    // `melt` is how far the shape blends into the ones before it.
    void ellipsoid(Vector3 centre, Vector3 radii, float melt);
    // Round, with a different thickness at each end. `flatness` below 1 thins it
    // from front to back.
    void limb(Vector3 from, Vector3 to, float fromRadius, float toRadius, float melt,
              float flatness = 1);

    // `detail` is the size of the triangles. `paint` gives each point its colour.
    void addTo(MeshData &mesh, float detail, const std::function<Color(Vector3)> &paint) const;

    // Covers the surface with hair. `comb` gives its length at each point and the
    // way it leans, as one vector.
    void addFurTo(MeshData &mesh, float detail, const std::function<Color(Vector3)> &paint,
                  const std::function<Vector3(Vector3)> &comb) const;

    // Below zero inside.
    float distance(Vector3 point) const;
};
