# DS games at a real 120 frames a second (prototype)

A DS refreshes 60 times a second and no patch can make a game draw more often. This prototype lets the
emulated display refresh at 120 Hz while a patched game asks for it. No frames are generated.

**State (2026-12-21): checked on a computer and a Retroid Pocket Duo.** The Android app builds, but it has not been run or
measured on a device yet, so whether one keeps up with 120 is not known.

## How it works

- **Core** (`patches/melonDS-android-lib-refresh120.patch`): at 120 Hz lines take half as long and the
  geometry engine works twice as fast. Timers, sound and the clock keep their speed. The ARM9 runs at 4x
  with the bus at 2x, as a step then has half the time.
- **The game asks.** Register `0x04FFFA80` (not a DS one) reads 2 where 120 Hz is available and 0 on a DS
  or another emulator. A patch writes 2 in the scenes it has adapted and 1 elsewhere, so menus, battles
  and dialogue keep their own speed with no changes.
- **App**: the frame limiter follows the display's rate, and the surface asks Android for 120 Hz.

System properties, read when the app starts: `debug.wm.refresh` (0: as the game asks, the default; 1; 2:
always) and `debug.wm.arm9x` (1, 2 or 4). `adb logcat -s wm120` shows the speed and the work a frame.

## Pokemon SoulSilver (USA)

`mods/soulsilver-120/` is the overworld part of the 60 fps patch in
https://github.com/WonderAliceUwU/60fps-ds-3ds, with steps, animations and waits divided by 4 instead of 2.
Build with `DS60_TOOLS=<that repository>/tools python3 mods/soulsilver-120/build_codes.py`.

Walking in the Pokemon Center, on a computer (`tools/host`):

| | ARM9 | Different images a second | Tiles walked in 0.9 s |
|---|---|---|---|
| Original | x1 | about 30 | 6 |
| 60 fps patch | x2 | 60 | 6 |
| This one | x4 | 120 | 6 |

Outdoors (Vermilion City) the route is the same as the original's too. With the ARM9 at x2 the steps do
not fit, and the patch's load check goes back to 30 most of the time.

On a Retroid Pocket Duo in its high performance mode: 120.0 frames a second walking indoors and
outdoors, about 7.1 ms of work a frame of the 8.33 there are (95 % under 8.8, so the margin is thin).
Walking speed is the original's. In its limited mode it reached 80 before the last improvements; not
measured since.

The core patch also has fixes from WatermelonDS (64-bit square roots, VRAM status, a sound buffer leak,
the 12-bit microphone), skips the time both CPUs wait (after Dusknight4's WideMelon; pictures and sound
are the same as without), and loads save states made with the ARM9 at another speed.

Not checked: jumps and ledges, the bicycle, surfing, emotes, long sessions, and saving. Battles,
menus and events stay at the game's own 30.

The ARM9's speed is a setting (System, "DS processor speed"): x1, x2, x4, or automatic, the default,
which is x4 while a game is at 120 Hz and x2 otherwise. It can change while a game runs.

## Building

Apply the patch in `melonDS-android-lib`, put librashader's headers and arm64 library in
`app/build/generated/librashader` (or build it with Rust as usual, without `-Pprototype`), then
`./gradlew -Pprototype :app:assembleGitHubProdRelease`. It installs beside WideMelon as "WideMelon 120".
