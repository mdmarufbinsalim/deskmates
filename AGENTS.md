# deskmates

Voxel desktop pets in C++17 with raylib, built with CMake. See
[README.md](README.md) for the controls, the code layout, and how to add a
character or an action.

## Commands

- `cmake -B build && cmake --build build`: build only.
- `make run`: build and start the fox. It keeps running until the user quits.
- `make run CHARACTER=cat`: start another character. Don't add a make target
  per character.

Every push to `main` publishes a release that users are offered as an update, so
only push there what is ready for them. Pushes that only change Markdown files
don't. The asset names, `<asset>.version` and `version.txt` in
`.github/workflows/release.yml` must stay as they are: installed copies use them.
A release doesn't wait for its Mac build, which is added when it is done.

There are no automated tests. After a change, build and check it in the running
app.

## Code

- Keep it generic. Shared code must not check for a particular character;
  differences belong in the `Character` definition.
- Each type of character has a folder in `src/characters` with one file per variant.
  `<type>/<type>.cpp` lists the variants, `roster.cpp` the types. Never change
  the `id` of a released character: installed copies have it saved.
- All variants of a type have the same actions, listed once in `<type>/<type>.cpp`.
- Models are built on a background thread (`characters/library.cpp`), so code that
  makes a `CharacterShape` must not call OpenGL or use shared state.
- Rows in the table in `src/animation/action.cpp` follow the order of the
  `Action` enum.
- `assets/icons.ttf` holds only the Lucide icons in use. A new icon has to be
  added to it: subset `lucide.ttf` from the `lucide-static` npm package with
  `pyftsubset --no-hinting --recalc-bounds --drop-tables+=GSUB,GPOS,GDEF`,
  listing the old and new codepoints.
- `assets/icon.png` (Linux) and `assets/icon.ico` (Windows) are the same picture.
- Only release builds set themselves up on the computer. To try that locally, add
  `-DDESKMATES_VERSION=99.0.0` to the first `cmake` command. Uninstalling from the
  menu then deletes that build.
- Windows without OpenGL 3.3 uses Mesa, packed by `cmake/software_renderer.cmake`
  and loaded by `src/platform/graphics_windows.cpp`. Set the environment variable
  `DESKMATES_SOFTWARE_RENDERER=1` on Windows to force it.
- On macOS a window only follows the mouse while it has the focus, which the pet
  rarely has. `src/platform/mac.mm` reports the mouse to it on every frame.
- Wayland doesn't tell programs where the mouse is. `src/platform/cursor` has a file
  for each desktop, and `wayland_cursor.cpp` picks one. GNOME needs
  `assets/gnome-extension.js`, which `gnome_extension.cpp` installs. It runs inside the
  desktop, so it must never block.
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
