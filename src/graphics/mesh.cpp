#include "graphics/mesh.h"
#include "raymath.h"
#include "rlgl.h"

static const char *VERTEX_SHADER = R"(#version 330
in vec3 vertexPosition;
in vec3 vertexNormal;
in vec4 vertexColor;
in vec4 vertexTangent;
uniform mat4 mvp;
uniform mat4 matModel;
uniform vec3 bend[3];  // the axes, then the start, length and angle
uniform float outline;  // how far to move the surface out
out vec3 normal;
out vec4 color;
out vec4 hair;
void main() {
    vec3 position = vertexPosition, direction = vertexNormal;
    // Keep in step with bendPoint.
    if (abs(bend[2].z) > 0.01) {
        float far = dot(position, bend[0]), side = dot(position, bend[1]);
        float turned = clamp((far - bend[2].x) / bend[2].y, 0.0, 1.0) * bend[2].z;
        float radius = bend[2].y / bend[2].z, c = cos(turned), s = sin(turned);
        float before = min(far - bend[2].x, 0.0), after = max(far - bend[2].x - bend[2].y, 0.0);
        position += bend[0] * (bend[2].x + before + radius * s + after * c - side * s - far) +
                    bend[1] * (radius * (1.0 - c) + after * s + side * c - side);
        float normalFar = dot(direction, bend[0]), normalSide = dot(direction, bend[1]);
        direction += bend[0] * (normalFar * c - normalSide * s - normalFar) +
                     bend[1] * (normalFar * s + normalSide * c - normalSide);
    }
    position += direction * outline;
    normal = mat3(matModel) * direction;
    color = vertexColor;
    hair = vertexTangent;
    gl_Position = mvp * vec4(position, 1.0);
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

// Like a drawing: one tone in the light, one in the shade, and lines around it all.
static const char *DRAWN_SHADER = R"(#version 330
in vec3 normal;
in vec4 color;
uniform float outline;
out vec4 finalColor;
void main() {
    if (outline > 0.0) {
        finalColor = vec4(color.rgb * vec3(0.34, 0.26, 0.32), color.a);
        return;
    }
    vec3 direction = normalize(normal);
    float light = dot(direction, normalize(vec3(0.3, 0.75, 0.7)));
    vec3 tint = mix(vec3(0.80, 0.71, 0.82), vec3(1.0), smoothstep(-0.02, 0.06, light));
    finalColor = vec4(color.rgb * tint, color.a);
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

void setBend(const Material &material, const Bend &bend) {
    Vector3 values[3] = {bend.along, bend.towards, {bend.start, bend.length, bend.angle}};
    SetShaderValueV(material.shader, GetShaderLocation(material.shader, "bend"), values,
                    SHADER_UNIFORM_VEC3, 3);
}

// Tiny angles make a circle too large to calculate with.
static bool isStraight(const Bend &bend) { return fabsf(bend.angle) <= 0.01f; }

float bendAngle(const Bend &bend, Vector3 point) {
    float far = Vector3DotProduct(point, bend.along);
    return isStraight(bend) ? 0 : Clamp((far - bend.start) / bend.length, 0, 1) * bend.angle;
}

Vector3 bendPoint(const Bend &bend, Vector3 point) {
    if (isStraight(bend)) return point;
    float far = Vector3DotProduct(point, bend.along), side = Vector3DotProduct(point, bend.towards);
    float turned = bendAngle(bend, point), radius = bend.length / bend.angle;
    float c = cosf(turned), s = sinf(turned);
    float before = fminf(far - bend.start, 0), after = fmaxf(far - bend.start - bend.length, 0);
    float newFar = bend.start + before + radius * s + after * c - side * s;
    float newSide = radius * (1 - c) + after * s + side * c;
    return Vector3Add(point, Vector3Add(Vector3Scale(bend.along, newFar - far),
                                        Vector3Scale(bend.towards, newSide - side)));
}

static Material loadMaterial(const char *fragmentShader) {
    Material material = LoadMaterialDefault();
    material.shader = LoadShaderFromMemory(VERTEX_SHADER, fragmentShader);
    return material;
}

Material loadVoxelMaterial() { return loadMaterial(VOXEL_SHADER); }
Material loadSmoothMaterial() { return loadMaterial(SMOOTH_SHADER); }
Material loadDrawnMaterial() { return loadMaterial(DRAWN_SHADER); }

void drawOutline(const Mesh &mesh, const Material &material, Matrix place, float width) {
    const float none = 0;
    int outline = GetShaderLocation(material.shader, "outline");
    SetShaderValue(material.shader, outline, &width, SHADER_UNIFORM_FLOAT);
    // Slightly larger, and only the far side of it.
    rlSetCullFace(RL_CULL_FACE_FRONT);
    DrawMesh(mesh, material, place);
    rlSetCullFace(RL_CULL_FACE_BACK);
    SetShaderValue(material.shader, outline, &none, SHADER_UNIFORM_FLOAT);
}
