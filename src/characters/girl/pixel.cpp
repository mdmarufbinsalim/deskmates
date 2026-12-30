#include "characters/character.h"
#include "graphics/voxel.h"

const Color SKIN = {255, 224, 206, 255};
const Color HAIR = {250, 184, 198, 255};
const Color HAIR_SHADE = {238, 160, 180, 255};
const Color CLOTH = {248, 246, 250, 255};
const Color TRIM = {214, 212, 224, 255};
const Color SKIRT = {240, 130, 160, 255};
const Color SKIRT_SHADE = {222, 105, 140, 255};
const Color BLACK_CLOTH = {52, 50, 58, 255};

// Arms are 3 wide, so they are centred on 0.5 and need offset joints.
const Rig RIG = {10, 0.62f, {0, 9, 0}, {0, 10, -4},
                 {{5, 7, -0.5f}, {-6, 7, -0.5f}, {2.05f, 0, 0}, {-2.05f, 0, 0}}};

static void addStripedHair(VoxelPart &part, int x, int y, int z, int width, int height, int depth) {
    for (int i = x; i < x + width; i++)
        part.box(i, y, z, 1, height, depth, i % 3 == 0 ? HAIR_SHADE : HAIR);
}

static void addPleats(VoxelPart &part, int half, int y, int height, int halfDepth) {
    for (int x = -half; x < half; x++)
        for (int z = -halfDepth; z < halfDepth; z++)
            part.box(x, y, z, 1, height, 1, (x + z) % 2 ? SKIRT : SKIRT_SHADE);
}

static Mesh buildBody() {
    VoxelPart part;
    addPleats(part, 6, -2, 2, 4);
    addPleats(part, 5, 0, 2, 3);
    part.box(-4, 2, -2, 8, 1, 4, SKIRT_SHADE);
    part.box(-1, 2, 2, 2, 1, 1, CLOTH);
    part.box(-4, 3, -2, 8, 5, 4, CLOTH);
    part.box(-4, 3, -2, 8, 1, 4, TRIM);
    part.box(-2, 7, -2, 4, 2, 4, BLACK_CLOTH);
    return part.build();
}

static Mesh buildHead(bool eyesClosed) {
    const Color LASH = {105, 55, 50, 255};
    VoxelPart part;
    part.box(-4, 0, -4, 8, 8, 8, SKIN);

    for (int x : {-3, 1}) {
        if (eyesClosed) {
            part.box(x, 2, 3, 2, 1, 1, LASH);
            continue;
        }
        part.box(x, 4, 3, 2, 1, 1, LASH);
        part.box(x, 3, 3, 2, 1, 1, {190, 105, 40, 255});
        part.box(x, 2, 3, 2, 1, 1, {240, 160, 45, 255});
        part.box(x, 1, 3, 2, 1, 1, {255, 215, 90, 255});
    }
    for (int x : {-4, 3}) part.box(x, 1, 3, 1, 1, 1, {255, 185, 180, 255});
    part.box(-1, 0, 3, 2, 1, 1, {225, 130, 130, 255});

    addStripedHair(part, -5, 7, -5, 10, 2, 10);
    addStripedHair(part, -5, 0, -5, 10, 7, 3);
    for (int x : {-5, 4}) {
        part.box(x, 0, -2, 1, 7, 6, HAIR);
        part.box(x, -3, 3, 1, 11, 2, HAIR_SHADE);
    }
    addStripedHair(part, -4, 5, 4, 8, 3, 1);
    for (int x : {-4, -1, 0, 3}) part.box(x, 4, 4, 1, 1, 1, HAIR);

    for (int side : {-1, 1}) {
        part.box(side < 0 ? -5 : 1, 9, 1, 4, 1, 2, HAIR);
        part.box(side < 0 ? -5 : 2, 10, 1, 3, 1, 2, HAIR);
        part.box(side < 0 ? -5 : 3, 11, 1, 2, 1, 2, HAIR_SHADE);
        part.box(side < 0 ? -4 : 2, 9, 2, 2, 1, 1, CLOTH);
        part.box(side < 0 ? -4 : 3, 10, 2, 1, 1, 1, CLOTH);
    }

    const char *heart[] = {".X..X.", "X.XX.X", "X....X", ".X..X.", "..XX.."};
    for (int row = 0; row < 5; row++)
        for (int column = 0; column < 6; column++)
            if (heart[row][column] == 'X')
                part.box(column - 3, 16 - row, 0, 1, 1, 1, SKIRT);
    return part.build();
}

static Mesh buildLongHair() {
    VoxelPart part;
    addStripedHair(part, -5, -9, -1, 10, 10, 2);
    addStripedHair(part, -4, -11, -1, 8, 2, 2);
    return part.build();
}

static Mesh buildArm() {
    VoxelPart part;
    part.box(-1, -5, -1, 3, 6, 3, CLOTH);
    part.box(-1, -6, -1, 3, 1, 3, TRIM);
    part.box(-1, -7, -1, 3, 1, 3, SKIN);
    return part.build();
}

static Mesh buildLeg() {
    VoxelPart part;
    part.box(-2, -3, -2, 4, 4, 4, SKIN);
    part.box(-2, -8, -2, 4, 5, 4, CLOTH);
    for (int x = -2; x < 2; x++)
        for (int z = -2; z < 2; z++)
            part.box(x, (x + z) % 2 ? -7 : -8, z, 1, 1, 1, BLACK_CLOTH);
    part.box(-2, -10, -2, 4, 2, 5, BLACK_CLOTH);
    return part.build();
}

static CharacterModel loadModel() {
    return {RIG, loadVoxelMaterial(), buildBody(), buildHead(false), buildHead(true),
            buildLongHair(), buildArm(), buildLeg()};
}

Character pixelGirl() {
    return {"girl", "Sakura", "Girl", {255, 111, 158, 255}, loadModel, animateBiped, 90, 230, {0, 0, 0},
            {Action::Walk, Action::Walk, Action::Run, Action::Idle, Action::Sit, Action::Wave,
             Action::Wave, Action::Dance, Action::Dance, Action::Twirl, Action::Sleep}};
}
