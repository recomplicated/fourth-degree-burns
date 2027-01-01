# Fourth Degree Burns

**Burnout Revenge** for the original Xbox (USA, Title ID 45410076), running
natively on Windows, and on Linux through Proton. You bring your own disc,
and setup turns it into a PC game: sharp at high resolutions, in widescreen,
with a modern controller.

**[Download the latest release](https://github.com/recomplicated/fourth-degree-burns/releases/latest)**

[![Burnout Revenge running on PC](https://img.youtube.com/vi/9xkJSPq9QMs/maxresdefault.jpg)](https://www.youtube.com/watch?v=9xkJSPq9QMs)

An unofficial fan project, not affiliated with or endorsed by Electronic
Arts or Criterion Games. Burnout is a trademark of Electronic Arts Inc.

## What you need

- Windows 10 or 11, 64-bit, or [Linux with Proton](#linux)
- An NVIDIA GTX 900 series, AMD RX 400 or newer, with a graphics driver
  from 2023 or later
- Your own Burnout Revenge (USA) disc, as a disc image (.iso)
- About 5 GB of free space, ideally on an SSD

## Installing

1. Download the release zip (not GitHub's "Source code" archives, which
   won't build) and unpack it into a folder of its own.
2. Start `setup.exe`, browse to your disc image (or drag it onto the window)
   and press **Install**. Setup builds the game on your PC: about 3 minutes,
   plus 240 MB of downloads. Nothing is installed outside the folder. If
   Windows warns that `setup.exe` came from the internet, choose **More info**,
   then **Run anyway**.

<img width="722" height="725" alt="setup" src="https://github.com/user-attachments/assets/f4a417d0-46ed-4495-82e9-f2946632f8f2" />

3. Press **Continue** to open the launcher, pick your settings and press
   **Play**.

<img width="642" height="672" alt="launcher" src="https://github.com/user-attachments/assets/c38a42f1-c916-4a9d-8ed7-63e1022dc6e2" />

From then on, start the game with `Burnout Revenge.exe` in the folder. The
first start prepares the graphics, for about half a minute on an older PC.

## Linux

Setup and the game run under Steam's Proton. This is new: so far it's tested
on one PC, an AMD RX 480 with Bazzite. Steam Deck, newer AMD, NVIDIA and Intel
cards are untested on Linux:
[reports are welcome](https://github.com/recomplicated/fourth-degree-burns/issues),
good or bad.

1. Have Steam, with a Proton version installed (**Library**, **Tools**).
2. Unpack the release zip into a folder of its own and start `setup-linux.sh`.
   If a text editor opens instead, right-click it and choose to run it, or run
   it in a terminal.
3. Install as above. **Browse** shows your Linux folders on drive `Z:`.
4. Press **Finish**: Burnout Revenge is now in your Steam library. Play from
   there, and update it with the launcher's **Update** button.

If it doesn't show up in Steam, choose **Games**, **Add a Non-Steam Game**, and
add `Burnout Revenge.exe`. If Steam won't start it, choose a Proton version in
its **Properties**, under **Compatibility**.

With the Flatpak version of Steam, setup ends with two steps to do yourself: let
Steam open the game's folder, and add the game to Steam. It shows you how. Not
tried on a real Flatpak Steam yet.

## Playing

- **Esc**, or **Back** + **Start** on the pad, opens the settings menu. **F1** has
  options for developers: sound checks, rumble, the frame rate and frame capture.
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

## Upscaled textures

Roads, cars, signs and the on-screen text look clearer up close, with the
game's textures at twice their size. This is experimental, and off until you
create them:

1. Open the launcher's **Textures** tab and press **Create**. It takes about
   1 minute on an RTX 3080 or 4 on an RX 480, and 1.8 GB of disk space.
2. Press **Play**. **F7** turns them on or off while you play.

<img width="400" alt="The Textures tab before: press Create" src="https://github.com/user-attachments/assets/bb503eed-c789-4b9d-80c5-2ad42516f3c3" /> <img width="400" alt="The Textures tab when the textures are ready" src="https://github.com/user-attachments/assets/efa1d00b-97f7-41e3-b322-1abeb2696bc3" />

They are created on your PC, from your own copy of the game, and use up to 1 GB
of graphics memory while you play.

Close-ups at 5x resolution. Left: original. Right: upscaled.

<img width="800" alt="Car grille, fence, shop signs and road: original on the left, upscaled on the right" src="https://github.com/user-attachments/assets/31e13045-d6f3-4946-bf0a-8bf7de3f0f07" />
<img width="800" alt="On-screen text, button prompts, medal and counter: original on the left, upscaled on the right" src="https://github.com/user-attachments/assets/938d78eb-f837-4ed3-acb0-9e5bf8e77769" />

## Mods

The launcher's **Mods** tab changes how the game plays: tick a mod and it's
on from your next start. All are off until you choose them.

- **No traffic checking in races.** Hitting traffic going your way wrecks
  you, just like oncoming traffic. Traffic Attack and Crash play as before.
  The idea comes from DeimanSt's
  [Burnout Re-Balanced](https://github.com/DeimanSt/Burnout-Re-Balance) for
  the PS2.
- **Triple boost**, at every bar length.
- **Stronger aftertouch.** After a crash, your wreck steers harder: twice as
  hard by default, tunable in the game's Esc menu.
- **Unlock bonus vehicles**, without a save from either
  game. They stay in your profile if you turn the mod off again.
- **Increased car detail distance.** Cars and traffic change to their simpler
  models much farther off, where it is harder to see: three times as far by
  default, tunable in the game's Esc menu.
- **No high-speed camera shake.** Crashes and hits still shake the camera.
- **60 fps everywhere.** Menus, split screen, takedown cameras and Crash events
  run at 60 fps, as races already do, at the same game speed. The biggest
  pileups can still slow down.
- **Custom chase camera.** A better view of the road ahead. Height, distance
  and tilt are tunable in the game's Esc menu.
- **Faster Crash retries.** The camera flies back to the start three times as
  fast by default, tunable in the game's Esc menu.
- **Metric units.** Speeds in KPH and distances in kilometres and
  metres, the game's own metric units.
- **Skippable logos.** Start or a face button skips the EA and Criterion
  logos, as it already does the opening movie. The idea comes from Jack and Vee's
  [Startup Movie Skip](https://github.com/Chrome4fan4/Movie-Skip) for the PS2.

<img width="642" height="672" alt="image" src="https://github.com/user-attachments/assets/95a003b7-9d60-4f8e-a90d-7b4e04d4260b" />
<img width="608" height="605" alt="The Mods tab in the game's settings menu" src="https://github.com/user-attachments/assets/132988fd-82eb-4ca1-a05d-a6d097086c39" />

Mods are turned on in the launcher. While the game runs, the Esc menu's Mods
tab lists the ones that are on, with a box for each number a mod lets you tune;
it is kept for the next start.

Want to write your own? [docs/mods.md](docs/mods.md) shows how these were found,
and new mods are welcome as pull requests.

## Updating

Press **Update** in the launcher when it says a new version is out, or start
setup again: `setup.exe` on Windows, `setup-linux.sh` on Linux. Your saves are
backed up first, and your settings stay.

Coming from 0.1 or 0.2? Delete the `source` folder, unpack the new zip over
your install and run `setup.exe`.

## No game data here

This repository holds only original code: no game files, and nothing made
from them. Everyone builds from their own disc.

## Building it yourself (developers)

Recompiled from the game's `default.xbe` with
[xboxrecomp](https://github.com/sp00nznet/xboxrecomp), on
[a fork of it](https://github.com/recomplicated/xboxrecomp), and drawn with its
Vulkan renderer. `.gitignore` keeps disc images, unpacked discs, generated C,
build output and saves out of the repository: never force-add them.
`common/tools/release.py` makes the release zip.

Requirements: Rust ([rustup](https://rustup.rs), with the Visual Studio C++
build tools it asks for), Python 3, Git for Windows (bash), and these next to
this folder (the compiler, CMake and Ninja are downloaded in step 3):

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
3. Get the build tools, once: `python common/tools/build.py --get-tools`
   downloads llvm-mingw, CMake and Ninja, the versions the releases use, into
   `../deps`.
4. Build: `python common/tools/build.py`. The first build configures `build/`
   too.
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
| `python common/tools/build.py`, everything (2026-12-22) | 44 s |

## License

GPL-3.0 (`LICENSE`).
