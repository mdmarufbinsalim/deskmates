#include "buddy.h"
#include "raymath.h"

const float TURN_SPEED = 8.0f;
const float BLEND_SPEED = 14.0f;
const float POUNCE_SPEED = 280.0f;
const float SPIN_SPEED = 7.0f;

const std::vector<Character> CHARACTERS = {
    {"Fox", {255, 138, 61, 255}, loadFox, animate, 130, 340, {0.5f, 6.0f, 0.45f},
     {Action::Walk, Action::Walk, Action::Run, Action::Run, Action::Idle, Action::Sit,
      Action::Pounce, Action::Pounce, Action::Sleep}},
    {"Cat", {129, 150, 255, 255}, loadCat, animate, 100, 300, {1.1f, 2.0f, 0.3f},
     {Action::Walk, Action::Walk, Action::Run, Action::Idle, Action::Sit, Action::Groom,
      Action::Groom, Action::Stretch, Action::Sleep, Action::Sleep}},
    {"Dog", {245, 180, 60, 255}, loadDog, animate, 140, 360, {0.8f, 13.0f, 0.6f},
     {Action::Walk, Action::Walk, Action::Run, Action::Run, Action::Idle, Action::Sit,
      Action::Dig, Action::Dig, Action::ChaseTail, Action::ChaseTail, Action::Sleep}},
    {"Girl", {255, 111, 158, 255}, loadGirl, animateGirl, 90, 230, {0, 0, 0},
     {Action::Walk, Action::Walk, Action::Run, Action::Idle, Action::Sit, Action::Wave,
      Action::Wave, Action::Dance, Action::Dance, Action::Twirl, Action::Sleep}},
};

static Vector2 randomSpot() {
    int monitor = GetRandomValue(0, GetMonitorCount() - 1);
    Vector2 corner = GetMonitorPosition(monitor);
    int margin = VIEW_SIZE / 2;
    return {corner.x + GetRandomValue(margin, GetMonitorWidth(monitor) - margin),
            corner.y + GetRandomValue(margin, GetMonitorHeight(monitor) - margin)};
}

static float randomSeconds(int low, int high) {
    return GetRandomValue(low * 10, high * 10) / 10.0f;
}

static float actionLength(Action action) {
    switch (action) {
        case Action::Walk:
        case Action::Run: return 60;  // normally ends on arrival
        case Action::Hop: return HOP_TIME;
        case Action::Pounce: return POUNCE_CROUCH_TIME + POUNCE_LEAP_TIME;
        case Action::Stretch: return 2.5f;
        case Action::Sleep: return randomSeconds(10, 20);
        default: return randomSeconds(3, 6);
    }
}

void startAction(Buddy &buddy, Action action) {
    buddy.action = action;
    buddy.actionTime = 0;
    buddy.actionLength = actionLength(action);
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

static bool facesTarget(Action action) {
    return action == Action::Walk || action == Action::Run || action == Action::Pounce;
}

// Mud lives in the buddy's window, so move it back as the window moves on.
static Vector3 groundShift(Vector2 moved) {
    float voxelsPerPixel = CAMERA.fovy / VIEW_SIZE;
    Vector3 view = Vector3Normalize(Vector3Subtract(CAMERA.position, CAMERA.target));
    return {-moved.x * voxelsPerPixel, 0, -moved.y * voxelsPerPixel / view.y};
}

void updateBuddy(Buddy &buddy, float dt) {
    Vector2 before = buddy.position;
    buddy.actionTime += dt;

    float targetYaw = buddy.restYaw;
    if (facesTarget(buddy.action)) {
        // The offset keeps the face partly visible when moving sideways.
        Vector2 direction = Vector2Normalize(Vector2Subtract(buddy.target, buddy.position));
        targetYaw = atan2f(direction.x, direction.y + 0.35f);
        buddy.restYaw = direction.x < 0 ? -0.6f : 0.6f;

        float distance = currentSpeed(buddy) * dt;
        buddy.position = Vector2MoveTowards(buddy.position, buddy.target, distance);
        buddy.stride = fmodf(buddy.stride + distance * (buddy.action == Action::Run ? 0.045f : 0.09f),
                           2 * PI);
    }

    if (buddy.held)
        buddy.position = Vector2Lerp(buddy.position, buddy.holdSpot, fminf(10 * dt, 1));

    bool arrived = Vector2Distance(buddy.position, buddy.target) < 1.0f;
    if (arrived) buddy.target = randomSpot();
    bool travelling = buddy.action == Action::Walk || buddy.action == Action::Run;
    if (buddy.actionTime >= buddy.actionLength || (travelling && arrived)) startNextAction(buddy);

    if (buddy.action == Action::ChaseTail || buddy.action == Action::Twirl) {
        buddy.yaw += SPIN_SPEED * dt;
        buddy.stride = fmodf(buddy.stride + 14 * dt, 2 * PI);
    } else {
        float turn = remainderf(targetYaw - buddy.yaw, 2 * PI);
        buddy.yaw += turn * fminf(TURN_SPEED * dt, 1);
    }
    Pose goal = buddy.character->animate(buddy.action, buddy.actionTime, buddy.stride, buddy.character->tail);
    buddy.pose = blend(buddy.pose, goal, fminf(BLEND_SPEED * dt, 1));

    if (buddy.action == Action::Dig && buddy.actionTime > 0.3f) throwMud(buddy.mud, buddy.yaw, dt);
    updateMud(buddy.mud, groundShift(Vector2Subtract(buddy.position, before)), dt);
}

static bool eyesClosed(const Buddy &buddy) {
    if (buddy.action == Action::Sleep || buddy.action == Action::Stretch) return true;
    return fmodf(buddy.actionTime, 3.0f) > 2.85f;
}

static void drawSnores(const Buddy &buddy) {
    for (int i = 0; i < 3; i++) {
        float age = fmodf(buddy.actionTime * 0.4f + i / 3.0f, 1.0f);
        int size = 10 + (int)(age * 3) * 5;
        int x = VIEW_SIZE / 2 + (int)(buddy.yaw < 0 ? -30 - age * 25 : 30 + age * 25);
        int y = 90 - (int)(age * 60);
        DrawText("z", x + 1, y + 1, size, BLACK);
        DrawText("z", x, y, size, WHITE);
    }
}

void drawBuddy(const Buddy &buddy, const CharacterModel &model, RenderTexture2D canvas) {
    BeginTextureMode(canvas);
    ClearBackground(BLANK);
    BeginMode3D(CAMERA);
    drawCharacter(model, buddy.pose, buddy.yaw, eyesClosed(buddy));
    drawMud(buddy.mud);
    EndMode3D();
    if (buddy.action == Action::Sleep) {
        BeginMode2D({{0, 0}, {0, 0}, 0, (float)SMOOTHING});
        drawSnores(buddy);
        EndMode2D();
    }
    EndTextureMode();
}
