#include "buddy/buddy.h"
#include "buddy/fetch.h"
#include "raymath.h"

const float TURN_SPEED = 8.0f;
const float BLEND_SPEED = 14.0f;
const float POUNCE_SPEED = 280.0f;
const float SPIN_SPEED = 7.0f;
const float SPIN_STRIDE_SPEED = 14.0f;
const float CARRY_SPEED = 0.7f;  // of running
const float HOLD_SPEED = 10.0f;
const float DIG_DELAY = 0.3f;  // lets the paws reach the ground first
const float SWING_PER_SPEED = 0.0007f;  // radians for each pixel per second
const float SWING_LIMIT = 0.9f;
const float PICK_UP_JOLT = 5.0f;
const float LANDING_JOLT = -8.0f;
// From the cursor. It stops far enough away to leave what is under the cursor clickable.
const float FOLLOW_STOP = 110, FOLLOW_START = 160;

static Vector2 randomSpot() {
    int monitor = GetRandomValue(0, GetMonitorCount() - 1);
    Vector2 corner = GetMonitorPosition(monitor);
    int margin = VIEW_SIZE / 2;
    return {corner.x + GetRandomValue(margin, GetMonitorWidth(monitor) - margin),
            corner.y + GetRandomValue(margin, GetMonitorHeight(monitor) - margin)};
}

Vector2 fitOnMonitor(Vector2 position, float margin) {
    for (int i = 0; i < GetMonitorCount(); i++) {
        Vector2 corner = GetMonitorPosition(i);
        float width = (float)GetMonitorWidth(i), height = (float)GetMonitorHeight(i);
        if (!CheckCollisionPointRec(position, {corner.x, corner.y, width, height})) continue;
        return {Clamp(position.x, corner.x + margin, corner.x + width - margin),
                Clamp(position.y, corner.y + margin, corner.y + height - margin)};
    }
    return position;
}

static float randomLength(const ActionInfo &info) {
    if (info.minSeconds == info.maxSeconds) return info.minSeconds;
    return GetRandomValue((int)(info.minSeconds * 10), (int)(info.maxSeconds * 10)) / 10.0f;
}

void startAction(Buddy &buddy, Action action) {
    buddy.action = action;
    buddy.actionTime = 0;
    buddy.asked = false;
    buddy.actionLength = randomLength(actionInfo(action));
    if (action == Action::Fetch) startFetch(buddy);
}

void askFor(Buddy &buddy, Action action) {
    startAction(buddy, action);
    buddy.asked = true;
}

Buddy createBuddy(const Character &character) {
    Buddy buddy = {};
    buddy.character = &character;
    buddy.position = randomSpot();
    buddy.target = randomSpot();
    buddy.restYaw = 0.6f;
    buddy.mud = loadMud();
    buddy.scratchPost = loadScratchPost();
    buddy.screenMarks = loadScreenMarks();
    buddy.ball = loadBall();
    buddy.snores = loadSnores();
    startAction(buddy, Action::Idle);
    return buddy;
}

void pickUp(Buddy &buddy) {
    buddy.napping = false;
    buddy.stretchSpeed = PICK_UP_JOLT;
    startAction(buddy, Action::Dangle);
}

void dropToSleep(Buddy &buddy, Vector2 spot) {
    buddy.napping = true;
    buddy.napSpot = spot;
    startAction(buddy, Action::Drop);
}

void wake(Buddy &buddy) {
    buddy.napping = false;
}

static bool isFollowing(const Buddy &buddy) { return buddy.following && buddy.cursorSeen; }

static bool staysInPlace(Action action) {
    return !actionInfo(action).has(MOVES_TO_TARGET) && action != Action::Fetch;
}

static void startNextAction(Buddy &buddy) {
    if (buddy.napping) {
        startAction(buddy, Action::Sleep);
        buddy.actionLength = INFINITY;
        return;
    }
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
    if (continueFetch(buddy)) return;
    if (isFollowing(buddy) && buddy.action == Action::Run) {
        startAction(buddy, Action::Idle);
        return;
    }

    const std::vector<Action> &habits = buddy.character->habits;
    Action next;
    do next = habits[GetRandomValue(0, (int)habits.size() - 1)];
    while (next == buddy.action || (isFollowing(buddy) && !staysInPlace(next)));
    startAction(buddy, next);
}

static void follow(Buddy &buddy) {
    bool busy = buddy.held || buddy.napping || buddy.asked || buddy.action == Action::Dangle ||
                isFetching(buddy);
    if (!isFollowing(buddy) || busy) return;
    Vector2 away = Vector2Subtract(buddy.position, buddy.cursor);
    if (buddy.action != Action::Run && Vector2Length(away) > FOLLOW_START)
        startAction(buddy, Action::Run);
    if (buddy.action != Action::Run) return;
    Vector2 beside = Vector2Add(buddy.cursor, Vector2Scale(Vector2Normalize(away), FOLLOW_STOP));
    buddy.target = fitOnMonitor(beside, REACH_MARGIN);
}

static float currentSpeed(const Buddy &buddy) {
    switch (buddy.action) {
        case Action::Walk: return buddy.character->walkSpeed;
        case Action::Run:
        case Action::FetchChase: return buddy.character->runSpeed;
        case Action::FetchCarry: return buddy.character->runSpeed * CARRY_SPEED;
        case Action::Pounce: return buddy.actionTime > POUNCE_CROUCH_TIME ? POUNCE_SPEED : 0;
        default: return 0;
    }
}

float facing(Vector2 direction) {
    // The offset keeps the face partly visible when moving sideways.
    direction = Vector2Normalize(direction);
    return atan2f(direction.x, direction.y + 0.35f);
}

// Returns the direction to face.
static float moveToTarget(Buddy &buddy, float dt) {
    Vector2 direction = Vector2Subtract(buddy.target, buddy.position);
    buddy.restYaw = direction.x < 0 ? -0.6f : 0.6f;

    float distance = currentSpeed(buddy) * dt;
    float stridePerPixel = buddy.action == Action::Walk ? 0.09f : 0.045f;
    buddy.position = Vector2MoveTowards(buddy.position, buddy.target, distance);
    buddy.stride = fmodf(buddy.stride + distance * stridePerPixel, 2 * PI);
    return facing(direction);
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

static void updateSpring(float &value, float &speed, float target, float stiffness, float damping,
                         float dt) {
    // Small steps keep it steady when frames are slow.
    const int steps = 1 + (int)(dt * 120);
    dt /= steps;
    for (int i = 0; i < steps; i++) {
        speed += ((target - value) * stiffness - speed * damping) * dt;
        value += speed * dt;
    }
}

static void updateSprings(Buddy &buddy, Vector2 moved, float dt) {
    float lean = 0;
    if (buddy.action == Action::Dangle && dt > 0)
        lean = Clamp(moved.x / dt * SWING_PER_SPEED, -SWING_LIMIT, SWING_LIMIT);
    bool landed = buddy.action == Action::Drop && buddy.actionTime >= FALL_TIME &&
                  buddy.actionTime - dt < FALL_TIME;
    if (landed) buddy.stretchSpeed = LANDING_JOLT;
    float grip = buddy.action == Action::Dangle ? 1.0f : 3.0f;  // settles faster once released
    updateSpring(buddy.swing, buddy.swingSpeed, lean, 80 * grip, 3.5f * grip * grip, dt);
    updateSpring(buddy.stretch, buddy.stretchSpeed, 0, 450, 13, dt);
}

static void updatePose(Buddy &buddy, float dt) {
    const Character &character = *buddy.character;
    Pose goal = character.animate(buddy.action, buddy.actionTime, buddy.stride, character.tail);
    if (actionInfo(buddy.action).has(MIRRORED) && buddy.restYaw < 0) goal = mirror(goal);
    buddy.pose = blend(buddy.pose, goal, fminf(BLEND_SPEED * dt, 1));
}

void updateBuddy(Buddy &buddy, const CharacterModel &model, float dt) {
    Vector2 before = buddy.position;
    buddy.actionTime += dt;

    if (buddy.held && isFetching(buddy)) startAction(buddy, Action::Idle);
    follow(buddy);
    const ActionInfo &info = actionInfo(buddy.action);
    float targetYaw = info.has(MOVES_TO_TARGET) ? moveToTarget(buddy, dt)
                      : info.has(KEEPS_FACING)  ? buddy.yaw
                      : info.has(FACES_VIEWER)  ? 0
                                                : buddy.restYaw;
    if (buddy.action == Action::Dangle)
        buddy.position = buddy.holdSpot;
    else if (buddy.held)
        buddy.position = Vector2Lerp(buddy.position, buddy.holdSpot, fminf(HOLD_SPEED * dt, 1));
    else if (buddy.napping)
        buddy.position = Vector2Lerp(buddy.position, buddy.napSpot, fminf(HOLD_SPEED * dt, 1));

    bool arrived = Vector2Distance(buddy.position, buddy.target) < 1.0f;
    if (arrived) buddy.target = randomSpot();
    if (buddy.actionTime >= buddy.actionLength || (arrived && info.has(ENDS_ON_ARRIVAL)))
        startNextAction(buddy);

    updateSprings(buddy, Vector2Subtract(buddy.position, before), dt);
    turn(buddy, targetYaw, dt);
    updatePose(buddy, dt);

    if (buddy.action == Action::Dig && buddy.actionTime > DIG_DELAY)
        throwMud(buddy.mud, buddy.yaw, dt);
    bool scratching = buddy.action == Action::Scratch;
    if (scratching)
        scratch(buddy.scratchPost, buddy.actionTime, buddy.restYaw < 0 ? -1.0f : 1.0f,
                buddy.character->scratchTop);
    updateScratchPost(buddy.scratchPost, scratching, dt);
    // The menu covers the marks, so they go.
    bool scratchingScreen = buddy.action == Action::ScratchScreen && !buddy.held;
    if (scratchingScreen) {
        Vector2 paws[2];
        for (int i = 0; i < 2; i++) paws[i] = screenOffset(pawPoint(model, buddy.pose, buddy.yaw, i));
        scratchScreen(buddy.screenMarks, buddy.actionTime, paws);
    }
    updateScreenMarks(buddy.screenMarks, scratchingScreen, Vector2Subtract(buddy.position, before), dt);
    updateFetch(buddy, dt);
    updateSnores(buddy.snores, buddy.action == Action::Sleep,
                 screenOffset(headTop(model, buddy.pose, buddy.yaw)), buddy.restYaw < 0 ? -1.0f : 1.0f, dt);
    // Mud lives in the buddy's window, so move it back as the window moves on.
    updateMud(buddy.mud, groundOffset(Vector2Subtract(before, buddy.position)), dt);
}
