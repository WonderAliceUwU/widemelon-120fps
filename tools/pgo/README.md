# The core's recorded profile

`core.profdata` says which code of the core runs the most, recorded from games. The app's arm64 build
uses it (`MELONDS_PGO` in `app/CMakeLists.txt`, on by default). The emulation is the same, only faster.
It holds counters and function names, nothing from the games.

On a computer (M-series Mac, JIT, without the 3D drawing, both with `-O3 -flto=full`):

| At 120 Hz | Without | With |
|---|---|---|
| Web of Shadows, 20 s of play | 4.7 s | 3.9 s (-18 %) |
| Sonic Chronicles, 15 s of play | 3.3 s | 2.9 s (-14 %) |

(Median of three runs, with a first profile from those two games; the scene timed for Web of Shadows is
not the one recorded.) In Web of Shadows a checksum of 1200 pictures and the sound was the same.
On a Retroid Pocket Duo, together with `-Pdevice=retroid-duo`, Web of Shadows went from about 90 to about
100 pictures a second: see `docs/refresh-120hz.md`. The gain is smaller there, as the same thread also
feeds the graphics driver.

## Recording it again

After large changes to the core (code that no longer matches is built as usual, so an old profile does
no harm, it only helps less):

    cmake -S tools/host -B build/host-profile -G Ninja -DVULKAN_HEADERS=<see tools/host/CMakeLists.txt> -DPROFILE=ON
    ninja -C build/host-profile
    NULL3D=2 ARM9X=0 LLVM_PROFILE_FILE=build/a.profraw build/host-profile/host GAME.nds --secs 12 --keys ...
    python3 tools/pgo/make_profile.py <NDK> tools/pgo/core.profdata build/*.profraw

The current one is from Web of Shadows (120 Hz tutorial, and 4 s with the software 3D renderer), Sonic
Chronicles (120 Hz field), and from the start at 60 Hz: Sonic Rush, Pokemon SoulSilver, Platinum and White 2,
Bakugan Battle Brawlers and Spider-Man 3. `NULL3D=2` draws the 2D as for OpenGL, which the app uses. The table
above is from the first profile; for the current one see `docs/refresh-120hz.md`.
