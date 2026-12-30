#pragma once

#include "characters/character.h"

#include <string>
#include <vector>

extern const std::vector<Character> CHARACTERS;

// Takes an id or a name and ignores case. Returns -1 when there is no such character.
int findCharacter(const std::string &name);
std::string characterIds();
