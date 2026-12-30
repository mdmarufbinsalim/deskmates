#include "buddy/ball.h"
#include "buddy/buddy.h"
#include "graphics/mesh.h"
#include "graphics/sculpture.h"
#include "raymath.h"

const Color FELT = {206, 232, 62, 255};
const Color SEAM = {250, 252, 240, 255};
const float RADIUS = 1.45f;
const float SEAM_WIDTH = 0.13f;
const float SHOW_TIME = 0.25f;
const float GRIP_TIME = 0.12f;

struct Arc {
    float end, height;  // as a part of the flight
};
const Arc ARCS[] = {{0.45f, 9}, {0.74f, 4}, {0.91f, 1.5f}, {1, 0.4f}};

// The seam is one closed curve that winds around the ball.
static Color paint(Vector3 point) {
    const int steps = 72;
    point = Vector3Normalize(point);
    float nearest = 2;
    for (int i = 0; i < steps; i++) {
        float t = i * 2 * PI / steps;
        Vector3 seam = {0.75f * cosf(t) + 0.25f * cosf(3 * t), 0.75f * sinf(t) - 0.25f * sinf(3 * t),
                        0.866f * sinf(2 * t)};
        nearest = fminf(nearest, Vector3Distance(point, seam));
    }
    return nearest < SEAM_WIDTH ? SEAM : FELT;
}

Ball loadBall() {
    Sculpture shape;
    shape.ellipsoid({0, 0, 0}, {RADIUS, RADIUS, RADIUS}, 0);
    MeshData mesh;
    shape.addTo(mesh, 0.12f, paint);
    Ball ball = {};
    ball.material = loadSmoothMaterial();
    ball.mesh = mesh.upload();
    ball.turn = QuaternionIdentity();
    return ball;
}

void unloadBall(Ball &ball) {
    UnloadMesh(ball.mesh);
    UnloadMaterial(ball.material);
}

void throwBall(Ball &ball, Vector2 landing, float seconds) {
    ball.from = ball.spot;
    ball.landing = landing;
    ball.flightTime = seconds;
}

static float arcHeight(float part) {
    float start = 0;
    for (Arc arc : ARCS) {
        if (part < arc.end) {
            float along = (part - start) / (arc.end - start);
            return 4 * arc.height * along * (1 - along);
        }
        start = arc.end;
    }
    return 0;
}

void flyBall(Ball &ball, float time) {
    float part = Clamp(time / ball.flightTime, 0, 1), left = 1 - part;
    Vector2 before = ball.spot;
    ball.spot = Vector2Lerp(ball.from, ball.landing, 1 - left * left);
    ball.height = arcHeight(part);

    Vector3 moved = groundOffset(Vector2Subtract(ball.spot, before));
    float distance = Vector3Length(moved);
    if (distance == 0) return;
    Quaternion roll = QuaternionFromAxisAngle({moved.z, 0, -moved.x}, distance / RADIUS);
    ball.turn = QuaternionNormalize(QuaternionMultiply(roll, ball.turn));
}

void bounceBall(Ball &ball, float time, float height) {
    ball.height = height * fabsf(sinf(time * 7.5f)) * expf(-time * 2.2f);
}

void updateBall(Ball &ball, bool inUse, bool gripped, float dt) {
    ball.shown = Clamp(ball.shown + (inUse ? dt : -dt) / SHOW_TIME, 0, 1);
    if (inUse) ball.grip = Clamp(ball.grip + (gripped ? dt : -dt) / GRIP_TIME, 0, 1);
}

void drawBall(const Ball &ball, Vector3 ground, Vector3 mouth) {
    if (ball.shown <= 0) return;
    ground.y += ball.height + RADIUS;
    Vector3 place = Vector3Lerp(ground, mouth, ball.grip);
    Matrix transform = MatrixMultiply(MatrixScale(ball.shown, ball.shown, ball.shown),
                                      QuaternionToMatrix(ball.turn));
    DrawMesh(ball.mesh, ball.material,
             MatrixMultiply(transform, MatrixTranslate(place.x, place.y, place.z)));
}
