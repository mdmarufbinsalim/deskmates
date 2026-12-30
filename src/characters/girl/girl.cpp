#include "characters/character.h"

Character pixelGirl();

CharacterType girl() { return {"Girl", {pixelGirl()}}; }
