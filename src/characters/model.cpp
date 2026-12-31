#include "characters/model.h"
#include "graphics/mesh.h"
#include "raymath.h"

#include <initializer_list>

// Above the middle of the upper half, so that a long muzzle doesn't matter.
static Vector3 findTop(const MeshData &head) {
    const std::vector<float> &values = head.vertices;
    float top = values[1], bottom = top, depth = 0;
    for (size_t i = 1; i < values.size(); i += 3) {
        top = fmaxf(top, values[i]);
        bottom = fminf(bottom, values[i]);
    }
    int count = 0;
    for (size_t i = 0; i < values.size(); i += 3) {
        if (values[i + 1] < (top + bottom) / 2) continue;
        depth += values[i + 2];
        count++;
    }
    return {0, top, depth / count};
}

static Material loadMaterial(Surface surface) {
    switch (surface) {
        case Surface::Smooth: return loadSmoothMaterial();
        case Surface::Drawn: return loadDrawnMaterial();
        default: return loadVoxelMaterial();
    }
}

CharacterModel loadCharacter(CharacterShape shape) {
    Vector3 top = findTop(shape.head);
    return {shape.rig, shape.surface, loadMaterial(shape.surface), shape.body.upload(),
            shape.head.upload(), shape.headEyesClosed.upload(), shape.tail.upload(),
            shape.frontLimb.upload(), shape.backLimb.upload(), top};
}

void unloadCharacter(CharacterModel &model) {
    for (Mesh mesh : {model.body, model.head, model.headEyesClosed, model.tail,
                      model.frontLimb, model.backLimb})
        UnloadMesh(mesh);
    UnloadMaterial(model.material);
}

static Matrix joint(Vector3 position, float pitch, float yaw, Matrix parent) {
    Matrix rotation = MatrixMultiply(MatrixRotateX(pitch), MatrixRotateY(yaw));
    Matrix local = MatrixMultiply(rotation, MatrixTranslate(position.x, position.y, position.z));
    return MatrixMultiply(local, parent);
}

static Matrix bodyJoint(const Rig &rig, const Pose &pose, float yaw) {
    return joint({0, rig.hipHeight + pose.height, 0}, pose.bodyPitch, yaw + pose.bodySway,
                 MatrixScale(rig.scale, rig.scale, rig.scale));
}

Vector3 gripPoint(const CharacterModel &model, const Pose &pose, float yaw) {
    Vector3 neck = model.rig.head;
    return Vector3Transform({neck.x, neck.y + 2, neck.z - 1}, bodyJoint(model.rig, pose, yaw));
}

// The spine bends between the hips and the shoulders, and takes the head and front
// limbs along.
static Bend spineBend(const Rig &rig, const Pose &pose) {
    float hips = rig.limbs[2].z, shoulders = rig.limbs[0].z;
    return {{0, 0, 1}, {1, 0, 0}, hips, shoulders - hips, pose.spineCurl};
}

static Vector2 downhill(const Rig &rig, const Pose &pose) {
    Vector3 neck = bendPoint(spineBend(rig, pose), rig.head);
    return Vector2Scale(Vector2Normalize({neck.x, neck.z}), pose.slump);
}

// Where a point of the body ends up.
static Vector3 attach(const Rig &rig, const Pose &pose, Vector3 point) {
    Vector2 slope = downhill(rig, pose);
    point = bendPoint(spineBend(rig, pose), point);
    point.y = point.y * (1 - pose.flatten) - point.x * slope.x - point.z * slope.y;
    return point;
}

static Matrix headJoint(const Rig &rig, const Pose &pose, Matrix body) {
    Vector3 neck = attach(rig, pose, rig.head);
    neck.y -= pose.headDrop;
    Matrix level = joint(neck, -pose.bodyPitch * pose.headLevel, 0, body);
    float yaw = pose.headYaw + bendAngle(spineBend(rig, pose), rig.head);
    return MatrixMultiply(MatrixRotateZ(pose.headTilt), joint({}, pose.headPitch, yaw, level));
}

Vector3 headTop(const CharacterModel &model, const Pose &pose, float yaw) {
    return Vector3Transform(model.headTop, headJoint(model.rig, pose, bodyJoint(model.rig, pose, yaw)));
}

Vector3 mouthPoint(const CharacterModel &model, const Pose &pose, float yaw) {
    return Vector3Transform(model.rig.mouth, headJoint(model.rig, pose, bodyJoint(model.rig, pose, yaw)));
}

static Bend limbBend(const Rig &rig, const Pose &pose, int i) {
    const float length = 0.8f;
    float middle = i < 2 ? rig.elbow : rig.knee;
    if (middle > 0)
        return {{0, -1, 0}, {0, 0, 1}, middle - length / 2, length, i < 2 ? pose.elbows[i] : pose.knees[i - 2]};
    return {{0, -1, 0}, {0, 0, 1}, rig.hipHeight * 0.8f, length, pose.wristBend};
}

static Matrix limbJoint(const Rig &rig, const Pose &pose, Matrix body, int i) {
    Matrix limb = joint(attach(rig, pose, rig.limbs[i]), pose.limbs[i],
                        bendAngle(spineBend(rig, pose), rig.limbs[i]), body);
    if (i >= 2) return limb;
    float side = i == 0 ? 1 : -1;
    Matrix turn = MatrixMultiply(MatrixRotateY(side * pose.armTwist[i]), MatrixRotateZ(side * pose.armRaise[i]));
    return MatrixMultiply(turn, limb);
}

Vector3 pawPoint(const CharacterModel &model, const Pose &pose, float yaw, int paw) {
    float length = model.rig.hipHeight + model.rig.limbs[paw].y;
    return Vector3Transform({0, -length, 0}, limbJoint(model.rig, pose, bodyJoint(model.rig, pose, yaw), paw));
}

static void drawPart(const CharacterModel &model, const Mesh &mesh, Matrix place) {
    DrawMesh(mesh, model.material, place);
    if (model.surface == Surface::Drawn) drawOutline(mesh, model.material, place, 0.055f);
}

void drawCharacter(const CharacterModel &model, const Pose &pose, float yaw, bool eyesClosed) {
    const Rig &rig = model.rig;
    const Material &material = model.material;
    Matrix body = bodyJoint(rig, pose, yaw);
    Vector2 fall = downhill(rig, pose);
    Matrix slope = MatrixScale(1, 1 - pose.flatten, 1);
    slope.m1 = -fall.x;
    slope.m9 = -fall.y;
    setBend(material, spineBend(rig, pose));
    drawPart(model, model.body, MatrixMultiply(slope, body));

    setBend(material, {});
    drawPart(model, eyesClosed ? model.headEyesClosed : model.head, headJoint(rig, pose, body));

    Vector3 root = attach(rig, pose, rig.tail);
    root.y -= pose.tailDrop;
    setBend(material, {{0, 0, -1}, {-1, 0, 0}, 0, 5, pose.tailCurl});
    drawPart(model, model.tail, joint(root, pose.tailPitch, pose.tailYaw, body));

    for (int i = 0; i < 4; i++) {
        setBend(material, limbBend(rig, pose, i));
        drawPart(model, i < 2 ? model.frontLimb : model.backLimb, limbJoint(rig, pose, body, i));
    }
    setBend(material, {});
}
