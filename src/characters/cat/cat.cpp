#include "characters/character.h"

Character whiteCat();
Character whiteAngora();
Character greyAngora();
Character orangeAngora();
Character russianBlue();
Character tabbyCat();

CharacterType cat() {
    return {"Cat",
            {Action::Walk, Action::Walk, Action::Run, Action::Idle, Action::Sit, Action::Groom,
             Action::Groom, Action::Scratch, Action::Scratch, Action::Stretch, Action::Sleep,
             Action::Sleep},
            {whiteCat(), whiteAngora(), greyAngora(), orangeAngora(), russianBlue(), tabbyCat()}};
}
