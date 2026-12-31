#include "animation/animation.h"
#include "raymath.h"

// Heights are for legs of this length, with the knee in the middle.
const float LEG = 8.8f;

static void setArms(Pose &pose, float raise, float elbow) {
    pose.armRaise[0] = pose.armRaise[1] = raise;
    pose.elbows[0] = pose.elbows[1] = elbow;
}

// Bends the knees with the feet on the ground.
static void crouch(Pose &pose, float angle) {
    pose.height -= LEG * (1 - cosf(angle));
    for (int i = 0; i < 2; i++) {
        pose.limbs[2 + i] = -angle;
        pose.knees[i] = -2 * angle;
    }
}

static Pose stand(float time) {
    float breath = sinf(time * 1.8f), shift = sinf(time * 0.6f);
    Pose pose = {};
    pose.headYaw = sinf(time * 0.8f) * 0.3f;
    pose.headPitch = -0.1f + breath * 0.02f;
    pose.headTilt = shift * 0.06f;
    pose.tailPitch = sinf(time * 1.3f) * 0.02f;
    setArms(pose, 0.13f + breath * 0.015f, 0.22f + breath * 0.02f);
    setLimbs(pose, 0.04f, 0.04f, 0, 0);
    return pose;
}

static Pose step(float stride, float swing, float lift, float lean) {
    float leg = sinf(stride) * swing, pass = cosf(stride);
    Pose pose = {};
    pose.height = -LEG * (1 - cosf(leg));
    pose.bodyPitch = lean;
    pose.bodySway = sinf(stride) * 0.06f;
    pose.headPitch = -lean - 0.06f;
    pose.headYaw = -pose.bodySway;
    pose.tailPitch = lean * 1.5f + 0.04f + sinf(stride * 2) * 0.04f;
    setArms(pose, 0.12f, 0.25f + lean * 4);
    setLimbs(pose, -leg * 0.9f, leg * 0.9f, leg, -leg);
    // The leg that swings forwards clears the ground.
    pose.knees[0] = -fmaxf(-pass, 0) * lift - 0.05f;
    pose.knees[1] = -fmaxf(pass, 0) * lift - 0.05f;
    return pose;
}

static Pose run(float stride) {
    Pose pose = step(stride, 0.75f, 1.5f, 0.2f);
    pose.height += fabsf(sinf(stride)) * 1.6f;
    return pose;
}

// On the ground with one knee up.
static Pose sitDown(float time) {
    float breath = sinf(time * 1.8f);
    Pose pose = stand(time);
    pose.height = -LEG + 1.05f;
    pose.bodyPitch = 0.05f + breath * 0.01f;
    setLimbs(pose, -0.75f, -0.6f, -2.5f, -1.8f);
    pose.knees[0] = -2.1f;
    pose.knees[1] = -0.5f;
    setArms(pose, 0.02f, 0.45f);
    return pose;
}

// Curled up around the knees.
static Pose doze(float time) {
    float breath = sinf(time * 1.5f);
    Pose pose = {};
    pose.height = -LEG + 1.05f;
    pose.bodyPitch = 0.3f + breath * 0.015f;
    pose.headPitch = 0.42f + breath * 0.03f;
    pose.headTilt = 0.22f;
    pose.tailPitch = -0.35f;
    setLimbs(pose, -0.95f, -1.05f, -2.65f, -2.65f);
    pose.knees[0] = pose.knees[1] = -2.35f;
    setArms(pose, 0.1f, 1.0f);
    pose.armTwist[0] = pose.armTwist[1] = -0.9f;
    return pose;
}

static Pose jump(float time) {
    float lift = sinf(PI * Clamp(time / HOP_TIME, 0, 1));
    Pose pose = {};
    pose.height = lift * 3;
    pose.headPitch = -0.15f * lift;
    pose.tailPitch = lift * 0.2f;
    setArms(pose, 0.1f + lift * 2.4f, 0.3f);
    setLimbs(pose, 0, 0, lift * 0.1f, lift * -0.5f);
    pose.knees[0] = -lift * 1.3f;
    pose.knees[1] = -lift * 0.9f;
    return pose;
}

static Pose wave(float time) {
    Pose pose = stand(time);
    pose.headYaw = 0.08f;
    pose.headTilt = -0.12f;
    // The forearm goes from side to side with the palm to the front.
    pose.limbs[0] = -0.15f;
    pose.armRaise[0] = 1.75f;
    pose.armTwist[0] = PI / 2;
    pose.elbows[0] = 1.1f + sinf(time * 9) * 0.32f;
    return pose;
}

static Pose dance(float time) {
    float beat = sinf(time * 6), half = sinf(time * 3);
    Pose pose = {};
    crouch(pose, 0.12f + 0.22f * fabsf(beat));
    pose.bodySway = half * 0.35f;
    pose.headYaw = half * -0.2f;
    pose.headTilt = beat * 0.12f;
    pose.headPitch = -0.1f;
    pose.tailYaw = half * -0.12f;
    pose.tailPitch = 0.06f;
    pose.limbs[2] += beat * 0.16f;
    pose.limbs[3] -= beat * 0.16f;
    for (int i = 0; i < 2; i++) {
        float side = i == 0 ? beat : -beat;
        pose.armRaise[i] = 1.1f + side * 0.8f;
        pose.limbs[i] = -0.3f;
        pose.armTwist[i] = 1.1f;
        pose.elbows[i] = 1.1f - side * 0.5f;
    }
    return pose;
}

static Pose twirl(float stride) {
    Pose pose = step(stride, 0.14f, 0.5f, 0);
    pose.headPitch = -0.15f;
    pose.tailPitch = 0.25f;
    setArms(pose, 1.35f, 0.25f);
    pose.limbs[0] = pose.limbs[1] = 0;
    return pose;
}

// Kicks at first, then hangs loosely.
static Pose dangle(float time) {
    float kick = sinf(time * 15) * (0.1f + 0.5f * expf(-time * 1.2f));
    Pose pose = {};
    pose.height = 2;
    pose.headPitch = 0.05f + sinf(time * 2.5f) * 0.05f;
    pose.headYaw = sinf(time * 1.7f) * 0.25f;
    pose.tailPitch = 0.08f;
    setArms(pose, 0.7f, 0.5f);
    pose.armRaise[0] += kick * 0.5f;
    pose.armRaise[1] -= kick * 0.5f;
    setLimbs(pose, 0, 0, kick - 0.25f, -kick - 0.25f);
    pose.knees[0] = -0.6f + kick * 0.6f;
    pose.knees[1] = -0.6f - kick * 0.6f;
    return pose;
}

static Pose drop(float time) {
    float fall = Clamp(time / FALL_TIME, 0, 1);
    Pose pose = {};
    pose.height = 2 * (1 - fall * fall);
    pose.tailPitch = 0.4f * (1 - fall);
    setArms(pose, Lerp(1.9f, 0.7f, fall), 0.4f);
    if (fall == 1) {
        crouch(pose, 0.75f);
        pose.bodyPitch = 0.3f;
    }
    return pose;
}

Pose animateBiped(Action action, float time, float stride, const TailStyle &) {
    switch (action) {
        case Action::Walk: return step(stride, 0.36f, 0.75f, 0.02f);
        case Action::Run: return run(stride);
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
