#include "animation/animation.h"
#include "raymath.h"

// The back curves away to one side, the head rests on the front
// paws and the tail wraps around to meet them.
static Pose curlUp(float time) {
    float breath = sinf(time * 1.6f);
    Pose pose = {};
    pose.height = -3.0f + breath * 0.08f;
    pose.bodySway = 1.15f;
    pose.slump = 0.17f;
    pose.flatten = 0.28f;
    pose.spineCurl = -1.5f;
    pose.headYaw = 0.1f;
    pose.headPitch = 0.05f + breath * 0.015f;
    pose.headDrop = 1.75f + breath * 0.06f;
    pose.tailYaw = 0.75f;
    pose.tailCurl = 2.1f;
    pose.tailPitch = -0.05f;
    pose.tailDrop = 2.7f;
    pose.wristBend = -1.4f;
    setLimbs(pose, -1.5f, -1.5f, -1.5f, -1.5f);
    return pose;
}

// Bent round like a C, with the head after a tail that keeps slipping away. It
// turns left, the way the body spins.
static Pose chaseTail(float time, float stride) {
    float lunge = sinf(time * 5);
    float step = sinf(stride), lift = cosf(stride);
    Pose pose = {};
    pose.height = -0.35f + fabsf(lift) * 0.5f;
    pose.bodyPitch = 0.08f + lunge * 0.05f;
    pose.bodySway = lunge * 0.35f;  // speeds up and slows down
    pose.spineCurl = 1.75f + lunge * 0.2f;
    pose.headYaw = 1.15f + lunge * 0.2f;
    pose.headPitch = 0.32f - lunge * 0.12f;
    pose.headDrop = 1.3f + lunge * 0.3f;
    pose.tailYaw = -0.65f + sinf(time * 5 - 0.9f) * 0.2f;
    pose.tailCurl = -1.5f;
    pose.tailPitch = 0.1f + lift * 0.08f;
    setLimbs(pose, step * 0.75f - 0.15f, -step * 0.75f - 0.15f, -step * 0.5f, step * 0.5f);
    return pose;
}

Pose animateFeline(Action action, float time, float stride, const TailStyle &tail) {
    if (action == Action::Sleep) return curlUp(time);
    if (action == Action::ChaseTail) return chaseTail(time, stride);
    Pose pose = animateQuadruped(action, time, stride, tail);
    // The supple neck takes a smaller head all the way to the ground.
    if (action == Action::FetchPick || (action == Action::FetchDrop && time < BALL_DROP_TIME)) {
        pose.headDrop = 1.6f;
        pose.headPitch = 0.55f;
    }
    return pose;
}

Pose animateCurious(Action action, float time, float stride, const TailStyle &tail) {
    Pose pose = animateFeline(action, time, stride, tail);
    if (action != Action::Idle && action != Action::Sit) return pose;
    // Holds each side for a while, then changes over quickly.
    float side = Clamp(sinf(time * 1.1f + 0.5f) * 3, -1, 1);
    side *= 1.5f - 0.5f * side * side;
    pose.headTilt = side * 0.42f;
    pose.headYaw = side * -0.15f;
    return pose;
}
