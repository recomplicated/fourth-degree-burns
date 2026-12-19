# Fourth Degree Burns

A native PC build of the original Xbox **Burnout Revenge** (USA,
Title ID 45410076), produced by statically recompiling the game's
`default.xbe` with [xboxrecomp](https://github.com/sp00nznet/xboxrecomp)
(with fixes, on [a fork](https://github.com/rtaranu/xboxrecomp)), drawing
with the toolkit's Vulkan renderer.

Status: playable in-game.

**[Download the latest release](https://github.com/recomplicated/fourth-degree-burns/releases/latest)**: the zip and how to install it.

[![Burnout Revenge running on PC](https://img.youtube.com/vi/9xkJSPq9QMs/maxresdefault.jpg)](https://www.youtube.com/watch?v=9xkJSPq9QMs)

It shares its toolkit fork and tools with
[Third Degree Burns](https://github.com/rtaranu/third-degree-burns)
(Burnout 3), whose layout it follows.

An unofficial fan project, not affiliated with or endorsed by Electronic
Arts or Criterion Games. Burnout is a trademark of Electronic Arts Inc.

## No game data in this repository

This repository contains **only original code**. It contains no game
executables, assets, or recompiled code derived from them. Everyone builds from
their **own** disc. `.gitignore` excludes disc images, unpacked discs,
generated C, build output, saves and screenshots. Never force-add any of them.

## Playing: the release download

On 64-bit Windows 10 (1803 or later) or 11, unpack a release zip to its own
folder on an SSD, start `setup.exe` and choose your disc image (or drag it
onto the window). It downloads a portable compiler (llvm-mingw), CMake and
Ninja, about 240 MB, into `build/`, unpacks the disc to `game-data/` and
builds the game: start it with Play, or with `Burnout Revenge.exe` next to
`setup.exe`, a small launcher that starts `bin\bo4.exe`.
Nothing is installed. It takes about 8 minutes on a Core i7-4790 (2014)
with an SSD, plus the downloads. Allow 5 GB of disk: 2.3 GB for the disc and 1.2 GB
for `build/`, which can be deleted afterwards. The emulated Xbox hard disk in
`saves/` says 5 GB, but its files are sparse and take up almost nothing
(a copy of them may take the full size).

<img width="940" height="648" alt="install" src="https://github.com/user-attachments/assets/b3ea7766-ccd2-4e46-b48c-1f968c85602c" />

The picture is 16:9. For 4:3, turn off Widescreen in the launcher or the settings menu (Esc, or
hold Back) and start the game again.

It needs a graphics card with `VK_EXT_extended_dynamic_state3`: an NVIDIA GTX
745, an AMD RX 400 or newer, with a driver from 2023 or later.

GitHub's "Source code" archives do not build: they lack the submodule and
the toolkit. `common/tools/release.py` makes the release zip.

## Building (Windows)

Requirements: Visual Studio 2022 (C++ workload, CMake), Python 3 with
`capstone` (`pip install capstone`), Git for Windows (bash), and these next
to this folder:

```
workspace/
  fourth-degree-burns/          this repo and its submodule
  xboxrecomp/                   the toolkit: branch integration of the fork
  deps/vulkan/include/          Vulkan-Headers (headers only)
  deps/imgui/                   Dear ImGui v1.93.0, for the renderer's menu (F1) and panel (F10)
  extracted/bo4/                your own unpacked disc (default.xbe and data)
```

```
git clone https://github.com/rtaranu/fourth-degree-burns
git -C fourth-degree-burns submodule update --init
git clone -b integration https://github.com/rtaranu/xboxrecomp xboxrecomp
git clone https://github.com/KhronosGroup/Vulkan-Headers deps/vulkan
git clone -b v1.93.0 https://github.com/ocornut/imgui deps/imgui
git -C xboxrecomp checkout $(cat fourth-degree-burns/TOOLKIT_COMMIT)
```

- One submodule, `common`:
  [xboxrecomp-common](https://github.com/rtaranu/xboxrecomp-common), the regen script,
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
recompiled. 24,600 functions, 2,240,876 lines of C in 25 files.

| Step | Time |
|---|---|
| `./regen.sh` | 1 min 25 s |
| `cmake --build build --config Release --parallel` | 1 min 59 s |

## License

GPL-3.0 (`LICENSE`).
