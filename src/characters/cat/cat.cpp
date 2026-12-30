#include "characters/character.h"

Character whiteCat();
Character turkishAngora();
Character russianBlue();
Character tabbyCat();

CharacterType cat() {
    return {"Cat",
            {Action::Walk, Action::Walk, Action::Run, Action::Idle, Action::Sit, Action::Groom,
             Action::Groom, Action::Scratch, Action::Scratch, Action::Stretch, Action::Sleep,
             Action::Sleep},
            {whiteCat(), turkishAngora(), russianBlue(), tabbyCat()}};
}
