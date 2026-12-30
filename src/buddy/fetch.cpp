#include "buddy/fetch.h"
#include "raymath.h"

// From the middle of the body to a ball at the mouth, and to one it bows to.
const float REACH = 11, BOW_REACH = 14;
const float ROLL_TIME = 0.4f;  // from the one to the other
// The ball gets ahead by a third of this, and has to stay inside the window.
const int SHORTEST_THROW = 280, LONGEST_THROW = 380;
const int MOST_RISE = 80;
const float MONITOR_MARGIN = VIEW_SIZE / 2.0f;
const float FLIGHT_SHARE = 0.85f;  // of the time it takes to run there
const float PICK_DELAY = 0.25f, DROP_DELAY = 0.3f;  // lets the head reach the ground first

static Vector2 inFront(Vector2 position, float yaw, float reach) {
    Vector2 offset = Vector2Subtract(screenOffset({sinf(yaw) * reach, 0, cosf(yaw) * reach}),
                                     screenOffset({0, 0, 0}));
    return Vector2Add(position, offset);
}

static Rectangle monitorAround(Vector2 position) {
    for (int i = 0; i < GetMonitorCount(); i++) {
        Vector2 corner = GetMonitorPosition(i);
        Rectangle area = {corner.x, corner.y, (float)GetMonitorWidth(i), (float)GetMonitorHeight(i)};
        if (CheckCollisionPointRec(position, area)) return area;
    }
    return {position.x - LONGEST_THROW * 2, position.y - LONGEST_THROW * 2, LONGEST_THROW * 4, LONGEST_THROW * 4};
}

// Where to run to: mostly sideways, and never off the monitor.
static Vector2 throwTarget(Vector2 position) {
    Rectangle area = monitorAround(position);
    float distance = (float)GetRandomValue(SHORTEST_THROW, LONGEST_THROW);
    float side = GetRandomValue(0, 1) ? 1.0f : -1.0f;
    float x = position.x + side * distance;
    if (x < area.x + MONITOR_MARGIN || x > area.x + area.width - MONITOR_MARGIN) x = position.x - side * distance;
    float y = position.y + GetRandomValue(-MOST_RISE, MOST_RISE);
    return {x, Clamp(y, area.y + MONITOR_MARGIN, area.y + area.height - MONITOR_MARGIN)};
}

void startFetch(Buddy &buddy) {
    buddy.ball.spot = inFront(buddy.position, buddy.restYaw, BOW_REACH);
    buddy.ball.grip = 0;
}

bool continueFetch(Buddy &buddy) {
    switch (buddy.action) {
        case Action::Fetch: {
            buddy.fetchStart = buddy.position;
            buddy.target = throwTarget(buddy.position);
            Vector2 way = Vector2Subtract(buddy.target, buddy.position);
            throwBall(buddy.ball, inFront(buddy.target, facing(way), REACH),
                      Vector2Length(way) / buddy.character->runSpeed * FLIGHT_SHARE);
            startAction(buddy, Action::FetchChase);
            return true;
        }
        case Action::FetchChase: startAction(buddy, Action::FetchPick); return true;
        case Action::FetchPick:
            buddy.target = buddy.fetchStart;
            startAction(buddy, Action::FetchCarry);
            return true;
        case Action::FetchCarry: startAction(buddy, Action::FetchDrop); return true;
        case Action::FetchDrop:
            if (GetRandomValue(0, 1)) return false;
            startAction(buddy, Action::Fetch);
            return true;
        default: return false;
    }
}

bool isFetching(const Buddy &buddy) {
    return buddy.action >= Action::Fetch && buddy.action <= Action::FetchDrop;
}

void updateFetch(Buddy &buddy, float dt) {
    float time = buddy.actionTime;
    bool gripped = false;
    switch (buddy.action) {
        case Action::Fetch: bounceBall(buddy.ball, time, 3.5f); break;
        case Action::FetchChase: flyBall(buddy.ball, time); break;
        case Action::FetchPick: gripped = time > PICK_DELAY; break;
        case Action::FetchCarry: gripped = true; break;
        case Action::FetchDrop: {
            float released = fmaxf(time - DROP_DELAY, 0);
            gripped = released == 0;
            buddy.ball.spot = inFront(buddy.position, buddy.restYaw,
                                      Lerp(REACH, BOW_REACH, fminf(released / ROLL_TIME, 1)));
            bounceBall(buddy.ball, released, 1.5f);
            break;
        }
        default: break;
    }
    updateBall(buddy.ball, isFetching(buddy), gripped, dt);
}
