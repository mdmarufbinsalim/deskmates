#include "menu/portrait.h"
#include "raymath.h"

const int PORTRAIT_SIZE = 128;

RenderTexture2D renderPortrait(const Character &character, const CharacterModel &model) {
    const Rig &rig = model.rig;
    const float yaw = 0.35f;
    Vector3 face = {0, rig.hipHeight + rig.head.y + rig.headSize * 0.75f, rig.head.z * 1.8f};
    face = Vector3Scale(Vector3RotateByAxisAngle(face, {0, 1, 0}, yaw), rig.scale);
    Camera3D camera = {Vector3Add(face, {0, 8, 40}), face, {0, 1, 0}, rig.headSize * 7 / 3 * rig.scale,
                       CAMERA_ORTHOGRAPHIC};

    Pose pose = character.animate(Action::Idle, 0, 0, character.tail);
    pose.tailPitch = 0;
    pose.headYaw = 0;
    pose.headTilt = 0;
    RenderTexture2D portrait = LoadRenderTexture(PORTRAIT_SIZE, PORTRAIT_SIZE);
    SetTextureFilter(portrait.texture, TEXTURE_FILTER_BILINEAR);
    BeginTextureMode(portrait);
    ClearBackground(BLANK);
    BeginMode3D(camera);
    drawCharacter(model, pose, yaw, false);
    EndMode3D();
    EndTextureMode();
    return portrait;
}
