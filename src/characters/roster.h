#pragma once

#include "characters/character.h"

#include <string>
#include <vector>

extern const std::vector<CharacterType> TYPES;
// Every variant, type by type.
extern const std::vector<Character> CHARACTERS;

// Between an index into CHARACTERS and one into TYPES.
int typeOf(int character);
int firstOfType(int type);

// Takes an id or a name and ignores case. Returns -1 when there is no such character.
int findCharacter(const std::string &name);
std::string characterIds();
