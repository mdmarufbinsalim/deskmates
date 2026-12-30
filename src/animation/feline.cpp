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

Pose animateFeline(Action action, float time, float stride, const TailStyle &tail) {
    if (action == Action::Sleep) return curlUp(time);
    return animateQuadruped(action, time, stride, tail);
}
