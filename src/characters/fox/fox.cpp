#include "characters/character.h"

Character fluffyFox();
Character pixelFox();

CharacterType fox() { return {"Fox", {fluffyFox(), pixelFox()}}; }
