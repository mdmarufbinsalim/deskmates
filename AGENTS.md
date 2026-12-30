# deskmates

Voxel desktop pets in C++17 with raylib, built with CMake. See
[README.md](README.md) for the controls, the code layout, and how to add a
character or an action.

## Commands

- `cmake -B build && cmake --build build`: build only.
- `make run`: build and start the fox. It keeps running until the user quits.
- `make run CHARACTER=cat`: start another character. Don't add a make target
  per character.

There are no automated tests. After a change, build and check it in the running
app.

## Code

- Keep it generic. Shared code must not check for a particular character;
  differences belong in the `Character` definition.
- One file per character in `src/characters`, listed in `roster.cpp`.
- Rows in the table in `src/animation/action.cpp` follow the order of the
  `Action` enum.
- Name movement code after the body type (`quadruped`, `biped`), not after a
  character.
- Write includes relative to `src`, such as `#include "menu/menu.h"`.
- Code for one operating system goes in `src/platform`, behind `platform.h`.
  CMake picks the file. All other `.cpp` files in `src` are found by themselves.
- Keep functions used in a single file `static`. Use plain structs and
  functions, and British spelling (`centre`, `colour`) except in library names.
- Comment only what the code can't say itself.

## Commits

- Start with a short imperative summary, then explain what changed and why.
- Never add attribution: no `Co-Authored-By` lines and no "Generated with"
  notes, in commits or in pull requests.
