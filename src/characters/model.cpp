#include "characters/model.h"
#include "graphics/mesh.h"
#include "raymath.h"

#include <initializer_list>

CharacterModel loadCharacter(CharacterShape shape) {
    bool smooth = shape.surface == Surface::Smooth;
    return {shape.rig, smooth ? loadSmoothMaterial() : loadVoxelMaterial(), shape.body.upload(),
            shape.head.upload(), shape.headEyesClosed.upload(), shape.tail.upload(),
            shape.frontLimb.upload(), shape.backLimb.upload()};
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

void drawCharacter(const CharacterModel &model, const Pose &pose, float yaw, bool eyesClosed) {
    const Rig &rig = model.rig;
    const Material &material = model.material;
    Matrix body = bodyJoint(rig, pose, yaw);
    // The spine bends between the hips and the shoulders, and takes the head and
    // front limbs along.
    float hips = rig.limbs[2].z, shoulders = rig.limbs[0].z;
    Bend spine = {{0, 0, 1}, {1, 0, 0}, hips, shoulders - hips, pose.spineCurl};
    Vector3 neck = bendPoint(spine, rig.head);
    Vector2 downhill = Vector2Scale(Vector2Normalize({neck.x, neck.z}), pose.slump);
    auto attach = [&](Vector3 point) {
        point = bendPoint(spine, point);
        point.y = point.y * (1 - pose.flatten) - point.x * downhill.x - point.z * downhill.y;
        return point;
    };
    Matrix slope = MatrixScale(1, 1 - pose.flatten, 1);
    slope.m1 = -downhill.x;
    slope.m9 = -downhill.y;
    setBend(material, spine);
    DrawMesh(model.body, material, MatrixMultiply(slope, body));

    setBend(material, {});
    neck = attach(rig.head);
    neck.y -= pose.headDrop;
    Matrix level = joint(neck, -pose.bodyPitch * pose.headLevel, 0, body);
    DrawMesh(eyesClosed ? model.headEyesClosed : model.head, material,
             MatrixMultiply(MatrixRotateZ(pose.headTilt),
                            joint({}, pose.headPitch, pose.headYaw + bendAngle(spine, rig.head), level)));

    Vector3 root = attach(rig.tail);
    root.y -= pose.tailDrop;
    setBend(material, {{0, 0, -1}, {-1, 0, 0}, 0, 5, pose.tailCurl});
    DrawMesh(model.tail, material, joint(root, pose.tailPitch, pose.tailYaw, body));

    setBend(material, {{0, -1, 0}, {0, 0, 1}, rig.hipHeight * 0.8f, 0.8f, pose.wristBend});
    for (int i = 0; i < 4; i++) {
        Matrix limb = joint(attach(rig.limbs[i]), pose.limbs[i],
                            bendAngle(spine, rig.limbs[i]), body);
        if (i < 2) {
            float raise = i == 0 ? pose.armRaise[i] : -pose.armRaise[i];
            limb = MatrixMultiply(MatrixRotateZ(raise), limb);
        }
        DrawMesh(i < 2 ? model.frontLimb : model.backLimb, material, limb);
    }
    setBend(material, {});
}
