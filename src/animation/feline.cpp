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

Stroke scratchStroke(float time, int paw) {
    const float rise = 0.55f, period = STROKE_TIME * 2;
    float turn = (time - rise) / period - paw * 0.5f;
    if (turn < 0) return {0, 0};
    float part = turn - floorf(turn);
    return {(int)turn + 1, part < 0.5f ? part * 2 : 2 - part * 2};
}

// Stands up against the post, looking back at the viewer.
static Pose scratch(float time) {
    // Each round starts a little lower than the one before, like the marks.
    auto reach = [&](int paw) {
        Stroke stroke = scratchStroke(time, paw);
        return -1.05f + (stroke.count + 3) % 4 * 0.14f + stroke.progress * 0.5f;
    };
    float left = reach(0), right = reach(1);
    Pose pose = {};
    pose.height = 2.7f - fabsf(left - right) * 0.15f;
    pose.bodyPitch = -1.0f;
    pose.bodySway = SCRATCH_YAW - 0.6f;
    pose.headLevel = 1;
    pose.headPitch = -0.08f + sinf(time * 2) * 0.04f;
    pose.headYaw = -1.35f + sinf(time * 1.3f) * 0.12f;
    pose.tailPitch = 0.25f;
    pose.tailYaw = sinf(time * 3) * 0.35f;
    setLimbs(pose, left, right, 1.0f, 1.0f);
    return pose;
}

Pose animateFeline(Action action, float time, float stride, const TailStyle &tail) {
    if (action == Action::Sleep) return curlUp(time);
    if (action == Action::Scratch) return scratch(time);
    return animateQuadruped(action, time, stride, tail);
}
