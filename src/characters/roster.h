#pragma once

#include "characters/character.h"

#include <string>
#include <vector>

extern const std::vector<Character> CHARACTERS;

// Ignores case. Returns -1 when there is no such character.
int findCharacter(const std::string &name);
std::string characterNames();
