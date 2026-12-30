#include "characters/character.h"

Character whiteCat();
Character tabbyCat();

CharacterType cat() { return {"Cat", {whiteCat(), tabbyCat()}}; }
