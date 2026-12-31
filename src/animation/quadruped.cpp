#include "animation/animation.h"
#include "raymath.h"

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
    setLimbs(pose, swing, -swing, -swing, swing);
    return pose;
}

static Pose run(float stride) {
    float front = sinf(stride) * 1.0f, back = sinf(stride + 2.4f) * 1.0f;
    Pose pose = {};
    pose.height = 0.6f + sinf(stride + 1.2f) * 0.9f;
    pose.bodyPitch = cosf(stride) * 0.16f;
    pose.headPitch = -pose.bodyPitch;
    pose.tailPitch = 0.1f + sinf(stride) * 0.2f;
    setLimbs(pose, front, front + 0.25f, back, back + 0.25f);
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
    setLimbs(pose, 0.6f, 0.6f, -0.9f, -0.9f);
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
    setLimbs(pose, -1.5f, -1.5f, -1.5f, -1.5f);
    return pose;
}

static Pose hop(float time) {
    float lift = sinf(PI * Clamp(time / HOP_TIME, 0, 1));
    Pose pose = {};
    pose.height = lift * 5.5f;
    pose.headPitch = lift * -0.25f;
    pose.tailPitch = 0.5f + lift * 0.5f;
    setLimbs(pose, lift * -0.7f, lift * -0.7f, lift * 0.7f, lift * 0.7f);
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
        setLimbs(pose, -1.4f, -1.4f, -0.3f, -0.3f);
        return pose;
    }
    float leap = Clamp((time - POUNCE_CROUCH_TIME) / POUNCE_LEAP_TIME, 0, 1);
    float lift = sinf(PI * leap);
    pose.height = lift * 7;
    pose.bodyPitch = Lerp(-0.6f, 0.6f, leap) * lift;
    pose.headPitch = leap * 0.3f;
    pose.tailPitch = 0.3f + lift * 0.4f;
    setLimbs(pose, lift * -1.1f, lift * -1.1f, lift * 1.0f, lift * 1.0f);
    return pose;
}

static Pose stretch(float time) {
    Pose pose = {};
    pose.height = -1.2f;
    pose.bodyPitch = 0.35f + sinf(time * 3) * 0.03f;
    pose.headPitch = -0.55f;
    pose.tailPitch = 1.0f;
    pose.tailYaw = sinf(time * 3) * 0.2f;
    setLimbs(pose, -1.45f, -1.45f, -0.35f, -0.35f);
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
    setLimbs(pose, -0.9f + paw, -0.9f - paw, -0.3f, -0.3f);
    return pose;
}

static Pose chaseTail(float stride) {
    Pose pose = walk(stride, {0.3f, 0, 0});
    pose.headYaw = 0.8f;
    pose.tailYaw = -0.8f;
    return pose;
}

const float CARRIED_HEIGHT = 2.2f;  // leaves room for the ears above

// Kicks at first, then hangs loosely.
static Pose dangle(float time) {
    float kick = sinf(time * 17) * (0.15f + 0.6f * expf(-time * 1.2f));
    Pose pose = {};
    pose.height = CARRIED_HEIGHT;
    pose.bodyPitch = -1.05f;
    pose.headPitch = 0.85f + sinf(time * 2.5f) * 0.05f;
    pose.headYaw = sinf(time * 1.7f) * 0.25f;
    pose.tailPitch = -0.5f;
    pose.tailYaw = sinf(time * 5) * 0.4f;
    setLimbs(pose, 0.35f + kick, 0.35f - kick, 0.75f - kick, 0.75f + kick);
    return pose;
}

static Pose drop(float time) {
    float fall = Clamp(time / FALL_TIME, 0, 1);
    Pose pose = {};
    pose.height = CARRIED_HEIGHT * (1 - fall * fall);
    pose.tailPitch = 1.0f - fall * 0.7f;
    setLimbs(pose, -0.4f, -0.4f, 0.4f, 0.4f);
    if (fall == 1) {
        pose.height = -1.5f;
        pose.headPitch = 0.15f;
        setLimbs(pose, -0.8f, -0.8f, 0.8f, 0.8f);
    }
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

const float SCREEN_LOOK_TIME = 1.9f;
const float SCREEN_RISE_TIME = 0.45f;
const float SCREEN_STROKE_TIME = 0.42f;  // from one paw to the next
const float SCREEN_END = SCREEN_LOOK_TIME + SCREEN_RISE_TIME + SCREEN_STROKES * SCREEN_STROKE_TIME;

float screenStroke(float time, int stroke) {
    float begin = SCREEN_LOOK_TIME + SCREEN_RISE_TIME + stroke * SCREEN_STROKE_TIME;
    return Clamp((time - begin) / SCREEN_RAKE_TIME, 0, 1);
}

// Sits and looks up at the viewer, with the head to one side and then the other.
static Pose watchScreen(float time) {
    Pose pose = sit(time);
    float side = Clamp(sinf(time * 2.9f) * 3, -1, 1);
    pose.headYaw = 0;
    pose.headPitch = 0.2f;
    pose.headTilt = side * 0.3f;
    return pose;
}

// Stands up against the glass between it and the viewer.
static Pose scratchScreen(float time) {
    if (time < SCREEN_LOOK_TIME || time > SCREEN_END) return watchScreen(time);
    float reach[2] = {-2.0f, -2.0f};
    for (int i = 0; i < SCREEN_STROKES; i++) {
        float down = screenStroke(time, i);
        if (down > 0) reach[i % 2] = down < 1 || i + 2 >= SCREEN_STROKES || screenStroke(time, i + 1) == 0
                                         ? -2.0f + 1.7f * down : -2.0f;
    }
    float lean = reach[0] - reach[1];
    Pose pose = {};
    pose.height = 2.6f;
    pose.bodyPitch = -1.1f;
    pose.bodySway = lean * 0.06f;
    pose.headLevel = 1;
    pose.headPitch = -0.3f;
    pose.headTilt = lean * 0.08f;
    pose.tailYaw = sinf(time * 9) * 0.5f;
    pose.tailPitch = 0.3f;
    setLimbs(pose, reach[0], reach[1], 1.1f, 1.1f);
    // Down and inwards.
    for (int paw = 0; paw < 2; paw++) pose.armRaise[paw] = Remap(reach[paw], -2, -0.3f, 0.6f, 0.1f);
    return pose;
}

// Down on its elbows with the tail up, ready to play.
static Pose playBow(float time) {
    float wag = sinf(time * 15);
    Pose pose = {};
    pose.height = -1.1f + fabsf(sinf(time * 7.5f)) * 0.3f;
    pose.bodyPitch = 0.36f;
    pose.bodySway = wag * 0.06f;
    pose.headPitch = -0.2f;
    pose.tailPitch = 0.8f;
    pose.tailYaw = wag * 0.6f;
    setLimbs(pose, -1.4f, -1.4f, -0.35f, -0.35f);
    return pose;
}

static Pose reachDown(float time) {
    Pose pose = {};
    pose.height = -1.3f;
    pose.bodyPitch = 0.42f;
    pose.tailPitch = 0.6f;
    pose.tailYaw = sinf(time * 15) * 0.5f;
    setLimbs(pose, -0.95f, -0.75f, -0.4f, -0.4f);
    return pose;
}

static Pose carryBall(float time, float stride) {
    Pose pose = run(stride);
    pose.height *= 0.7f;
    pose.headPitch -= 0.12f;
    pose.tailPitch = 0.7f;
    pose.tailYaw = sinf(time * 15) * 0.4f;
    return pose;
}

static Pose dropBall(float time) {
    return time < BALL_DROP_TIME ? reachDown(time) : playBow(time);
}

Pose animateQuadruped(Action action, float time, float stride, const TailStyle &tail) {
    if (action == Action::Scratch) return scratch(time);
    switch (action) {
        case Action::ScratchScreen: return scratchScreen(time);
        case Action::Walk: return walk(stride, tail);
        case Action::Run: return run(stride);
        case Action::Sit: return sit(time);
        case Action::Sleep: return sleep(time);
        case Action::Hop: return hop(time);
        case Action::Pounce: return pounce(time);
        case Action::Stretch: return stretch(time);
        case Action::Groom: return groom(time);
        case Action::Dig: return dig(time);
        case Action::Fetch: return playBow(time);
        case Action::FetchChase: return run(stride);
        case Action::FetchPick: return reachDown(time);
        case Action::FetchCarry: return carryBall(time, stride);
        case Action::FetchDrop: return dropBall(time);
        case Action::Dangle: return dangle(time);
        case Action::Drop: return drop(time);
        case Action::ChaseTail: return chaseTail(stride);
        default: return idle(time, tail);
    }
}
