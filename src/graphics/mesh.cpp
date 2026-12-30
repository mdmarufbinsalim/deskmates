#include "graphics/mesh.h"

static const char *VERTEX_SHADER = R"(#version 330
in vec3 vertexPosition;
in vec3 vertexNormal;
in vec4 vertexColor;
in vec4 vertexTangent;
uniform mat4 mvp;
uniform mat4 matModel;
out vec3 normal;
out vec4 color;
out vec4 hair;
void main() {
    normal = mat3(matModel) * vertexNormal;
    color = vertexColor;
    hair = vertexTangent;
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
)";

static const char *VOXEL_SHADER = R"(#version 330
in vec3 normal;
in vec4 color;
out vec4 finalColor;
void main() {
    float light = max(dot(normalize(normal), normalize(vec3(0.35, 0.8, 0.55))), 0.0);
    finalColor = vec4(min(color.rgb * (0.6 + 0.5 * light), 1.0), color.a);
}
)";

// Soft light with cool shadows. The darker rim keeps pale characters visible on
// pale wallpapers. Fur is a stack of layers, each showing a slice of every hair.
static const char *SMOOTH_SHADER = R"(#version 330
in vec3 normal;
in vec4 color;
in vec4 hair;
out vec4 finalColor;
vec3 random(vec3 cell) {
    cell = fract(cell * vec3(0.1031, 0.1030, 0.0973));
    cell += dot(cell, cell.yxz + 33.33);
    return fract((cell.xxy + cell.yxx) * cell.zyx);
}
void main() {
    float depth = 1.0;
    if (hair.w > 0.0) {
        vec3 place = hair.xyz * 4.5 + 100.0;
        vec3 chance = random(floor(place));
        float thickness = 0.72 * (1.0 - hair.w / (0.55 + 0.45 * chance.z));
        if (length(fract(place) - 0.5 - (chance - 0.5) * 0.4) > thickness) discard;
        depth = mix(0.94, 1.07, hair.w) - 0.03 * chance.x;
    }
    vec3 direction = normalize(normal);
    float light = dot(direction, normalize(vec3(0.35, 0.8, 0.55))) * 0.5 + 0.5;
    float facing = max(dot(direction, normalize(vec3(0.0, 10.0, 25.0))), 0.0);
    vec3 tint = mix(vec3(0.60, 0.64, 0.76), vec3(1.03, 1.02, 1.0), smoothstep(0.05, 0.85, light));
    tint *= mix(vec3(0.74, 0.77, 0.87), vec3(1.0), smoothstep(0.0, 0.5, facing));
    finalColor = vec4(min(color.rgb * tint * depth, 1.0), color.a);
}
)";

void MeshData::add(Vector3 point, Vector3 normal, Color color) {
    vertices.insert(vertices.end(), {point.x, point.y, point.z});
    normals.insert(normals.end(), {normal.x, normal.y, normal.z});
    colors.insert(colors.end(), {color.r, color.g, color.b, color.a});
    hairs.insert(hairs.end(), {0, 0, 0, 0});
}

void MeshData::addHair(Vector3 point, Vector3 normal, Color color, Vector3 root, float height) {
    add(point, normal, color);
    float *hair = &hairs[hairs.size() - 4];
    hair[0] = root.x;
    hair[1] = root.y;
    hair[2] = root.z;
    hair[3] = height;
}

Mesh MeshData::upload() {
    Mesh mesh = {};
    mesh.vertexCount = (int)vertices.size() / 3;
    mesh.triangleCount = mesh.vertexCount / 3;
    mesh.vertices = vertices.data();
    mesh.normals = normals.data();
    mesh.colors = colors.data();
    mesh.tangents = hairs.data();
    UploadMesh(&mesh, false);
    mesh.vertices = mesh.normals = mesh.tangents = nullptr;
    mesh.colors = nullptr;
    return mesh;
}

static Material loadMaterial(const char *fragmentShader) {
    Material material = LoadMaterialDefault();
    material.shader = LoadShaderFromMemory(VERTEX_SHADER, fragmentShader);
    return material;
}

Material loadVoxelMaterial() { return loadMaterial(VOXEL_SHADER); }
Material loadSmoothMaterial() { return loadMaterial(SMOOTH_SHADER); }
