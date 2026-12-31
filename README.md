# deskmates

Small voxel characters that live on your desktop. They walk, nap, dance and dig
on top of your other windows, and wander across all your monitors. Pick one up and
drop it where you like, and it sleeps there until you wake it.

There are four types to choose from, some of them in more than one variant:

| Type | Detailed | Pixel |
|---|---|---|
| Fox | Maple the red fox, Frost the Arctic fox | Rusty |
| Cat | Yuki the white cat, Pamuk the Turkish Angora, Anya the Russian Blue, Laddu the brown tabby | Smokey the tabby |
| Dog | Biscuit the golden retriever, Dollar the German Shepherd, Duke the Doberman, Storm the husky, Misha the Samoyed | Toffee |
| Girl | Akari the shrine maiden, Rin in street style, Tsubaki in a kimono, Hinata in a sailor uniform, Yumi the pop idol | |

All variants of a type can do the same things. The cats have a scratching post
and sometimes scratch your screen, and the dogs dig, chase their tails and fetch a ball.

## Install

Every download is a single program with nothing else to set up. When it first
starts, it adds itself to your app menu, so you only need the terminal once, if at
all. All versions are on the
[releases page](https://github.com/mdmarufbinsalim/deskmates/releases).

### Linux

Needs X11, or a Wayland desktop with XWayland, and a system from 2022 or newer,
such as Ubuntu 22.04, Debian 12 or Fedora 36.

Paste this into a terminal to install deskmates and start it:

```sh
mkdir -p ~/.local/bin && curl -fL -o ~/.local/bin/deskmates https://github.com/mdmarufbinsalim/deskmates/releases/latest/download/deskmates-linux-$(uname -m | sed s/aarch64/arm64/) && chmod +x ~/.local/bin/deskmates && (setsid ~/.local/bin/deskmates >/dev/null 2>&1 &)
```

It picks the right version for Intel, AMD and 64-bit ARM computers. To start it
again later, open **deskmates** from your app menu.

### Windows

Needs 64-bit Windows 10 or 11.

Paste this into **PowerShell** to install deskmates and start it:

```powershell
$d="$env:LOCALAPPDATA\deskmates"; mkdir $d -Force >$null; curl.exe -fLo "$d\deskmates.exe" https://github.com/mdmarufbinsalim/deskmates/releases/latest/download/deskmates-windows-x86_64.exe; & "$d\deskmates.exe"
```

To start it again later, open **deskmates** from the Start menu.

You can also download
[deskmates-windows-x86_64.exe](https://github.com/mdmarufbinsalim/deskmates/releases/latest/download/deskmates-windows-x86_64.exe)
in your browser, move it to where you want to keep it, and double-click it. The
program isn't signed, so Windows may show a warning: choose **More info**, then
**Run anyway**. Don't put it in `Program Files`, where it can't update itself.

#### Without a graphics card

Virtual machines and remote desktops often have no graphics driver with OpenGL
3.3. deskmates then offers to download a software renderer (23 MB,
[Mesa](https://mesa3d.org)) and restarts with it. This uses more of the
processor.

### macOS

Needs macOS 11 or newer, on an Apple or Intel processor.

Paste this into **Terminal** to install deskmates and start it:

```sh
d=~/Applications/deskmates.app/Contents/MacOS; mkdir -p $d && curl -fL -o $d/deskmates https://github.com/mdmarufbinsalim/deskmates/releases/latest/download/deskmates-macos && chmod +x $d/deskmates && (nohup $d/deskmates >/dev/null 2>&1 &)
```

To start it again later, open **deskmates** with Spotlight or from the
**Applications** folder in your home folder. Use the command rather than a download
in the browser, which macOS blocks because the program isn't signed by Apple.

### Start at login

Right-click the character and click the switch next to Quit. Click it again to
turn it off.

### Uninstall

Right-click the character and click the bin twice. This quits deskmates and removes
the program, its settings and its shortcuts.

These commands do the same if deskmates doesn't start.

Linux:

```sh
pkill -x deskmates; rm -rf ~/.local/bin/deskmates ~/.local/bin/deskmates.old ~/.config/deskmates ~/.config/autostart/deskmates.desktop ~/.local/share/applications/deskmates.desktop; find ~/.local/share/icons/hicolor/256x256/apps -name 'deskmates*.png' -delete; rm -rf ~/.local/share/gnome-shell/extensions/deskmates@mdmarufbinsalim.github.io
```

Windows, in PowerShell:

```powershell
Stop-Process -Name deskmates -Force -ErrorAction SilentlyContinue; Start-Sleep 1; Remove-Item "$env:LOCALAPPDATA\deskmates","$([Environment]::GetFolderPath('Programs'))\deskmates.lnk","$([Environment]::GetFolderPath('Startup'))\deskmates.lnk" -Recurse -Force -ErrorAction SilentlyContinue
```

macOS:

```sh
pkill -x deskmates; rm -rf ~/Applications/deskmates.app ~/Library/Application\ Support/deskmates ~/Library/LaunchAgents/io.github.mdmarufbinsalim.deskmates.plist
```

If you put the program somewhere else, delete it there too.

## Updates

deskmates looks for a new version when it starts, when you open the menu, and
every six hours. When there is one, the menu has an **Update** button at
the bottom. It downloads the new version, then restarts. On Linux this needs `curl`.

## Controls

| Input | Result |
|---|---|
| Click | The character hops, or wakes up |
| Drag | Picks the character up. Where you drop it, it sleeps until you click it |
| Right-click | Opens the menu: pick an action, change character, follow the mouse, start at login, update, uninstall or quit |
| Click **Characters** at the top of the menu | Opens the character screen: pick a type at the bottom and a variant at the side, then click **Select** |
| Right-click again, or click outside the buttons | Closes the menu |

deskmates starts with the character you used last. Only one runs at a time, so
opening it again does nothing. When it isn't running, you can also start a certain
character from a terminal, such as `~/.local/bin/deskmates cat`. You can
use any name from the table at the top, such as `yuki`.

Clicks that miss the character go through to the window underneath.

### Follow the mouse

Right-click the character and click the pointer next to Quit. It then runs after
the mouse and waits beside it. Click it again to turn it off. An action you
pick from the menu is finished first, and a character you put down to sleep stays
there until you click it.

This works over all windows on Windows, macOS and X11. Wayland hides the mouse from
programs, so there deskmates uses what each desktop offers:

| Wayland desktop | |
|---|---|
| GNOME 42 or newer, as in Ubuntu and Fedora | deskmates adds a small GNOME extension when it first starts. It works after you next log in |
| KDE Plasma 6, Hyprland | Works right away |
| Sway 1.11 or newer, and others with `ext-image-copy-capture-v1` | Works right away |
| Others | The character only notices the mouse over some windows, and wanders as usual the rest of the time |

The GNOME extension only passes on where the mouse is, and only while deskmates
follows it. You can turn it off in GNOME's **Extensions** app, and
uninstalling deskmates removes it.

## Build it yourself

You need CMake 3.16 or newer, a C++17 compiler, and an internet connection for
the first build, which downloads [raylib](https://github.com/raysan5/raylib).

On Debian or Ubuntu:

```sh
sudo apt install build-essential cmake libgl-dev libx11-dev libxext-dev
make run                  # the fox
make run CHARACTER=cat    # or any other id or name, such as husky
```

On Windows, with Visual Studio's C++ tools:

```sh
cmake -B build
cmake --build build --config Release
build\Release\deskmates.exe
```

On macOS, with Apple's command line tools (`xcode-select --install`) and
[CMake](https://cmake.org/download), use the same `make run` as on Linux.

Your own builds don't update themselves, add themselves to the app menu or
remember the character.

## Releases

Every push to `main` is built for Linux, Windows and macOS and published as a release by
[`release.yml`](.github/workflows/release.yml). Pushes that only change Markdown
files are skipped. The Mac version can follow a little later. Until then, the release
has the previous one.

## Add a variant

Each type of character has a folder in `src/characters`, with one file for each
variant and one, named after the type, that lists them.

1. Create `src/characters/<type>/<variant>.cpp`.
   It holds the id, name, model, colours and speeds. For a furry fox, cat or dog,
   copy one that uses the `breed.h` in its folder, such as
   [`dog/husky.cpp`](src/characters/dog/husky.cpp): the body is shared, so a breed
   only sets its build and its coat. For a girl, copy one that uses `look.h`, such as
   [`girl/sailor.cpp`](src/characters/girl/sailor.cpp): it sets the hair, the eyes
   and the clothes. For a pixel one, copy
   [`cat/tabby.cpp`](src/characters/cat/tabby.cpp).
2. Declare it and add it to the list in `src/characters/<type>/<type>.cpp`, such as
   [`cat/cat.cpp`](src/characters/cat/cat.cpp). The first one is shown until the
   user selects another. This file also holds the habits, which all variants share.

It then shows up on the character screen and works with `make run CHARACTER=<id>`.

## Add a type

1. Create the folder with a variant and the file that lists it, as above.
2. Declare the type and add it to the list in
   [`roster.cpp`](src/characters/roster.cpp).

## Add an action

1. Add it to the `Action` enum in [`action.h`](src/animation/action.h). Keep
   `ACTION_COUNT` pointing at the last one.
2. Add its row to the table in [`action.cpp`](src/animation/action.cpp), in the
   same order as the enum.
3. Animate it in [`quadruped.cpp`](src/animation/quadruped.cpp) or
   [`biped.cpp`](src/animation/biped.cpp). The furry
   characters have their own version of some actions in
   [`feline.cpp`](src/animation/feline.cpp).
4. Add it to the habits of the types that should do it.

## Code layout

| Folder in `src` | Contents |
|---|---|
| `animation` | Poses, actions and how bodies move |
| `characters` | The characters and their models, with a folder for each type |
| `buddy` | What a character does on the desktop, and how it is drawn |
| `menu` | The circular menu and the character screen |
| `graphics` | Voxel meshes, smooth furry and drawn shapes, and canvases |
| `setup` | Settings, shortcuts and uninstalling |
| `update` | Finding and installing new versions |
| `platform` | Windows, shortcuts, processes and downloads for each operating system |

## Licences of included work

The bundled fonts, [Inter](assets/inter-LICENSE.txt) and
[Lucide icons](assets/icons-LICENSE.txt), and the optional software renderer,
[Mesa](assets/mesa-LICENSE.txt), have their own licences.
