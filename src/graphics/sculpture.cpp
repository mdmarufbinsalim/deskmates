#include "graphics/sculpture.h"
#include "raymath.h"

#include <algorithm>

void Sculpture::ellipsoid(Vector3 centre, Vector3 radii, float melt) {
    shapes.push_back({centre, centre, 1, 1, radii, melt});
}

void Sculpture::limb(Vector3 from, Vector3 to, float fromRadius, float toRadius, float melt,
                     float flatness) {
    shapes.push_back({from, to, fromRadius, toRadius, {1, 1, flatness}, melt});
}

static float shapeDistance(const Sculpture::Shape &shape, Vector3 point) {
    Vector3 offset = Vector3Divide(Vector3Subtract(point, shape.from), shape.stretch);
    Vector3 axis = Vector3Divide(Vector3Subtract(shape.to, shape.from), shape.stretch);
    float length = Vector3LengthSqr(axis);
    float along = length > 0 ? Clamp(Vector3DotProduct(offset, axis) / length, 0, 1) : 0;
    Vector3 out = Vector3Subtract(offset, Vector3Scale(axis, along));
    float reach = Vector3Length(out);
    float beyond = reach - Lerp(shape.fromRadius, shape.toRadius, along);
    // Undo the stretch in the direction of the point.
    float slope = Vector3Length(Vector3Divide(out, shape.stretch));
    return slope > 0.0001f ? beyond * reach / slope
                           : beyond * fminf(shape.stretch.x, fminf(shape.stretch.y, shape.stretch.z));
}

float Sculpture::distance(Vector3 point) const {
    float total = 1000;
    for (const Shape &shape : shapes) {
        float next = shapeDistance(shape, point);
        float overlap = shape.melt > 0 ? fmaxf(shape.melt - fabsf(total - next), 0) / shape.melt : 0;
        total = fminf(total, next) - overlap * overlap * shape.melt / 4;
    }
    return fmaxf(total, floor - point.y);
}

static Vector3 slopeAt(const Sculpture &sculpture, Vector3 point, float step) {
    auto change = [&](Vector3 offset) {
        return sculpture.distance(Vector3Add(point, offset)) -
               sculpture.distance(Vector3Subtract(point, offset));
    };
    return Vector3Normalize({change({step, 0, 0}), change({0, step, 0}), change({0, 0, step})});
}

static BoundingBox bounds(const Sculpture &sculpture, float margin) {
    BoundingBox box = {{1000, 1000, 1000}, {-1000, -1000, -1000}};
    for (const Sculpture::Shape &shape : sculpture.shapes) {
        float radius = fmaxf(shape.fromRadius, shape.toRadius);
        Vector3 size = Vector3AddValue(Vector3Scale(shape.stretch, radius), margin);
        for (Vector3 end : {shape.from, shape.to}) {
            box.min = Vector3Min(box.min, Vector3Subtract(end, size));
            box.max = Vector3Max(box.max, Vector3Add(end, size));
        }
    }
    return box;
}

struct SurfacePoint {
    Vector3 point, normal;
};

// Surface nets: one vertex in every cell that the surface passes through, joined
// across every grid edge that it crosses. Returns triangles.
static std::vector<SurfacePoint> surface(const Sculpture &sculpture, float detail) {
    BoundingBox box = bounds(sculpture, detail * 2 + 0.3f);
    Vector3 size = Vector3Scale(Vector3Subtract(box.max, box.min), 1 / detail);
    const int count[3] = {(int)size.x + 2, (int)size.y + 2, (int)size.z + 2};
    const int step[3] = {1, count[0], count[0] * count[1]};
    auto pointAt = [&](int x, int y, int z) {
        return Vector3Add(box.min, Vector3Scale({(float)x, (float)y, (float)z}, detail));
    };

    // Most blocks are far from the surface, where the distance to their middle will do.
    std::vector<float> field(step[2] * count[2]);
    const int block = 4;
    const float near = detail * block * 1.6f;
    for (int z = 0; z < count[2]; z += block)
        for (int y = 0; y < count[1]; y += block)
            for (int x = 0; x < count[0]; x += block) {
                float middle = sculpture.distance(Vector3AddValue(pointAt(x, y, z), detail * block / 2));
                bool skip = fabsf(middle) > near;
                for (int k = z; k < std::min(z + block, count[2]); k++)
                    for (int j = y; j < std::min(y + block, count[1]); j++)
                        for (int i = x; i < std::min(x + block, count[0]); i++)
                            field[i * step[0] + j * step[1] + k * step[2]] =
                                skip ? middle : sculpture.distance(pointAt(i, j, k));
            }

    std::vector<SurfacePoint> found;
    std::vector<int> vertexOf(field.size(), -1);
    for (int z = 0; z + 1 < count[2]; z++)
        for (int y = 0; y + 1 < count[1]; y++)
            for (int x = 0; x + 1 < count[0]; x++) {
                int cell = x * step[0] + y * step[1] + z * step[2];
                Vector3 sum = {};
                int crossings = 0;
                for (int corner = 0; corner < 8; corner++)
                    for (int axis = 0; axis < 3; axis++) {
                        if (corner >> axis & 1) continue;
                        int at[3] = {corner & 1, corner >> 1 & 1, corner >> 2 & 1};
                        int index = cell + at[0] * step[0] + at[1] * step[1] + at[2] * step[2];
                        float here = field[index], there = field[index + step[axis]];
                        if ((here < 0) == (there < 0)) continue;
                        float spot[3] = {(float)at[0], (float)at[1], (float)at[2]};
                        spot[axis] = here / (here - there);
                        sum = Vector3Add(sum, {spot[0], spot[1], spot[2]});
                        crossings++;
                    }
                if (!crossings) continue;
                Vector3 inside = Vector3Scale(sum, detail / crossings);
                Vector3 point = Vector3Add(pointAt(x, y, z), inside);
                vertexOf[cell] = (int)found.size();
                found.push_back({point, slopeAt(sculpture, point, detail)});
            }

    std::vector<SurfacePoint> triangles;
    for (int z = 1; z + 1 < count[2]; z++)
        for (int y = 1; y + 1 < count[1]; y++)
            for (int x = 1; x + 1 < count[0]; x++)
                for (int axis = 0; axis < 3; axis++) {
                    int index = x * step[0] + y * step[1] + z * step[2];
                    bool inside = field[index] < 0;
                    if (inside == (field[index + step[axis]] < 0)) continue;
                    int u = step[(axis + 1) % 3], v = step[(axis + 2) % 3];
                    int corners[4] = {index - u - v, index - v, index, index - u};
                    for (int corner : {0, 1, 2, 0, 2, 3})
                        triangles.push_back(
                            found[vertexOf[corners[inside ? corner : (4 - corner) % 4]]]);
                }
    return triangles;
}

void Sculpture::addTo(MeshData &mesh, float detail,
                      const std::function<Color(Vector3)> &paint) const {
    for (const SurfacePoint &vertex : surface(*this, detail))
        mesh.add(vertex.point, vertex.normal, paint(vertex.point));
}

void Sculpture::addFurTo(MeshData &mesh, float detail, const std::function<Color(Vector3)> &paint,
                         const std::function<Vector3(Vector3)> &comb) const {
    const int layers = 10;
    std::vector<SurfacePoint> triangles = surface(*this, detail);
    for (size_t i = 0; i < triangles.size(); i += 3) {
        Vector3 leans[3];
        float longest = 0;
        for (int corner = 0; corner < 3; corner++) {
            leans[corner] = comb(triangles[i + corner].point);
            longest = fmaxf(longest, Vector3Length(leans[corner]));
        }
        if (longest < 0.05f) continue;
        for (int layer = 1; layer <= layers; layer++)
            for (int corner = 0; corner < 3; corner++) {
                const SurfacePoint &vertex = triangles[i + corner];
                float height = (float)layer / layers, length = Vector3Length(leans[corner]);
                // Hairs leave the skin upright and bend over further out.
                Vector3 lift = Vector3Scale(vertex.normal, length * height * (1 - height * 0.4f));
                Vector3 bend = Vector3Scale(leans[corner], height * height * 0.8f);
                mesh.addHair(Vector3Add(vertex.point, Vector3Add(lift, bend)), vertex.normal,
                             paint(vertex.point), vertex.point, height);
            }
    }
}
