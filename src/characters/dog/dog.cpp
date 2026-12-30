#include "characters/character.h"

Character fluffyDog();
Character pixelDog();

CharacterType dog() { return {"Dog", {fluffyDog(), pixelDog()}}; }
