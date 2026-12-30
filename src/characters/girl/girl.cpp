#include "characters/character.h"

Character pixelGirl();

CharacterType girl() {
    return {"Girl",
            {Action::Walk, Action::Walk, Action::Run, Action::Idle, Action::Sit, Action::Wave,
             Action::Wave, Action::Dance, Action::Dance, Action::Twirl, Action::Sleep},
            {pixelGirl()}};
}
