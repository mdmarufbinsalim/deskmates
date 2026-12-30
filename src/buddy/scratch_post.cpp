#include "buddy/scratch_post.h"
#include "animation/animation.h"
#include "graphics/mesh.h"
#include "raymath.h"

#include <initializer_list>

const Color ROPE = {212, 178, 136, 255};
const Color ROPE_LIGHT = {232, 204, 166, 255};
const Color ROPE_DARK = {146, 104, 64, 255};
const Color PLASTIC = {142, 142, 144, 255};
const Color PLASTIC_LIGHT = {172, 172, 174, 255};
const Color PLUSH = {150, 130, 136, 255};
const Color PLUSH_DARK = {124, 105, 112, 255};
const Color GROOVE = {122, 82, 48, 255};
const Color FRAY = {250, 230, 194, 255};

const float RADIUS = 2.1f;
const float DISTANCE = 6.7f + RADIUS;
const float TURN = 0.4f;  // shows more of the scratched side
const float BASE_HALF = 3.8f, BASE_TOP = 0.9f;
const float ROPE_TOP = 16.2f;
const float COIL = 0.66f, BULGE = 0.16f;
const float BALL_RADIUS = 1.25f, STRING_LENGTH = 5.6f;
const float BALL_YAW = 1.4f;  // the side away from the character
const float POP_TIME = 0.3f;
const size_t MOST_MARKS = 8;
const float MARK_LENGTH = 2.2f, LOWEST_MARK = 8.9f;

struct Ring {
    float radius, y;
};

static Vector3 onRing(Ring ring, float angle) {
    return {sinf(angle) * ring.radius, ring.y, cosf(angle) * ring.radius};
}

static void addQuad(MeshData &mesh, const Vector3 (&corners)[4], const Vector3 (&normals)[4],
                    const Color (&colors)[4]) {
    for (int i : {0, 1, 2, 0, 2, 3}) mesh.add(corners[i], normals[i], colors[i]);
}

static void addFlatQuad(MeshData &mesh, const Vector3 (&corners)[4], Vector3 normal, Color color) {
    addQuad(mesh, corners, {normal, normal, normal, normal}, {color, color, color, color});
}

// The band between two rings, the lower one first.
static void addBand(MeshData &mesh, Ring low, Ring high, Color color) {
    const int sides = 40;
    Vector2 slope = Vector2Normalize({high.y - low.y, low.radius - high.radius});
    for (int i = 0; i < sides; i++) {
        float from = i * 2 * PI / sides, to = (i + 1) * 2 * PI / sides;
        Vector3 a = onRing({slope.x, slope.y}, from), b = onRing({slope.x, slope.y}, to);
        addQuad(mesh, {onRing(low, from), onRing(low, to), onRing(high, to), onRing(high, from)},
                {a, b, b, a}, {color, color, color, color});
    }
}

// Rope wound around a shape, whose `outline` gives the ring after a number of coils.
template <typename Outline>
static void addRope(MeshData &mesh, float coils, int sides, float strands, Outline outline) {
    const int steps = 5;  // across one coil
    struct Point {
        Vector3 position, normal;
        Color color;
    };
    auto pointAt = [&](int side, int step) {
        float angle = side * 2 * PI / sides, along = (float)step / steps;
        // Climbs by one coil in each round.
        float place = Clamp(along + (float)side / sides - 1, 0, coils);
        Ring ring = outline(place);
        Ring before = outline(fmaxf(place - 0.01f, 0)), after = outline(fminf(place + 0.01f, coils));
        Vector2 out = Vector2Normalize({after.y - before.y, before.radius - after.radius});
        Vector2 up = {-out.y, out.x};
        float across = along - floorf(along), round = sinf(across * PI);
        Vector2 normal = Vector2Add(out, Vector2Scale(up, -cosf(across * PI) * 0.8f));
        ring.radius += out.x * round * BULGE;
        ring.y += out.y * round * BULGE;
        float twist = 0.5f + 0.5f * sinf(angle * strands + across * 3);
        Color color = ColorLerp(ROPE, ROPE_LIGHT, twist);
        color = ColorLerp(ROPE_DARK, color, 0.15f + 0.85f * fminf(round * (0.8f + 0.5f * twist), 1));
        return Point{onRing(ring, angle), Vector3Normalize(onRing({normal.x, normal.y}, angle)), color};
    };
    for (int step = 0; step < (int)ceilf(coils + 1) * steps; step++)
        for (int side = 0; side < sides; side++) {
            Point a = pointAt(side, step), b = pointAt(side + 1, step);
            Point c = pointAt(side + 1, step + 1), d = pointAt(side, step + 1);
            addQuad(mesh, {a.position, b.position, c.position, d.position},
                    {a.normal, b.normal, c.normal, d.normal}, {a.color, b.color, c.color, d.color});
        }
}

// A cushion with a soft upper edge.
static void addBase(MeshData &mesh) {
    const float edge = 0.3f, h = BASE_HALF, in = h - edge, low = BASE_TOP - edge;
    for (int turns = 0; turns < 4; turns++) {
        Matrix turned = MatrixRotateY(turns * PI / 2);
        auto at = [&](float x, float y, float z) { return Vector3Transform({x, y, z}, turned); };
        addFlatQuad(mesh, {at(-h, 0, h), at(h, 0, h), at(h, low, h), at(-h, low, h)}, at(0, 0, 1),
                    PLUSH_DARK);
        addFlatQuad(mesh, {at(-h, low, h), at(h, low, h), at(in, BASE_TOP, in), at(-in, BASE_TOP, in)},
                    Vector3Normalize(at(0, 1, 1)), ColorLerp(PLUSH, PLUSH_DARK, 0.4f));
    }
    addFlatQuad(mesh, {{-in, BASE_TOP, in}, {in, BASE_TOP, in}, {in, BASE_TOP, -in}, {-in, BASE_TOP, -in}},
                {0, 1, 0}, PLUSH);
}

static Mesh buildPost() {
    MeshData mesh;
    addBase(mesh);
    addRope(mesh, (ROPE_TOP - BASE_TOP) / COIL, 96, 24,
            [](float coils) { return Ring{RADIUS, BASE_TOP + coils * COIL}; });
    const float ring = RADIUS + BULGE + 0.08f, middle = 5.4f;
    addBand(mesh, {RADIUS, middle}, {ring, middle}, PLASTIC);
    addBand(mesh, {ring, middle}, {ring, middle + 0.8f}, PLASTIC);
    addBand(mesh, {ring, middle + 0.8f}, {RADIUS, middle + 0.8f}, PLASTIC_LIGHT);
    addBand(mesh, {RADIUS, ROPE_TOP - 0.1f}, {ring, ROPE_TOP - 0.1f}, PLASTIC);
    addBand(mesh, {ring, ROPE_TOP - 0.1f}, {ring, ROPE_TOP + 0.4f}, PLASTIC);
    addBand(mesh, {ring, ROPE_TOP + 0.4f}, {ring - 0.35f, ROPE_TOP + 0.9f}, PLASTIC);
    addBand(mesh, {ring - 0.35f, ROPE_TOP + 0.9f}, {0, ROPE_TOP + 0.9f}, PLASTIC_LIGHT);
    return mesh.upload();
}

// Hangs from the origin on its string.
static Mesh buildBall() {
    MeshData mesh;
    addBand(mesh, {0.14f, -STRING_LENGTH}, {0.14f, 0}, ROPE);
    const float coils = 6;
    addRope(mesh, coils, 48, 14, [&](float place) {
        float angle = PI * place / coils;
        return Ring{sinf(angle) * BALL_RADIUS, -STRING_LENGTH - BALL_RADIUS - cosf(angle) * BALL_RADIUS};
    });
    return mesh.upload();
}

// Three grooves around the column, one unit long, with torn threads along their edges.
static Mesh buildClaws() {
    MeshData mesh;
    auto at = [](float x, float y, float out) {
        return onRing({RADIUS + BULGE + out, y}, x / RADIUS);
    };
    auto strip = [&](float x, float width, float top, float bottom, float out, Color color) {
        addFlatQuad(mesh, {at(x - width * 0.3f, bottom, out), at(x + width * 0.3f, bottom, out),
                           at(x + width, top, out), at(x - width, top, out)},
                    Vector3Normalize(at(x, 0, 0)), color);
    };
    for (int claw = -1; claw <= 1; claw++) {
        float x = claw * 0.55f, top = claw == 0 ? 0 : -0.06f;
        strip(x + 0.07f, 0.17f, top, top - 0.92f, 0.03f, FRAY);
        strip(x, 0.12f, top, top - 0.94f, 0.06f, GROOVE);
        for (int i = 0; i < 2; i++) {
            float y = top - 0.25f - i * 0.35f - claw * 0.04f, way = (i + claw) % 2 ? 1.0f : -1.0f;
            float left = fminf(x, x + way * 0.28f), right = fmaxf(x, x + way * 0.28f);
            float drop = way * 0.02f;
            addFlatQuad(mesh, {at(left, y - 0.03f + drop, 0.08f), at(right, y - 0.03f - drop, 0.08f),
                               at(right, y - drop, 0.08f), at(left, y + drop, 0.08f)},
                        Vector3Normalize(at(x, 0, 0)), FRAY);
        }
    }
    return mesh.upload();
}

ScratchPost loadScratchPost() {
    ScratchPost post = {};
    post.material = loadSmoothMaterial();
    post.post = buildPost();
    post.claws = buildClaws();
    post.ball = buildBall();
    post.side = 1;
    return post;
}

void unloadScratchPost(ScratchPost &post) {
    UnloadMesh(post.post);
    UnloadMesh(post.claws);
    UnloadMesh(post.ball);
    UnloadMaterial(post.material);
}

static float randomBetween(float low, float high) {
    return Lerp(low, high, GetRandomValue(0, 1000) / 1000.0f);
}

void scratch(ScratchPost &post, float time, float side, float highest) {
    post.side = side;
    for (int paw = 0; paw < 2; paw++) {
        Stroke stroke = scratchStroke(time, paw);
        if (stroke.count == 0) post.strokes[paw] = 0;
        if (stroke.count > post.strokes[paw]) {
            post.strokes[paw] = stroke.count;
            // Works its way down the post in rows, so that single marks stay visible.
            float angle = (paw == 0 ? 1 : -1) * randomBetween(0.42f, 0.56f);
            float down = (stroke.count - 1) % 4 / 3.0f;
            float top = Lerp(highest, LOWEST_MARK, down) + randomBetween(-0.3f, 0.3f);
            post.marks.push_back({angle, top, 0});
            if (post.marks.size() > MOST_MARKS) post.marks.erase(post.marks.begin());
        }
    }
}

void updateScratchPost(ScratchPost &post, bool inUse, float dt) {
    post.time += dt;
    post.shown = Clamp(post.shown + (inUse ? dt : -dt) / POP_TIME, 0, 1);
    for (ClawMark &mark : post.marks) mark.length = fminf(mark.length + dt * MARK_LENGTH / STROKE_TIME, MARK_LENGTH);
}

void drawScratchPost(const ScratchPost &post) {
    if (post.shown <= 0) return;
    // Pops up slightly too large before it settles.
    float late = post.shown - 1, size = 1 + 2.7f * late * late * late + 1.7f * late * late;
    Matrix place = MatrixMultiply(MatrixRotateY(TURN * post.side), MatrixTranslate(0, 0, DISTANCE));
    place = MatrixMultiply(place, MatrixRotateY(SCRATCH_YAW * post.side));
    Matrix pop = MatrixMultiply(MatrixScale(size, size, size), place);
    DrawMesh(post.post, post.material, pop);

    // On the side that faces the character.
    for (const ClawMark &mark : post.marks) {
        Matrix claws = MatrixMultiply(MatrixScale(1, fmaxf(mark.length, 0.01f), 1),
                                      MatrixRotateY(PI + mark.angle));
        claws = MatrixMultiply(claws, MatrixTranslate(0, mark.top, 0));
        DrawMesh(post.claws, post.material, MatrixMultiply(claws, pop));
    }

    // Leans out far enough to clear the column, and swings while the post shakes.
    float swing = -0.24f - 0.07f * sinf(post.time * 4);
    Matrix ball = MatrixMultiply(MatrixRotateX(swing), MatrixTranslate(0, ROPE_TOP + 0.3f, RADIUS + BULGE));
    float yaw = (BALL_YAW - SCRATCH_YAW - TURN) * post.side;
    DrawMesh(post.ball, post.material, MatrixMultiply(MatrixMultiply(ball, MatrixRotateY(yaw)), pop));
}
