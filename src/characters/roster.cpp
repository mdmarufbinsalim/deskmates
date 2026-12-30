#include "characters/roster.h"

#include <algorithm>
#include <cctype>

// To add a character, define it in its own file and list it here.
Character fox();
Character cat();
Character tabby();
Character dog();
Character girl();

const std::vector<Character> CHARACTERS = {fox(), cat(), tabby(), dog(), girl()};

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
