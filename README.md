# Fourth Degree Burns

**Burnout Revenge** for the original Xbox (USA), running natively on Windows, and
on Linux through Proton. You bring your own disc.

**[Download the latest release](https://github.com/recomplicated/fourth-degree-burns/releases/latest)**

[![Burnout Revenge running on PC](https://img.youtube.com/vi/9xkJSPq9QMs/maxresdefault.jpg)](https://www.youtube.com/watch?v=9xkJSPq9QMs)

- Widescreen, up to 5x resolution, antialiasing
- Upscaled textures, made on your PC
- Stereo or 5.1 sound
- Ten optional mods

## What you need

- 64-bit Windows 10 (1803 or later) or 11, or Linux with Steam and Proton
- An NVIDIA GTX 900 series, AMD RX 400 or newer, with a driver from 2023 or later
- Your own Burnout Revenge (USA) disc for the original Xbox, as a disc image (.iso)
- 5 GB of free space, ideally on an SSD

## Installing

1. Unpack the release zip into a folder of its own.
2. Start `Burnout Revenge.exe`, choose your disc image and press **Install**. It
   builds the game in about 3 minutes.
3. Press **Continue**, then **Play**. Next time, the same `Burnout Revenge.exe`
   starts it.

**Linux, SteamOS and Bazzite:** start `setup-linux.sh` instead. It adds the game
to your Steam library. Tested on a PC with Bazzite and a Legion Go S.

## Playing

- **Esc**, or **Back** + **Start** on the pad, opens the settings.
- To drive with the keyboard, turn it on in the launcher's **Controls and sound**
  tab.
- The launcher's **Update** button keeps your saves and settings. Coming from 0.1
  or 0.2? Delete the `source` folder and unpack the new zip over the old one.
- Xbox Live doesn't work.

Something wrong? [Open an issue](https://github.com/recomplicated/fourth-degree-burns/issues)
with `logs\bo4.log`, or `logs\setup.log` if setup failed.

## Upscaled textures

Press **Create** in the launcher's **Textures** tab. It takes about 1 minute on an
RTX 3080 or 4 on an RX 480, and 1.8 GB. **F7** compares them in the game.

<img width="800" alt="Car grille, fence, shop signs and road: original on the left, upscaled on the right" src="https://github.com/user-attachments/assets/31e13045-d6f3-4946-bf0a-8bf7de3f0f07" />

## Mods

Turn them on in the launcher's **Mods** tab. All are off at first.

- **60 fps everywhere:** menus, split screen, takedown cameras and Crash events too
- **Custom chase camera:** set its height, distance and tilt
- **Increased car detail distance:** cars stay detailed farther away
- **Stronger aftertouch:** steer your wreck harder
- **Faster Crash retries:** the camera flies back sooner
- **No high-speed camera shake**
- **No traffic checking in races:** hitting traffic from behind wrecks you
- **Triple boost:** the boost bar fills three times faster
- **Unlock bonus vehicles**
- **Metric units**

## More

- [Building it yourself](docs/building.md), for developers
- [How the mods were made](docs/mods.md), and how to write your own

No game data here: this repository has only original code, and everyone builds
from their own disc.

Built with [xboxrecomp](https://github.com/sp00nznet/xboxrecomp). Ideas from
DeimanSt's [Burnout Re-Balanced](https://github.com/DeimanSt/Burnout-Re-Balance)
(no traffic checking), Jack and Vee's
[Startup Movie Skip](https://github.com/Chrome4fan4/Movie-Skip) (skipping the
logos) and buvk (metric units). GPL-3.0 (`LICENSE`).

An unofficial fan project, not affiliated with or endorsed by Electronic Arts or
Criterion Games. Burnout is a trademark of Electronic Arts Inc.
