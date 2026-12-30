#include "animation.h"
#include "model.h"
#include "raymath.h"
#include "voxel.h"

const Color SKIN = {255, 224, 206, 255};
const Color HAIR = {250, 184, 198, 255};
const Color HAIR_SHADE = {238, 160, 180, 255};
const Color CLOTH = {248, 246, 250, 255};
const Color TRIM = {214, 212, 224, 255};
const Color SKIRT = {240, 130, 160, 255};
const Color SKIRT_SHADE = {222, 105, 140, 255};
const Color BLACK_CLOTH = {52, 50, 58, 255};

// Arms are 3 wide, so they are centred on 0.5 and need offset joints.
const Rig TWO_LEGS = {10, 0.62f, {0, 9, 0}, {0, 10, -4},
                      {{5, 7, -0.5f}, {-6, 7, -0.5f}, {2.05f, 0, 0}, {-2.05f, 0, 0}}};

static void addStripedHair(VoxelPart &part, int x, int y, int z, int width, int height, int depth) {
    for (int i = x; i < x + width; i++)
        part.box(i, y, z, 1, height, depth, i % 3 == 0 ? HAIR_SHADE : HAIR);
}

static void addPleats(VoxelPart &part, int half, int y, int height, int halfDepth) {
    for (int x = -half; x < half; x++)
        for (int z = -halfDepth; z < halfDepth; z++)
            part.box(x, y, z, 1, height, 1, (x + z) % 2 ? SKIRT : SKIRT_SHADE);
}

static Mesh buildBody() {
    VoxelPart part;
    addPleats(part, 6, -2, 2, 4);
    addPleats(part, 5, 0, 2, 3);
    part.box(-4, 2, -2, 8, 1, 4, SKIRT_SHADE);
    part.box(-1, 2, 2, 2, 1, 1, CLOTH);
    part.box(-4, 3, -2, 8, 5, 4, CLOTH);
    part.box(-4, 3, -2, 8, 1, 4, TRIM);
    part.box(-2, 7, -2, 4, 2, 4, BLACK_CLOTH);
    return part.build();
}

static Mesh buildHead(bool eyesClosed) {
    const Color LASH = {105, 55, 50, 255};
    VoxelPart part;
    part.box(-4, 0, -4, 8, 8, 8, SKIN);

    for (int x : {-3, 1}) {
        if (eyesClosed) {
            part.box(x, 2, 3, 2, 1, 1, LASH);
            continue;
        }
        part.box(x, 4, 3, 2, 1, 1, LASH);
        part.box(x, 3, 3, 2, 1, 1, {190, 105, 40, 255});
        part.box(x, 2, 3, 2, 1, 1, {240, 160, 45, 255});
        part.box(x, 1, 3, 2, 1, 1, {255, 215, 90, 255});
    }
    for (int x : {-4, 3}) part.box(x, 1, 3, 1, 1, 1, {255, 185, 180, 255});
    part.box(-1, 0, 3, 2, 1, 1, {225, 130, 130, 255});

    addStripedHair(part, -5, 7, -5, 10, 2, 10);
    addStripedHair(part, -5, 0, -5, 10, 7, 3);
    for (int x : {-5, 4}) {
        part.box(x, 0, -2, 1, 7, 6, HAIR);
        part.box(x, -3, 3, 1, 11, 2, HAIR_SHADE);
    }
    addStripedHair(part, -4, 5, 4, 8, 3, 1);
    for (int x : {-4, -1, 0, 3}) part.box(x, 4, 4, 1, 1, 1, HAIR);

    for (int side : {-1, 1}) {
        part.box(side < 0 ? -5 : 1, 9, 1, 4, 1, 2, HAIR);
        part.box(side < 0 ? -5 : 2, 10, 1, 3, 1, 2, HAIR);
        part.box(side < 0 ? -5 : 3, 11, 1, 2, 1, 2, HAIR_SHADE);
        part.box(side < 0 ? -4 : 2, 9, 2, 2, 1, 1, CLOTH);
        part.box(side < 0 ? -4 : 3, 10, 2, 1, 1, 1, CLOTH);
    }

    const char *heart[] = {".X..X.", "X.XX.X", "X....X", ".X..X.", "..XX.."};
    for (int row = 0; row < 5; row++)
        for (int column = 0; column < 6; column++)
            if (heart[row][column] == 'X')
                part.box(column - 3, 16 - row, 0, 1, 1, 1, SKIRT);
    return part.build();
}

static Mesh buildLongHair() {
    VoxelPart part;
    addStripedHair(part, -5, -9, -1, 10, 10, 2);
    addStripedHair(part, -4, -11, -1, 8, 2, 2);
    return part.build();
}

static Mesh buildArm() {
    VoxelPart part;
    part.box(-1, -5, -1, 3, 6, 3, CLOTH);
    part.box(-1, -6, -1, 3, 1, 3, TRIM);
    part.box(-1, -7, -1, 3, 1, 3, SKIN);
    return part.build();
}

static Mesh buildLeg() {
    VoxelPart part;
    part.box(-2, -3, -2, 4, 4, 4, SKIN);
    part.box(-2, -8, -2, 4, 5, 4, CLOTH);
    for (int x = -2; x < 2; x++)
        for (int z = -2; z < 2; z++)
            part.box(x, (x + z) % 2 ? -7 : -8, z, 1, 1, 1, BLACK_CLOTH);
    part.box(-2, -10, -2, 4, 2, 5, BLACK_CLOTH);
    return part.build();
}

CharacterModel loadGirl() {
    return {TWO_LEGS, loadVoxelMaterial(), buildBody(), buildHead(false), buildHead(true),
            buildLongHair(), buildArm(), buildLeg()};
}

static void setLimbs(Pose &pose, float leftArm, float rightArm, float leftLeg, float rightLeg) {
    pose.limbs[0] = leftArm;
    pose.limbs[1] = rightArm;
    pose.limbs[2] = leftLeg;
    pose.limbs[3] = rightLeg;
}

static Pose stand(float time) {
    Pose pose = {};
    pose.headYaw = sinf(time * 0.8f) * 0.3f;
    pose.headPitch = sinf(time * 1.8f) * 0.04f;
    pose.tailPitch = 0.05f + sinf(time * 1.3f) * 0.03f;
    pose.armRaise[0] = pose.armRaise[1] = 0.1f + sinf(time * 1.8f) * 0.04f;
    return pose;
}

static Pose step(float stride, float swing, float lean) {
    float leg = sinf(stride) * swing;
    Pose pose = {};
    pose.height = fabsf(cosf(stride)) * swing;
    pose.bodyPitch = lean;
    pose.headPitch = -lean;
    pose.tailPitch = lean * 2 + 0.1f + sinf(stride * 2) * 0.05f;
    pose.armRaise[0] = pose.armRaise[1] = 0.12f;
    setLimbs(pose, -leg, leg, leg, -leg);
    return pose;
}

static Pose sitDown(float time) {
    Pose pose = stand(time);
    pose.height = -8;
    setLimbs(pose, -0.5f, -0.5f, -1.5f + sinf(time * 3) * 0.1f, -1.5f - sinf(time * 3) * 0.1f);
    return pose;
}

static Pose doze(float time) {
    Pose pose = {};
    pose.height = -8;
    pose.bodyPitch = 0.12f;
    pose.headPitch = 0.3f + sinf(time * 1.5f) * 0.08f;
    setLimbs(pose, -0.6f, -0.6f, -1.6f, -1.6f);
    return pose;
}

static Pose jump(float time) {
    float lift = sinf(PI * Clamp(time / HOP_TIME, 0, 1));
    Pose pose = {};
    pose.height = lift * 6;
    pose.tailPitch = lift * 0.3f;
    pose.armRaise[0] = pose.armRaise[1] = lift * 2.3f;
    setLimbs(pose, 0, 0, lift * 0.5f, lift * -0.3f);
    return pose;
}

static Pose wave(float time) {
    Pose pose = stand(time);
    pose.headYaw = 0.1f;
    pose.armRaise[0] = 2.5f + sinf(time * 9) * 0.3f;
    return pose;
}

static Pose dance(float time) {
    float beat = sinf(time * 7);
    Pose pose = {};
    pose.height = fabsf(beat) * 1.2f;
    pose.bodySway = beat * 0.3f;
    pose.headYaw = beat * -0.2f;
    pose.tailYaw = beat * -0.15f;
    pose.tailPitch = 0.15f;
    pose.armRaise[0] = 1.5f + beat * 0.9f;
    pose.armRaise[1] = 1.5f - beat * 0.9f;
    setLimbs(pose, 0, 0, beat * 0.3f, beat * -0.3f);
    return pose;
}

static Pose twirl(float stride) {
    Pose pose = step(stride, 0.25f, 0);
    pose.tailPitch = 0.4f;
    pose.armRaise[0] = pose.armRaise[1] = 1.3f;
    pose.limbs[0] = pose.limbs[1] = 0;
    return pose;
}

Pose animateGirl(Action action, float time, float stride, const TailStyle &) {
    switch (action) {
        case Action::Walk: return step(stride, 0.5f, 0);
        case Action::Run: return step(stride, 0.9f, 0.2f);
        case Action::Sit: return sitDown(time);
        case Action::Sleep: return doze(time);
        case Action::Hop: return jump(time);
        case Action::Wave: return wave(time);
        case Action::Dance: return dance(time);
        case Action::Twirl: return twirl(stride);
        default: return stand(time);
    }
}
