#include "characters/character.h"

Character goldenRetriever();
Character germanShepherd();
Character doberman();
Character husky();
Character samoyed();
Character pixelDog();

CharacterType dog() {
    return {"Dog",
            {Action::Walk, Action::Walk, Action::Run, Action::Run, Action::Idle, Action::Sit,
             Action::Dig, Action::Dig, Action::ChaseTail, Action::ChaseTail, Action::Fetch, Action::Fetch,
             Action::Sleep},
            {goldenRetriever(), germanShepherd(), doberman(), husky(), samoyed(), pixelDog()}};
}
