# How the mods were found

A breadcrumb trail for anyone writing their own. The mods are in
`config/mods.ini`; the format and the launcher's Mods tab are described in
`common/docs/mods.md`. Addresses are the game's own (US release); on the PC
they are read at the game's memory base, `g_xbox_mem_offset`.

## Tools

- **The generated C** (`src/recomp/gen`, made by `regen.sh` from your own
  disc, never committed): search it for an address to see every read and
  write.
- **The XBE's strings**: the game ships the names of its tuning values.
- **The game's tuning table**: about 690 named values, each registered with
  a name, a category and a `.cfg` path by `sub_001B3B50` (value address,
  name, category, file, ...). The table is at `[0x4EB090] + 4`: count at
  +8, entries at +0xC, 32 bytes each (value address at +0, name at +0xC,
  category at +0x10, file at +0x14). Per-car entries point at a temporary
  copy, so their address says nothing.
- **Reading a running game** (read-only, no debugger attached):
  `cdbX64 -pv -p <pid> -c "df poi(bo4!g_xbox_mem_offset)+0x42A040 L1; qd"`.
- **A route** to get into a race quickly:
  `common/tools/routes/route.py play in-game --keep RECOMP_MODS=<id>`,
  then read the value while the race runs.

## `Data/vdb.bin`

The game's tuned values, loaded at start. It is a flat run of 4-byte values
(not key and value pairs). Values used per event are copied from it when
the event loads, so check a value in a race, not in the menus. The exe's own
defaults are often different: when the race's value differs from the
exe's, the file is where it comes from.

## No traffic checking in races (code mod)

1. The string "Minimum closing speed to check traffic (MPH)" led to a
   tuning value at `0x42A040`: 75.
2. 75.0 occurs once in `vdb.bin`, at 0x20FC. Patched to 3500 (the value the
   PS2 Burnout Re-Balanced patch uses), traffic checking stopped, but in
   every mode, Traffic Attack too.
3. To keep Traffic Attack and Crash, it had to be code. `0x42A040` is read
   only in `sub_000F56C0`, the check. The current event's mode object is at
   `[[0x549178] + 4]`; its virtual slot 76 (vtable +0x130) returns the event
   type (1 Race, 3 Burning Lap, 8 Traffic Attack, 9 Crash; the game compares
   it the same way).
4. `src/traffic_check.c` wraps the check (`recomp_manual.c` calls it instead of
   `sub_000F56C0_gen`) and raises the threshold for the call only, unless the
   event is Traffic Attack or Crash.

## Triple boost (data mod)

1. "Boost Earning Multiplier" in the tuning table: `0x42B958`, 0.667 in a
   race. Patching that one value changed nothing in play.
2. The code reads it as an array: `0x42B948` bar sizes, `0x42B958`
   multipliers and `0x42B968` boost rates, four each, indexed by the bar's
   length (x1 to x4). Only the x1 bar had changed.
3. In `vdb.bin` the four multipliers sit side by side at 0xA31C (0.667, 1,
   1.5, 2) and the bar sizes at 0xA34C (240, 360, 540, 720).
4. The code adds a bonus to the multiplier and multiplies a stunt's boost by
   it, so raising it fills the bar faster. The mod patches all four, times
   three.

## Stronger aftertouch (code mod)

Nothing named led to the steering, so the code was found by what runs
during aftertouch:

1. A temporary build, regenerated with every function traced
   (`--trace-functions`, all of `functions.json`), counted each function's
   calls in two piles: while the left stick was held down, and the rest.
   The player held it down only during aftertouch, in four crashes in a
   race (a hot lap has no aftertouch: it needs opponents).
2. Of the functions called about once a frame, `sub_00100990` ran 49 times
   a second with the stick down and about once without. It reads the
   stick, pushes the wreck by stick direction x 0.04 x a strength, and
   limits its turn to 0.4 / (1 + another car field) x the same strength.
3. The strength is car + 0x138C. Its one writer, `sub_001172A0`, copies it
   from the car's physics block + 0x1F0: "Physics/Aftertouch / Maximum
   Value" (1.0). The `MEDIUSCAR*.cfg` cars that register it are the race's
   cars, yours included (traffic registers 25 values, not 138). Nothing
   else reads it.
4. `src/aftertouch.c` wraps `sub_00100990` and multiplies the strength for
   the call, by its value `strength` (2 by default; the Mods tab changes it at
   once). A data mod would need one patch per car in `vdb.bin`.

## Unlock bonus vehicles (code mod)

1. The game must look for the other games' saves by title ID. Burnout 3's
   (`0x4541005B`) and Madden's (`0x45410075`) each have a function that does
   (`sub_001BAAF0`, `sub_001BAB40`), called while a profile is made.
2. On a hit they set a byte in the profile, +0x4C4 for Burnout 3 and +0x4C5
   for Madden, and call `sub_0003BB10`, which works out everything the
   profile has unlocked. Both vehicles are on the disc.
3. `sub_0003BB10` also runs when a profile is loaded, so
   `src/vehicle_unlock.c` sets both bytes before it. The game saves them,
   so the vehicles stay unlocked without the mod.

## Increased car detail distance (code mod)

1. The car and traffic drawing (`sub_001AEC00`, `sub_001A70D0`) compare the
   squared distance to the camera with a few globals. `sub_00015980` sets
   them when a race loads.
2. Race cars have four models, changing at 15, 30 and 60 (`0x556E08`,
   `0x556E0C`, `0x556E10`); traffic three, changing at 20 and 80
   (`0x556E14`, `0x556E18`). Wrecked traffic uses the same two.
3. `src/car_detail.c` multiplies them after `sub_00015980` by its value
   `distance` (3 by default; a change in the Mods tab applies from the next
   race). Traffic stops being drawn at 275 (`0x6C1E50`, squared): not changed.
4. The track is different: it has no such distance. Sections up to 4 away
   have a detailed model, those up to 8 a simple one, and each section
   carries a ready-made list of what can be seen from it.

## No high-speed camera shake (code mod)

1. All the camera's shakes are one effect with 13 types, updated by
   `sub_0014B850` and started by `sub_0014B5F0` (ecx = the type). Its callers
   show what starts each type.
2. `sub_00155340` runs every frame. Once boost has been held for 3 seconds
   (`0x42B8CC`) it compares the car's speed with its top speed (car +
   0x1364, MPH) times a share, 0.75 at `0x42B8C4`. Above it, type 11 builds
   up over five seconds. Logged in a race: nothing else shakes the camera at
   speed, except a one-second kick (type 3) as each boost starts.
3. `src/speed_shake.c` raises the share for the call, so the build-up never
   starts. The other types are started elsewhere and still play, the kick too.

## 60 fps everywhere (code mod)

Races run at 60 fps; the rest of the game at 30.

1. `sub_000201A0` is the frame-rate switch, called as the screen changes: al
   set is half the display's rate. It sets the step the game advances by each
   frame (`0x4EDF78`) and D3D's present interval (`0x86DC7C`) together, so the
   game keeps its speed at either rate. Startup and the menus ask for half
   (from `0x12DF5`), a race for full (from `0x1335C`).
2. With that alone, split screen stayed at 30. It has the full rate's step, but
   `sub_00015100` sets the present interval every frame from a flag, `0x549197`
   (the game's state + 0x5B297). Split screen sets it as a race starts
   (`sub_0001F210`); takedown cameras and Crash events use it too.
3. `src/frame_rate.c` asks for the full rate in the first and clears the flag
   before the second. One switch for all of it: the game itself is not made
   any lighter, so the biggest pileups drop below 60 on slower PCs.

## Custom chase camera (code mod)

1. The names "Camera/Follow", "Camera/Bumper" and "Camera/Look Back" in the
   tuning table are per car, so their addresses there say nothing. The code
   that registers them, `sub_00143580`, fills an array at `[0x493378]`:
   0x1B0 bytes for each car, found by the car's ID (`sub_00143400`).
2. In it, "Camera/Follow" is at +0x60: the camera's offset from the car (+0x64
   height, +0x68 distance, negative behind) and, at +0x90, how far it looks
   down in degrees. For one race car: 1.25, -6.45 and 1.3.
3. Written into a running race, a height one higher raised the camera at once,
   with the car sliding off the bottom of the picture: the height does not
   turn the camera. Six degrees more tilt brought the car back.
4. `sub_001527B0` places the camera on its first frame, `sub_00152CC0` on every
   frame after; both read the values through [camera + 0x14]. Crash cameras read
   the same ones, so `src/chase_camera.c` adds to them for those two calls only.

## Faster Crash retries (code mod)

1. The Crash mode's update, `sub_00027D80`, is a list of states (mode + 0x330).
   A retry starts a camera behaviour with message 0x2C, and state 8 waits for
   that behaviour to end before the event is set up again. The same behaviour
   plays the event's intro, with message 0x2A.
2. The behaviour's handler, `sub_00155D70`, leads to `sub_001563D0`, which flies
   the camera to the start: along the intro's path, reversed (`sub_00156790`), or
   in one move when it is close (`sub_00155F30`).
3. Both give the flight 0.025 s for each metre (40 m/s), the path one second
   more at its end. The constant, `0x407A18`, has 24 readers, so it is not the
   place to change it.
4. The path's keys are at behaviour + 0x74 (0x20 bytes each, the time first,
   their count at + 0x68); the one move's time is at the camera director +
   0x1DEC. `src/crash_retry_camera.c` divides them by its value `speed` (3 by default)
   once they are set, for message 0x2C only.
5. More than 300 from the path, the game does not fly at all.

## Metric units (code mod)

1. The XBE has "KPH" beside "MPH", and `HUDUnitKilometres` beside
   `HUDUnitMiles`; the US disc's `MainUS.bin` has the text for all of them.
2. The code that uses them compares `0x475CAC`, the language: 0 (UK English)
   and 1 (US English) take MPH, miles and feet, anything else KPH, km and
   metres, with the numbers converted (3.6 from metres per second).
3. `sub_0001EE30` sets it from the console's language, but the US game then
   sets it to 1 (`sub_00016610`), so a console's setting changes nothing.
4. It cannot just be changed: the text's file is chosen by language and the
   US disc has only the English one, and online play reads it too. Thirteen
   functions read it only for the units; `src/metric_units.c` shows them 2 for
   the call and puts it back.
5. The speedometer's label is chosen when it is made and its number every
   frame, so the mod is on or off from the start.

## Skippable logos (always on, not in the Mods tab)

The idea is the PS2 cheat "Startup Movie Skip" by Jack and Vee, which ends a
startup movie when Start is pressed. None of its addresses apply here.

1. The XBE's list of movie names (`0x428A98`, 0x22 bytes each) has EA, CRRW and
   ATTR at 0x10 to 0x12. `sub_00082BE0` picks one (eax), and three functions
   call it with those: `sub_000923E0` (EA), `sub_00092340` (Criterion) and
   `sub_00092150` (the opening movie). They are the startup's screens.
2. A screen is called with an event at [esp + 4]: 3 as it opens, 4 each frame, 5
   for a button. `0x5D7A54` is the menus' movie: 2 loading, 3 playing, 4 ended.
   At 4 the frame event sends the screen button 2, "continue", which stops the
   movie and opens the next screen.
3. Logged in the unchanged game: Start, Back, A, B and Y each send the opening
   movie's screen that button 2, but the logos' screens never get one.
4. The pads are at `0x4EE4A4`, 0x168 bytes each. The 16 bits at + 0x14 + button
   x 0xC are set for the one frame a button goes down (`sub_00015C90` reads
   them). Start is 0xC, Back 0xD, A, B, X and Y 0x10 to 0x13.
5. `src/skip_logos.c` turns 3 into 4 in a logo's frame event when one of those is
   pressed, so the game moves on by itself. Each press skips one logo.

## HUD in widescreen (follows the Widescreen setting, not in the Mods tab)

The game has a widescreen mode, but its HUD stays 640 wide and is stretched
with the picture.

1. The constants 1/640 and 1/480 led to the 2D drawing, and `sub_001CE850`,
   which draws a tree of parts: each has a place and a scale in its parent
   (+0, +8) and a list of its children (+0x44). `sub_0006C9A0` draws the race
   HUD's tree, one for each player.
2. Logged in a race, the root has only a few children, the anchors: at x 30,
   320 and 610. Everything else hangs from one of them.
   In split screen each player has one more, 640 wide at x 0: it covers that
   half of the picture, so it is left alone.
3. `src/hud_widescreen.c` draws each anchor 3/4 as wide for the call, about
   its edge of the screen (or the middle), then puts it back. The edge is the
   one the overscan crop leaves, or the crop would eat the margin.

The song's card, the start's texts and the menus are stretched too. The same
file draws them in their own shape:

- **The song's card (EA Trax)** is a tree of its own, at `0x479130`.
  `sub_0003EE60` scales its root to the picture before each draw, so the root
  is narrowed inside the draw call (`sub_001CE850`).
- **The 3, 2, 1**: `sub_0001C430` takes its width from the picture's
  (`0x556DB0`).
- **The menus and the pause screen** are drawn by Apt, EA's Flash player, on a
  640x480 stage. `sub_0026F5C0` (context, item, mask) draws one item of the
  tree. An item has its kind in the top 7 bits of +4, its matrix at +0xC, its
  character at +0x48, the next item at +0x50, its depth at +0x54 and its flags
  at +0x58. `sub_002710C9` measures one.
  The rule goes by what an item measures: groups at a side stay at that side,
  wide ones go to the middle, backgrounds and the map keep the full width.
  In an options line, all from the left arrow on moves together.
  The results' panels wait just beside the 640 wide stage, where a narrowed
  one would show, so a panel goes further out the more of it is off the stage.
- **The stars to the next rank** ("FlyingTextEffect", `sub_000C6200`) size
  their letters by height alone, so their width is narrowed there.
- The loading screen's photos are left stretched: they slide by one at a time,
  and choosing a side for each made them jump.

## What did not work

- **More boost per takedown.** A takedown adds a bar and fills it anyway.

## Checking a mod

- The log shows `[MODS] <id>: N bytes in 1 place`; `refused` means the
  original bytes did not match.
- Read the value in a race with the mod on and off.
- Play it, in the modes it changes and in those it must leave alone.
