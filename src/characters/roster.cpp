#include "characters/roster.h"

#include <algorithm>
#include <cctype>

// Each type has a folder, where its own file lists the variants.
CharacterType fox();
CharacterType cat();
CharacterType dog();
CharacterType girl();

const std::vector<CharacterType> TYPES = {fox(), cat(), dog(), girl()};

static std::vector<Character> allVariants() {
    std::vector<Character> all;
    for (const CharacterType &type : TYPES)
        for (Character variant : type.variants) {
            variant.habits = type.habits;
            all.push_back(variant);
        }
    return all;
}

const std::vector<Character> CHARACTERS = allVariants();

int firstOfType(int type) {
    int first = 0;
    for (int i = 0; i < type; i++) first += (int)TYPES[i].variants.size();
    return first;
}

int typeOf(int character) {
    int type = 0;
    while (character >= firstOfType(type + 1)) type++;
    return type;
}

static std::string lowercase(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char letter) { return (char)std::tolower(letter); });
    return text;
}

int findCharacter(const std::string &name) {
    std::string wanted = lowercase(name);
    for (size_t i = 0; i < CHARACTERS.size(); i++)
        if (wanted == CHARACTERS[i].id || wanted == lowercase(CHARACTERS[i].name)) return (int)i;
    return -1;
}

std::string characterIds() {
    std::string ids;
    for (const Character &character : CHARACTERS)
        ids += (ids.empty() ? "" : ", ") + std::string(character.id);
    return ids;
}
