#include "characters/character.h"

Character redFox();
Character arcticFox();
Character pixelFox();

CharacterType fox() {
    return {"Fox",
            {Action::Walk, Action::Walk, Action::Run, Action::Run, Action::Idle, Action::Sit,
             Action::Pounce, Action::Pounce, Action::Sleep},
            {redFox(), arcticFox(), pixelFox()}};
}
