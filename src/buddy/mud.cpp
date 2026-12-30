#include "buddy/mud.h"
#include "raymath.h"
#include "graphics/voxel.h"

#include <algorithm>

const float CLODS_PER_SECOND = 30;
const float GRAVITY = 50;
const float REST_TIME = 1.2f;
const float SHRINK_TIME = 0.5f;

static float randomBetween(float low, float high) {
    return Lerp(low, high, GetRandomValue(0, 1000) / 1000.0f);
}

Mud loadMud() {
    VoxelPart part;
    part.box(0, 0, 0, 1, 1, 1, {120, 78, 48, 255});
    return {loadVoxelMaterial(), part.build().upload(), {}, 0};
}

void unloadMud(Mud &mud) {
    UnloadMesh(mud.cube);
    UnloadMaterial(mud.material);
}

void throwMud(Mud &mud, float yaw, float dt) {
    mud.throwTimer += dt;
    while (mud.throwTimer > 1 / CLODS_PER_SECOND) {
        mud.throwTimer -= 1 / CLODS_PER_SECOND;
        float side = GetRandomValue(0, 1) ? 1.0f : -1.0f;
        Vector3 paw = {side * 2, 0.5f, 5.5f};
        Vector3 velocity = {side * randomBetween(2, 9), randomBetween(17, 28),
                            randomBetween(-13, -3)};
        mud.clods.push_back({Vector3RotateByAxisAngle(paw, {0, 1, 0}, yaw),
                             Vector3RotateByAxisAngle(velocity, {0, 1, 0}, yaw),
                             randomBetween(0.6f, 1.4f), randomBetween(0, 2 * PI), 0});
    }
}

void updateMud(Mud &mud, Vector3 shift, float dt) {
    for (Clod &clod : mud.clods) {
        clod.position = Vector3Add(clod.position, shift);
        if (clod.restTime > 0) {
            clod.restTime += dt;
            continue;
        }
        clod.velocity.y -= GRAVITY * dt;
        clod.position = Vector3Add(clod.position, Vector3Scale(clod.velocity, dt));
        clod.spin += 9 * dt;
        if (clod.position.y <= 0) {
            clod.position.y = 0;
            clod.restTime = dt;
        }
    }
    mud.clods.erase(std::remove_if(mud.clods.begin(), mud.clods.end(),
                                   [](const Clod &clod) {
                                       return clod.restTime > REST_TIME + SHRINK_TIME;
                                   }),
                    mud.clods.end());
}

void drawMud(const Mud &mud) {
    for (const Clod &clod : mud.clods) {
        float shrink = Clamp((clod.restTime - REST_TIME) / SHRINK_TIME, 0, 1);
        float size = clod.size * (1 - shrink);
        float tumble = clod.restTime > 0 ? 0 : clod.spin;
        Matrix transform = MatrixTranslate(-0.5f, 0, -0.5f);
        transform = MatrixMultiply(transform, MatrixScale(size, size, size));
        transform = MatrixMultiply(transform, MatrixRotateX(tumble));
        transform = MatrixMultiply(transform, MatrixRotateY(clod.spin));
        transform = MatrixMultiply(transform, MatrixTranslate(clod.position.x, clod.position.y,
                                                              clod.position.z));
        DrawMesh(mud.cube, mud.material, transform);
    }
}
