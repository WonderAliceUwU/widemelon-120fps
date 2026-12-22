# DS games at a real 120 frames a second (prototype)

A DS refreshes 60 times a second and no patch can make a game draw more often. This prototype lets the
emulated display refresh at 120 Hz while a patched game asks for it. No frames are generated.

**State (2026-12-21): plays on a Retroid Pocket Duo**, at a full 120 in the scenes measured below. Not tried on other devices.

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
https://github.com/WonderAliceUwU/ds-3ds-60fps-120fps, with steps, animations and waits divided by 4 instead of 2.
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
`app/build/generated/librashader` (or build it with Rust as usual, without `-Pprototype`), then,
with `ANDROID_NDK_HOME` set to the NDK, `./gradlew -Pprototype :app:assembleGitHubProdRelease`. It
installs beside WideMelon as "WideMelon 120".

The core is built with a recorded profile (`tools/pgo/README.md`), on every 64-bit device.

### For one device

`-Pdevice=retroid-duo` adds the instructions and tuning of a Retroid Pocket Duo's processor (Cortex-A720
and A520, ARMv8.6). It has the same package and key, so it replaces the general build and keeps its
settings; its version ends in `-retroid-duo`. On an older processor it crashes: share the general build
unless the other device is known to have the same instructions. Other devices go in `deviceFlags` in
`app/build.gradle.kts`; check `/proc/cpuinfo` first, as a system can hide what its processor has (the Duo
hides SVE). How much of its gain
is from this and how much from the profile has not been measured apart.

## Performance on a Retroid Pocket Duo

Spider-Man: Web of Shadows at 120 Hz (`wos120` in ds-3ds-60fps-120fps), standing still, OpenGL, the
`retroid-duo` build, 2026-12-21:

| | Normal mode | High performance mode |
|---|---|---|
| Fastest core's limit | 1.77 GHz | 2.80 GHz |
| Pictures a second (the app's counter, read by eye) | about 100 (about 90 before the profile and device build) | not noted; the thread has time left, so the limiter holds 120 |
| Emulator thread, share of a core | 98.5 % (no time left) | 82 % |
| Whole console, unplugged (40-50 s each) | 3.9 W | 5.0 W (+29 %) |

Nearly everything runs on that one thread, already on the fastest core, so its work a frame is what
limits. The graphics chip is not the limit. When measuring, read
`/sys/devices/system/cpu/cpu7/cpufreq/scaling_max_freq` first: the mode changes the result more than any
build does.

The ARM9 at x4 costs the same as at x2 in this game (measured on a computer): the time both CPUs wait is
skipped. At x1 the game only makes 59 steps a second.

### Second round: less work for the same picture

- **2D layers:** the 128 sprites are looked at once a line instead of four times; tiles with nothing in a
  row are skipped, and so are sprite passes with no sprite of that priority; lines with no blending or
  brightness skip that step.
- **Geometry engine:** see below.
- **Profile** recorded again from nine scenes of eight games, with the 2D path that OpenGL uses.

On a computer (M-series Mac, JIT, no 3D drawing, 2D as for OpenGL, best of four, with other work running),
against the build before it: Web of Shadows -14 %, Sonic Chronicles -14 %, SoulSilver -20 %, Sonic Rush -22 %,
and in games not in the profile, Friend or Foe -33 % and Pokemon Black -20 %. Pictures and sound are the same
in six scenes of four games, with the software renderer and with the 2D path for OpenGL.

On a Retroid Pocket Duo (its own build, OpenGL, normal mode, standing still in Web of Shadows) the counter
went from about 100 to 120. The emulator thread is still at 98 % of its core there, so there is little to
spare for heavier scenes; the graphics card is at 22 %.

### Third round: the 2D on another core

With OpenGL, the two screens' 2D lines are drawn on a second thread ("Lines2D"), by the same code. The
emulator hands over each line with the registers, palette and sprite list it had. It only waits when video
memory that the 2D reads changes, before lines that capture or show memory (those stay on its own thread),
and at the end of the frame. The 3D picture has two textures, so the next can start while the last one
waits for its 2D. *Settings › System › Draw 2D on another core* turns it off, also while a game runs.

On a Retroid Pocket Duo (its own build, OpenGL, normal mode, standing still in Web of Shadows), switching
it on and off twice in the same scene, 6 s each, 2026-12-22:

| | Off | On |
|---|---|---|
| Pictures a second (the app's counter, one reading) | 113 | 120 |
| Emulator thread, share of a core | 98 % | 86-88 % |
| 2D thread, share of another core | - | 28-29 % |
| Graphics card | 22 % | 22 % |

On a computer (M-series Mac, JIT, no 3D drawing), time a frame: Sonic Chronicles -35 %, Web of Shadows
-23 %, SoulSilver -19 %, Sonic Rush -18 %, Pokemon Black -17 %, Friend or Foe -9 %.

Checked: the 2D data and the sound are the same with it on and off in ten scenes of eight games, and a race
checker finds nothing in two of them (Pokemon Black with captures, and Sonic Chronicles). In widescreen, one
scene of Web of Shadows was compared by eye. Not measured: battery, and scenes in motion.

### What could make it faster

Not done. On a computer, without the 3D drawing, the emulator thread's time goes mostly to the geometry
engine and its command queue.

1. **Geometry engine.** Still the largest part. Done so far: matrices on NEON, a short way for polygons that
   are all inside the view, and for DMA from main memory to the command queue. That gave 3-6 % in Web of
   Shadows and nothing in Sonic Chronicles; what is left is spread thin.
2. **Profile from the device.** The current one is from a computer, so it knows nothing of the OpenGL
   code. Recording in the app would cover it.
3. **The app's own frame log** (`wm120`, in the first prototype), to measure pictures a second and work a
   frame without reading a counter.

Vulkan is not a way to it for now: it runs clearly worse than OpenGL on this console, as seen in play. Its
emulator thread is less loaded (81-86 % against 98 %, before these builds), but that is not time to
spare: a thread that waits for the graphics card shows as less loaded too, and the Vulkan code has many
such waits. Where it waits has not been measured.

### Sound when the speed drops

At 120 Hz a console in its normal power mode can spend seconds at 105-115 fps. The sound's speed control never goes under
1, so the queue ran dry again and again. Now, under 75 % of the level aimed at, the queue is refilled by stretching the
sound (`SPU::BufferAudio`). Simulated on a computer with work times like those logged on a Retroid Pocket Duo:

| speed | cuts in 2 s before | now |
|---|---|---|
| 120 fps | 0 | 0 |
| 110-112 fps | 4-9 | 0 |
| 100 fps, 80 fps | not measured | 0 |
| 60 fps (half speed) | not measured | 3-13 |
| 120 fps with a 67 ms stop | 1 | 0-1 |

## HUD at the sides in widescreen

`melonDS-android-lib/src/WideHud.h` looks at the finished 2D picture of the top screen, each time it is composed, and
groups the pixels that are over the 3D into pieces (parts less than 8 pixels apart go together). A piece goes to a side if it
is within 14 pixels of it and at least 56 from the other one. The compositor then draws it at that side of the wide
picture, over the 3D that is there, and shows the 3D where it was.

What stays: anything that crosses the screen (dialogs), marks under 20 pixels (they follow things in the scenery), what
has not been still for 100 pictures (comic words) unless it touches the side or was already seen in that place, and
everything when there is a 2D picture behind the 3D (battles in Pokemon Platinum), because that one is only 256 wide.

Once a piece has been 100 pictures in a place with the same size, only that part moves: a mark over an enemy that passes
next to a life bar (Spider-Man 3) does not go along, unless it stays there as long.

Games that draw 3D on both screens in turns keep the whole last wide picture on the frames in between, not only its sides,
if its HUD was moved: at most 4 in a row.

Checked on the Mac: Pokemon Black (battle), Spider-Man 3, Web of Shadows, Ultimate Spider-Man, Friend or Foe, Mario Kart DS and
Pokemon Platinum in an Android emulator with OpenGL. Not checked on a device. It takes 0.03 to 0.12 ms a picture on the Mac.
