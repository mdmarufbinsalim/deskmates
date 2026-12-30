#include "animation.h"
#include "raymath.h"

static void setLegs(Pose &pose, float frontLeft, float frontRight, float backLeft, float backRight) {
    pose.limbs[0] = frontLeft;
    pose.limbs[1] = frontRight;
    pose.limbs[2] = backLeft;
    pose.limbs[3] = backRight;
}

static Pose idle(float time, const TailStyle &tail) {
    Pose pose = {};
    pose.headYaw = sinf(time * 0.9f) * 0.4f;
    pose.headPitch = sinf(time * 2.2f) * 0.04f;
    pose.tailPitch = tail.pitch;
    pose.tailYaw = sinf(time * tail.wagSpeed) * tail.wagSize;
    return pose;
}

static Pose walk(float stride, const TailStyle &tail) {
    float swing = sinf(stride) * 0.6f;
    Pose pose = {};
    pose.height = fabsf(cosf(stride)) * 0.4f;
    pose.headPitch = sinf(stride * 2) * 0.04f;
    pose.tailPitch = tail.pitch;
    pose.tailYaw = sinf(stride) * 0.2f;
    setLegs(pose, swing, -swing, -swing, swing);
    return pose;
}

static Pose run(float stride) {
    float front = sinf(stride) * 1.0f, back = sinf(stride + 2.4f) * 1.0f;
    Pose pose = {};
    pose.height = 0.6f + sinf(stride + 1.2f) * 0.9f;
    pose.bodyPitch = cosf(stride) * 0.16f;
    pose.headPitch = -pose.bodyPitch;
    pose.tailPitch = 0.1f + sinf(stride) * 0.2f;
    setLegs(pose, front, front + 0.25f, back, back + 0.25f);
    return pose;
}

static Pose sit(float time) {
    Pose pose = {};
    pose.height = -1.4f;
    pose.bodyPitch = -0.6f;
    pose.headYaw = sinf(time * 0.7f) * 0.45f;
    pose.headPitch = 0.6f + sinf(time * 2) * 0.04f;
    pose.tailPitch = 0.5f;
    pose.tailYaw = 0.7f + sinf(time * 1.5f) * 0.25f;
    setLegs(pose, 0.6f, 0.6f, -0.9f, -0.9f);
    return pose;
}

static Pose sleep(float time) {
    Pose pose = {};
    pose.height = -3.2f + sinf(time * 1.8f) * 0.15f;
    pose.headDrop = 3.0f;
    pose.headYaw = 0.3f;
    pose.headPitch = 0.08f;
    pose.tailPitch = -0.1f;
    pose.tailYaw = 1.1f;
    setLegs(pose, -1.5f, -1.5f, -1.5f, -1.5f);
    return pose;
}

static Pose hop(float time) {
    float lift = sinf(PI * Clamp(time / HOP_TIME, 0, 1));
    Pose pose = {};
    pose.height = lift * 5.5f;
    pose.headPitch = lift * -0.25f;
    pose.tailPitch = 0.5f + lift * 0.5f;
    setLegs(pose, lift * -0.7f, lift * -0.7f, lift * 0.7f, lift * 0.7f);
    return pose;
}

static Pose pounce(float time) {
    Pose pose = {};
    if (time < POUNCE_CROUCH_TIME) {
        pose.height = -1.2f;
        pose.bodyPitch = 0.3f;
        pose.bodySway = sinf(time * 22) * 0.12f;
        pose.headPitch = -0.3f;
        pose.tailPitch = 0.3f;
        pose.tailYaw = sinf(time * 22) * 0.4f;
        setLegs(pose, -1.4f, -1.4f, -0.3f, -0.3f);
        return pose;
    }
    float leap = Clamp((time - POUNCE_CROUCH_TIME) / POUNCE_LEAP_TIME, 0, 1);
    float lift = sinf(PI * leap);
    pose.height = lift * 7;
    pose.bodyPitch = Lerp(-0.6f, 0.6f, leap) * lift;
    pose.headPitch = leap * 0.3f;
    pose.tailPitch = 0.3f + lift * 0.4f;
    setLegs(pose, lift * -1.1f, lift * -1.1f, lift * 1.0f, lift * 1.0f);
    return pose;
}

static Pose stretch(float time) {
    Pose pose = {};
    pose.height = -1.2f;
    pose.bodyPitch = 0.35f + sinf(time * 3) * 0.03f;
    pose.headPitch = -0.55f;
    pose.tailPitch = 1.0f;
    pose.tailYaw = sinf(time * 3) * 0.2f;
    setLegs(pose, -1.45f, -1.45f, -0.35f, -0.35f);
    return pose;
}

static Pose groom(float time) {
    Pose pose = sit(time);
    pose.headYaw = 0.35f;
    pose.headPitch = 0.85f + sinf(time * 7) * 0.15f;
    pose.limbs[0] = -1.3f + sinf(time * 7) * 0.12f;
    return pose;
}

static Pose dig(float time) {
    float paw = sinf(time * 16) * 0.6f;
    Pose pose = {};
    pose.height = -1.0f;
    pose.bodyPitch = 0.3f;
    pose.headPitch = 0.2f + sinf(time * 8) * 0.08f;
    pose.tailPitch = 0.9f;
    pose.tailYaw = sinf(time * 12) * 0.5f;
    setLegs(pose, -0.9f + paw, -0.9f - paw, -0.3f, -0.3f);
    return pose;
}

static Pose chaseTail(float stride) {
    Pose pose = walk(stride, {0.3f, 0, 0});
    pose.headYaw = 0.8f;
    pose.tailYaw = -0.8f;
    return pose;
}

Pose animate(Action action, float time, float stride, const TailStyle &tail) {
    switch (action) {
        case Action::Idle: return idle(time, tail);
        case Action::Walk: return walk(stride, tail);
        case Action::Run: return run(stride);
        case Action::Sit: return sit(time);
        case Action::Sleep: return sleep(time);
        case Action::Hop: return hop(time);
        case Action::Pounce: return pounce(time);
        case Action::Stretch: return stretch(time);
        case Action::Groom: return groom(time);
        case Action::Dig: return dig(time);
        case Action::ChaseTail: return chaseTail(stride);
        default: return idle(time, tail);
    }
}

Pose blend(const Pose &from, const Pose &to, float amount) {
    Pose result;
    result.height = Lerp(from.height, to.height, amount);
    result.bodyPitch = Lerp(from.bodyPitch, to.bodyPitch, amount);
    result.bodySway = Lerp(from.bodySway, to.bodySway, amount);
    result.headYaw = Lerp(from.headYaw, to.headYaw, amount);
    result.headPitch = Lerp(from.headPitch, to.headPitch, amount);
    result.headDrop = Lerp(from.headDrop, to.headDrop, amount);
    result.tailYaw = Lerp(from.tailYaw, to.tailYaw, amount);
    result.tailPitch = Lerp(from.tailPitch, to.tailPitch, amount);
    for (int i = 0; i < 4; i++) result.limbs[i] = Lerp(from.limbs[i], to.limbs[i], amount);
    for (int i = 0; i < 2; i++)
        result.armRaise[i] = Lerp(from.armRaise[i], to.armRaise[i], amount);
    return result;
}
