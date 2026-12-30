#include "characters/furry.h"

PawPart pawPart(Vector3 point, float legLength) {
    if (point.y < 0.04f - legLength) {
        // The pads, seen when a paw is lifted.
        if (Vector2Distance({point.x, point.z}, {0, 0.25f}) < 0.42f) return PawPart::Pad;
        for (float toe : {-0.5f, 0.0f, 0.5f})
            if (Vector2Distance({point.x, point.z}, {toe, 0.98f - toe * toe * 0.6f}) < 0.17f)
                return PawPart::Pad;
        return PawPart::Fur;
    }
    bool gap = point.z > 1.0f && point.y < 0.65f - legLength && fabsf(fabsf(point.x) - 0.28f) < 0.07f;
    return gap ? PawPart::ToeGap : PawPart::Fur;
}

void addWhisker(MeshData &mesh, Vector3 from, Vector3 to, Color color) {
    const float width = 0.07f;
    Vector3 up = {0, width, 0};
    Vector3 corners[3] = {Vector3Add(from, up), Vector3Subtract(from, up), to};
    // Both sides, as each triangle is only visible from the front.
    for (int i : {0, 1, 2, 2, 1, 0}) mesh.add(corners[i], {0, 0.6f, 0.8f}, color);
}
