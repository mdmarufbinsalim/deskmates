#include "characters/character.h"

Character shrineMaiden();
Character streetGirl();
Character kimonoGirl();
Character sailorGirl();
Character idol();

CharacterType girl() {
    return {"Girl",
            {Action::Walk, Action::Walk, Action::Run, Action::Idle, Action::Sit, Action::Wave,
             Action::Wave, Action::Dance, Action::Dance, Action::Twirl, Action::Sleep},
            {shrineMaiden(), streetGirl(), kimonoGirl(), sailorGirl(), idol()}};
}
