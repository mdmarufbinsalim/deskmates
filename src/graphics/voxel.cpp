#include "graphics/voxel.h"

#include <utility>
#include <vector>

static const char *VERTEX_SHADER = R"(#version 330
in vec3 vertexPosition;
in vec3 vertexNormal;
in vec4 vertexColor;
uniform mat4 mvp;
uniform mat4 matModel;
out vec3 normal;
out vec4 color;
void main() {
    normal = mat3(matModel) * vertexNormal;
    color = vertexColor;
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
)";

static const char *FRAGMENT_SHADER = R"(#version 330
in vec3 normal;
in vec4 color;
out vec4 finalColor;
void main() {
    float light = max(dot(normalize(normal), normalize(vec3(0.35, 0.8, 0.55))), 0.0);
    finalColor = vec4(min(color.rgb * (0.6 + 0.5 * light), 1.0), color.a);
}
)";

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
    std::vector<float> vertices, normals;
    std::vector<unsigned char> colors;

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
                vertices.insert(vertices.end(), point, point + 3);
                normals.insert(normals.end(), normal, normal + 3);
                colors.insert(colors.end(), {shade.r, shade.g, shade.b, shade.a});
            }
        }
    }

    Mesh mesh = {};
    mesh.vertexCount = (int)vertices.size() / 3;
    mesh.triangleCount = mesh.vertexCount / 3;
    mesh.vertices = vertices.data();
    mesh.normals = normals.data();
    mesh.colors = colors.data();
    UploadMesh(&mesh, false);
    mesh.vertices = mesh.normals = nullptr;
    mesh.colors = nullptr;
    return mesh;
}

Material loadVoxelMaterial() {
    Material material = LoadMaterialDefault();
    material.shader = LoadShaderFromMemory(VERTEX_SHADER, FRAGMENT_SHADER);
    return material;
}
