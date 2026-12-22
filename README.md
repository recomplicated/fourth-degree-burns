# Fourth Degree Burns

**Burnout Revenge** for the original Xbox (USA, Title ID 45410076), running
natively on Windows. You bring your own disc, and setup turns it into a PC
game: sharp at high resolutions, in widescreen, with a modern controller.

**[Download the latest release](https://github.com/recomplicated/fourth-degree-burns/releases/latest)**

[![Burnout Revenge running on PC](https://img.youtube.com/vi/9xkJSPq9QMs/maxresdefault.jpg)](https://www.youtube.com/watch?v=9xkJSPq9QMs)

An unofficial fan project, not affiliated with or endorsed by Electronic
Arts or Criterion Games. Burnout is a trademark of Electronic Arts Inc.

## What you need

- Windows 10 or 11, 64-bit
- An NVIDIA GTX 900 series, AMD RX 400 or newer, with a graphics driver
  from 2023 or later
- Your own Burnout Revenge (USA) disc, as a disc image (.iso)
- About 5 GB of free space, ideally on an SSD

Linux isn't supported yet: setup doesn't work under Proton. Testing it is
planned.

## Installing

1. Download the release zip (not GitHub's "Source code" archives, which
   won't build) and unpack it into a folder of its own.
2. Start `setup.exe`, browse to your disc image (or drag it onto the window)
   and press **Install**. Setup builds the game on your PC: about 3 minutes,
   plus 240 MB of downloads. Nothing is installed outside the folder. If
   Windows warns that `setup.exe` came from the internet, choose **More info**,
   then **Run anyway**.

   <img width="736" height="579" alt="Setup, finished" src="https://github.com/user-attachments/assets/81d37bb5-c52d-4d33-9b4f-91c0283e8db7" />

3. Press **Continue** to open the launcher, pick your settings and press
   **Play**.

   <img width="656" height="679" alt="The launcher" src="https://github.com/user-attachments/assets/f1ed1b1d-0643-49af-b228-2f09d36f853a" />

From then on, start the game with `Burnout Revenge.exe` in the folder. The
first start prepares the graphics, for about half a minute on an older PC.

## Playing

- **Esc**, or holding **Back** on the pad, opens the settings menu. **F1** has
  options for developers: sound checks and rumble.
- To drive with the keyboard, turn it on in the launcher's **Controls and
  sound** tab, which lists the keys.
- Sound is stereo by default. For surround speakers, choose 5.1 in the
  launcher's **Controls and sound** tab.
- Your saves stay in the game's folder. The launcher's **Saves** tab can
  copy them over from another install or bring back a backup.
- Something wrong? The launcher's **Help** tab can copy a problem report to
  paste into an issue.
- Xbox Live doesn't work.

<img width="611" height="743" alt="The settings menu in the game" src="https://github.com/user-attachments/assets/952689d6-5cb3-4ad0-9214-5110de7cffb9" />

## Mods

The launcher's **Mods** tab changes how the game plays: tick a mod and it's
on from your next start. All are off until you choose them.

- **No traffic checking in races.** Hitting traffic going your way wrecks
  you, just like oncoming traffic. Traffic Attack and Crash play as before.
  The idea comes from DeimanSt's
  [Burnout Re-Balanced](https://github.com/DeimanSt/Burnout-Re-Balance) for
  the PS2.
- **Boost fills three times faster**, at every bar length.
- **Stronger aftertouch.** After a crash, your wreck steers harder: twice as
  hard by default, tunable in the game's Esc menu.
- **Burnout 3 car and Madden van unlocked**, without a save from either
  game. They stay in your profile if you turn the mod off again.
- **Detailed cars farther away.** Cars and traffic change to their simpler
  models much farther off, where it is harder to see: three times as far by
  default, tunable in the game's Esc menu.
- **No screen shake at high speed.** Crashes and hits still shake the camera.
- **60 fps everywhere.** Menus, split screen, takedown cameras and Crash events
  run at 60 fps, as races already do, at the same game speed. The biggest
  pileups can still slow down.

<img width="642" height="672" alt="The launcher's Mods tab" src="https://github.com/user-attachments/assets/9b9d8552-0bd8-4799-ad21-8fdb2d1659ce" />
<img width="608" height="605" alt="The Mods tab in the game's settings menu" src="https://github.com/user-attachments/assets/132988fd-82eb-4ca1-a05d-a6d097086c39" />

Mods are turned on in the launcher. While the game runs, the Esc menu's Mods
tab lists the ones that are on, with a box for each number a mod lets you tune;
it is kept for the next start.

The first two are demos, made to be easy to see and feel in play, so boost is
deliberately strong. Want to write your own?
[docs/mods.md](docs/mods.md) shows how these were found, and new mods are
welcome as pull requests.

## Updating

Start `setup.exe` again, or press **Update** in the launcher when it says a
new version is out. Your saves are backed up first, and your settings stay.

Coming from 0.1 or 0.2? Delete the `source` folder, unpack the new zip over
your install and run `setup.exe`.

## No game data here

This repository holds only original code: no game files, and nothing made
from them. Everyone builds from their own disc.

## Building it yourself (developers)

Recompiled from the game's `default.xbe` with
[xboxrecomp](https://github.com/sp00nznet/xboxrecomp), on
[our fork](https://github.com/recomplicated/xboxrecomp), and drawn with its
Vulkan renderer. `.gitignore` keeps disc images, unpacked discs, generated C,
build output and saves out of the repository: never force-add them.
`common/tools/release.py` makes the release zip.

Requirements: Visual Studio 2022 (C++ workload, CMake), Rust
([rustup](https://rustup.rs)), Python 3, Git for Windows (bash), and these
next to this folder:

```
workspace/
  fourth-degree-burns/          this repo and its submodule
  xboxrecomp/                   the toolkit: branch integration of the fork
  deps/vulkan/include/          Vulkan-Headers (headers only)
  deps/imgui/                   Dear ImGui v1.93.0, for the renderer's menus (Esc, F1) and panel (F10)
  extracted/bo4/                your own unpacked disc (default.xbe and data)
```

```
git clone https://github.com/recomplicated/fourth-degree-burns
git -C fourth-degree-burns submodule update --init
git clone -b integration https://github.com/recomplicated/xboxrecomp xboxrecomp
git clone https://github.com/KhronosGroup/Vulkan-Headers deps/vulkan
git clone -b v1.93.0 https://github.com/ocornut/imgui deps/imgui
git -C xboxrecomp checkout $(cat fourth-degree-burns/TOOLKIT_COMMIT)
```

- One submodule, `common`:
  [xboxrecomp-common](https://github.com/recomplicated/xboxrecomp-common), the regen script,
  the CMake setup, the playbook and the debugging tools.
- `TOOLKIT_COMMIT` pins the toolkit commit; `regen.sh` refuses a different
  one and CMake warns. The last command above checks it out. After
  pulling this repository, run `git -C xboxrecomp fetch` and that command
  again.

Then:

1. Unpack your own disc image, from the `xboxrecomp` folder:
   `python -m tools.xiso unpack <your.iso> -o ../extracted/bo4`
2. Back in this folder, generate the C (Git Bash): `./regen.sh --disasm`.
   It runs Python as `py -3`; without the `py` launcher, set `PYTHON` to
   your `python.exe`.
3. Configure, in a Developer PowerShell for VS 2022 (it has `cmake` on its
   PATH): `cmake -S . -B build -G "Visual Studio 17 2022" -A x64`
4. Build, in the same window: `cmake --build build --config Release --parallel 2`
5. Run: `bin\bo4.exe` (options: `--headless`, `--game-dir DIR` instead of
   `../extracted/bo4`, `--seconds N`)

Saves go to `saves\bo4`, an emulated Xbox hard disk. The game opens no console:
what it prints goes to `logs\bo4.log`, written afresh by each start, or to
wherever stderr is redirected.

The bring-up playbook is `common/docs/playbook/README.md`.

### Build times

Measured 2026-12-10 on 16 logical cores, `XR_OPTIMIZE_HUGE` off, toolkit
ee580359, after a toolkit move that changed the translator: every step of
`regen.sh` ran, and every generated file and the toolkit runtime were
recompiled. `regen.sh` was timed again on 2026-12-20 with `--disasm`, toolkit
159b8b19 (disassembler and translator in Rust). 24,600 functions, 2,240,876
lines of C in 25 files.

| Step | Time |
|---|---|
| `./regen.sh` | 28 s |
| `cmake --build build --config Release --parallel` | 1 min 59 s |

## License

GPL-3.0 (`LICENSE`).
