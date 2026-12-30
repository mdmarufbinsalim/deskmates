#include "characters/cat/breed.h"
#include "characters/furry.h"

// The Turkish Angora: slender, with tall ears, silky hair and a plume of a tail.
// The colours share everything else.

const Iris BLUE_EYE = {{28, 98, 226, 255}, {112, 214, 255, 255}};
const Iris AMBER_EYE = {{204, 112, 20, 255}, {255, 206, 88, 255}};
const Iris GREEN_EYE = {{52, 138, 84, 255}, {176, 226, 126, 255}};

static CatBreed angora() {
    CatBreed breed;
    breed.width = 0.9f;
    breed.cheeks = 0.92f;
    breed.earHeight = 1.2f;
    breed.tail = 1.1f;
    breed.fur = 1.25f;
    breed.tailFur = 1.7f;
    return breed;
}

static Character makeCharacter(const char *id, const char *name, Color accent, CharacterShape (*shape)()) {
    return {id, name, "Turkish Angora", accent, shape, animateFeline, 100, 320, {0.45f, 2.2f, 0.35f}, 14.6f};
}

static Color paintWhite(Vector3) { return {255, 253, 250, 255}; }

static CharacterShape buildWhite() {
    CatBreed breed = angora();
    // Many white ones have two different eyes.
    breed.left = BLUE_EYE;
    breed.right = AMBER_EYE;
    breed.head = breed.body = breed.leg = breed.tailCoat = paintWhite;
    return catShape(breed);
}

const Color GREY = {150, 156, 170, 255}, SILVER = {206, 210, 220, 255};

static Color paintGrey(Vector3 point) { return ColorLerp(GREY, SILVER, 0.8f * ramp(1, -0.6f, point.y)); }
static Color paintGreyChest(Vector3 point) {
    return ColorLerp(paintGrey(point), SILVER, 0.8f * ramp(3.2f, 4.2f, point.z) * ramp(4.6f, 3, point.y));
}
static Color paintGreyLeg(Vector3 point) { return ColorLerp(GREY, SILVER, 0.5f * ramp(-2.5f, -4.4f, point.y)); }
static Color paintGreyTail(Vector3 point) { return ColorLerp(GREY, SILVER, 0.6f * ramp(-3, -6, point.z)); }

static CharacterShape buildGrey() {
    CatBreed breed = angora();
    breed.left = breed.right = GREEN_EYE;
    breed.nose = {190, 126, 138, 255};
    breed.toes = {118, 122, 136, 255};
    breed.head = paintGrey;
    breed.body = paintGreyChest;
    breed.leg = paintGreyLeg;
    breed.tailCoat = paintGreyTail;
    return catShape(breed);
}

const Color ORANGE_COAT = {244, 168, 96, 255}, STRIPE = {222, 128, 60, 255};
const Color CREAM = {255, 240, 220, 255};

static Color striped(float wave, float pale) {
    return ColorLerp(ColorLerp(ORANGE_COAT, STRIPE, ramp(0.1f, 0.6f, wave)), CREAM, Clamp(pale, 0, 1));
}

static Color paintOrangeHead(Vector3 point) {
    float forehead = sinf(point.x * 5.5f + PI / 2) * ramp(2.4f, 2.8f, point.y);
    float cheek = sinf(point.y * 5) * ramp(1.7f, 2.1f, fabsf(point.x));
    return striped(fmaxf(forehead, cheek), ramp(1.05f, 0.65f, point.y) * ramp(0.4f, 1.4f, point.z));
}
static Color paintOrangeBody(Vector3 point) {
    float chest = ramp(3, 3.8f, point.z) * ramp(4.6f, 3.4f, point.y);
    return striped(sinf(point.z * 3.6f + point.y * 0.9f) * ramp(0.6f, 1.6f, point.y),
                   fmaxf(chest, ramp(0.4f, -0.4f, point.y)));
}
static Color paintOrangeLeg(Vector3 point) { return striped(sinf(point.y * 4), ramp(-3.3f, -3.9f, point.y)); }
static Color paintOrangeTail(Vector3 point) { return striped(sinf(point.z * 4), ramp(-5, -5.8f, point.z)); }

static CharacterShape buildOrange() {
    CatBreed breed = angora();
    breed.left = breed.right = AMBER_EYE;
    breed.toes = {216, 184, 160, 255};
    breed.head = paintOrangeHead;
    breed.body = paintOrangeBody;
    breed.leg = paintOrangeLeg;
    breed.tailCoat = paintOrangeTail;
    return catShape(breed);
}

Character whiteAngora() { return makeCharacter("white-angora", "Pamuk", {255, 206, 120, 255}, buildWhite); }
Character greyAngora() { return makeCharacter("grey-angora", "Duman", {168, 208, 156, 255}, buildGrey); }
Character orangeAngora() { return makeCharacter("orange-angora", "Tarcin", {255, 158, 84, 255}, buildOrange); }
