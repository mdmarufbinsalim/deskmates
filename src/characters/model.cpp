#include "characters/model.h"
#include "raymath.h"

#include <initializer_list>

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
    Matrix body = bodyJoint(rig, pose, yaw);
    DrawMesh(model.body, model.material, body);

    Vector3 head = {rig.head.x, rig.head.y - pose.headDrop, rig.head.z};
    DrawMesh(eyesClosed ? model.headEyesClosed : model.head, model.material,
             joint(head, pose.headPitch, pose.headYaw, body));
    DrawMesh(model.tail, model.material, joint(rig.tail, pose.tailPitch, pose.tailYaw, body));

    for (int i = 0; i < 4; i++) {
        Matrix limb = joint(rig.limbs[i], pose.limbs[i], 0, body);
        if (i < 2) {
            float raise = i == 0 ? pose.armRaise[i] : -pose.armRaise[i];
            limb = MatrixMultiply(MatrixRotateZ(raise), limb);
        }
        DrawMesh(i < 2 ? model.frontLimb : model.backLimb, model.material, limb);
    }
}
