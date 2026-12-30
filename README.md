# deskmates

Small voxel characters that live on your desktop. They walk, nap, dance and dig
on top of your other windows, and wander across all your monitors.

There are four to choose from: a fox, a cat, a dog and a girl.

## Run it

You need CMake 3.16 or newer, a C++17 compiler, and an internet connection for
the first build, which downloads [raylib](https://github.com/raysan5/raylib).

On Linux you also need X11 and the OpenGL and X11 development files. On Debian
or Ubuntu:

```sh
sudo apt install build-essential cmake libgl-dev libx11-dev libxext-dev
```

Then:

```sh
make run                  # the fox
make run CHARACTER=cat    # or dog, or girl
```

Without `make`, for example on Windows:

```sh
cmake -B build
cmake --build build --config Release
```

This builds a `deskmates` program that takes the character's name as an
optional argument.

## Controls

| Input | Result |
|---|---|
| Click | The character hops |
| Double-click | Opens the menu: pick an action, switch character or quit |
| Right-click | Quits |

Clicks that miss the character go through to the window underneath. This works
on Linux and Windows only.

## Add a character

1. Create `src/characters/<name>.cpp`. [`fox.cpp`](src/characters/fox.cpp) is a
   good one to copy. It holds the model, colours, speeds and habits.
2. Declare it and add it to the list in
   [`roster.cpp`](src/characters/roster.cpp).

It then shows up in the menu and works with `make run CHARACTER=<name>`.

## Add an action

1. Add it to the `Action` enum in [`action.h`](src/animation/action.h). Keep
   `ACTION_COUNT` pointing at the last one.
2. Add its row to the table in [`action.cpp`](src/animation/action.cpp), in the
   same order as the enum.
3. Animate it in [`quadruped.cpp`](src/animation/quadruped.cpp) or
   [`biped.cpp`](src/animation/biped.cpp).
4. Add it to the habits of the characters that should do it.

## Code layout

| Folder in `src` | Contents |
|---|---|
| `animation` | Poses, actions and how bodies move |
| `characters` | The characters and their models |
| `buddy` | What a character does on the desktop, and how it is drawn |
| `menu` | The circular menu |
| `graphics` | Voxel meshes and smooth canvases |
| `platform` | Window handling for each operating system |

## Fonts

The bundled fonts have their own licences: [Inter](assets/inter-LICENSE.txt) and
[Lucide icons](assets/icons-LICENSE.txt).
