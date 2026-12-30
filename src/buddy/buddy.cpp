#include "buddy/buddy.h"
#include "raymath.h"

const float TURN_SPEED = 8.0f;
const float BLEND_SPEED = 14.0f;
const float POUNCE_SPEED = 280.0f;
const float SPIN_SPEED = 7.0f;
const float SPIN_STRIDE_SPEED = 14.0f;
const float HOLD_SPEED = 10.0f;
const float DIG_DELAY = 0.3f;  // lets the paws reach the ground first

static Vector2 randomSpot() {
    int monitor = GetRandomValue(0, GetMonitorCount() - 1);
    Vector2 corner = GetMonitorPosition(monitor);
    int margin = VIEW_SIZE / 2;
    return {corner.x + GetRandomValue(margin, GetMonitorWidth(monitor) - margin),
            corner.y + GetRandomValue(margin, GetMonitorHeight(monitor) - margin)};
}

static float randomLength(const ActionInfo &info) {
    if (info.minSeconds == info.maxSeconds) return info.minSeconds;
    return GetRandomValue((int)(info.minSeconds * 10), (int)(info.maxSeconds * 10)) / 10.0f;
}

void startAction(Buddy &buddy, Action action) {
    buddy.action = action;
    buddy.actionTime = 0;
    buddy.actionLength = randomLength(actionInfo(action));
}

Buddy createBuddy(const Character &character) {
    Buddy buddy = {};
    buddy.character = &character;
    buddy.position = randomSpot();
    buddy.target = randomSpot();
    buddy.restYaw = 0.6f;
    buddy.mud = loadMud();
    startAction(buddy, Action::Idle);
    return buddy;
}

static void startNextAction(Buddy &buddy) {
    // Mud can't be drawn outside the window, so stay until it has gone.
    if (!buddy.mud.clods.empty()) {
        startAction(buddy, Action::Idle);
        buddy.actionLength = 3;
        return;
    }
    if (buddy.held) {
        startAction(buddy, Action::Idle);
        return;
    }

    const std::vector<Action> &habits = buddy.character->habits;
    Action next;
    do next = habits[GetRandomValue(0, (int)habits.size() - 1)];
    while (next == buddy.action);
    startAction(buddy, next);
}

static float currentSpeed(const Buddy &buddy) {
    switch (buddy.action) {
        case Action::Walk: return buddy.character->walkSpeed;
        case Action::Run: return buddy.character->runSpeed;
        case Action::Pounce: return buddy.actionTime > POUNCE_CROUCH_TIME ? POUNCE_SPEED : 0;
        default: return 0;
    }
}

// Mud lives in the buddy's window, so move it back as the window moves on.
static Vector3 groundShift(Vector2 moved) {
    float voxelsPerPixel = CAMERA.fovy / VIEW_SIZE;
    Vector3 view = Vector3Normalize(Vector3Subtract(CAMERA.position, CAMERA.target));
    return {-moved.x * voxelsPerPixel, 0, -moved.y * voxelsPerPixel / view.y};
}

// Returns the direction to face.
static float moveToTarget(Buddy &buddy, float dt) {
    // The offset keeps the face partly visible when moving sideways.
    Vector2 direction = Vector2Normalize(Vector2Subtract(buddy.target, buddy.position));
    buddy.restYaw = direction.x < 0 ? -0.6f : 0.6f;

    float distance = currentSpeed(buddy) * dt;
    float stridePerPixel = buddy.action == Action::Run ? 0.045f : 0.09f;
    buddy.position = Vector2MoveTowards(buddy.position, buddy.target, distance);
    buddy.stride = fmodf(buddy.stride + distance * stridePerPixel, 2 * PI);
    return atan2f(direction.x, direction.y + 0.35f);
}

static void turn(Buddy &buddy, float targetYaw, float dt) {
    if (actionInfo(buddy.action).has(SPINS)) {
        buddy.yaw += SPIN_SPEED * dt;
        buddy.stride = fmodf(buddy.stride + SPIN_STRIDE_SPEED * dt, 2 * PI);
        return;
    }
    float difference = remainderf(targetYaw - buddy.yaw, 2 * PI);
    buddy.yaw += difference * fminf(TURN_SPEED * dt, 1);
}

static void updatePose(Buddy &buddy, float dt) {
    const Character &character = *buddy.character;
    Pose goal = character.animate(buddy.action, buddy.actionTime, buddy.stride, character.tail);
    buddy.pose = blend(buddy.pose, goal, fminf(BLEND_SPEED * dt, 1));
}

void updateBuddy(Buddy &buddy, float dt) {
    Vector2 before = buddy.position;
    buddy.actionTime += dt;

    const ActionInfo &info = actionInfo(buddy.action);
    float targetYaw = info.has(MOVES_TO_TARGET) ? moveToTarget(buddy, dt) : buddy.restYaw;
    if (buddy.held)
        buddy.position = Vector2Lerp(buddy.position, buddy.holdSpot, fminf(HOLD_SPEED * dt, 1));

    bool arrived = Vector2Distance(buddy.position, buddy.target) < 1.0f;
    if (arrived) buddy.target = randomSpot();
    if (buddy.actionTime >= buddy.actionLength || (arrived && info.has(ENDS_ON_ARRIVAL)))
        startNextAction(buddy);

    turn(buddy, targetYaw, dt);
    updatePose(buddy, dt);

    if (buddy.action == Action::Dig && buddy.actionTime > DIG_DELAY)
        throwMud(buddy.mud, buddy.yaw, dt);
    updateMud(buddy.mud, groundShift(Vector2Subtract(buddy.position, before)), dt);
}
