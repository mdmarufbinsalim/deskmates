#include "characters/roster.h"

#include <algorithm>
#include <cctype>

// To add a character, define it in its own file and list it here.
Character fox();
Character cat();
Character dog();
Character girl();

const std::vector<Character> CHARACTERS = {fox(), cat(), dog(), girl()};

static std::string lowercase(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char letter) { return (char)std::tolower(letter); });
    return text;
}

int findCharacter(const std::string &name) {
    for (size_t i = 0; i < CHARACTERS.size(); i++)
        if (lowercase(CHARACTERS[i].name) == lowercase(name)) return (int)i;
    return -1;
}

std::string characterNames() {
    std::string names;
    for (const Character &character : CHARACTERS)
        names += (names.empty() ? "" : ", ") + lowercase(character.name);
    return names;
}
