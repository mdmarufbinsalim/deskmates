#include "animation/animation.h"
#include "raymath.h"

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

// Kicks at first, then hangs loosely.
static Pose dangle(float time) {
    float kick = sinf(time * 15) * (0.12f + 0.6f * expf(-time * 1.2f));
    Pose pose = {};
    pose.height = 3;
    pose.headPitch = 0.12f + sinf(time * 2.5f) * 0.05f;
    pose.headYaw = sinf(time * 1.7f) * 0.25f;
    pose.tailPitch = 0.15f;
    pose.armRaise[0] = 0.9f + kick * 0.5f;
    pose.armRaise[1] = 0.9f - kick * 0.5f;
    setLimbs(pose, 0, 0, kick, -kick);
    return pose;
}

static Pose drop(float time) {
    float fall = Clamp(time / FALL_TIME, 0, 1);
    Pose pose = {};
    pose.height = 3 * (1 - fall * fall);
    pose.tailPitch = 0.6f * (1 - fall);
    pose.armRaise[0] = pose.armRaise[1] = Lerp(2.2f, 0.8f, fall);
    if (fall == 1) pose.headPitch = 0.2f;
    return pose;
}

Pose animateBiped(Action action, float time, float stride, const TailStyle &) {
    switch (action) {
        case Action::Walk: return step(stride, 0.5f, 0);
        case Action::Run: return step(stride, 0.9f, 0.2f);
        case Action::Sit: return sitDown(time);
        case Action::Sleep: return doze(time);
        case Action::Hop: return jump(time);
        case Action::Wave: return wave(time);
        case Action::Dance: return dance(time);
        case Action::Dangle: return dangle(time);
        case Action::Drop: return drop(time);
        case Action::Twirl: return twirl(stride);
        default: return stand(time);
    }
}
