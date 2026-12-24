<p align="center">
  <img src="app/src/main/res/drawable-nodpi/watermelon_icon_default.png" width="140" alt="WideMelon">
</p>

<h1 align="center">WideMelon 120</h1>

<p align="center">
  WideMelon for Android, with DS games at a real 120 frames a second and 2D games in widescreen too.
  <br>
  <a href="docs/refresh-120hz.md">How it works and measurements</a> ·
  <a href="https://github.com/WonderAliceUwU/ds-3ds-60fps-120fps">120 fps and widescreen patches</a> ·
  <a href="https://github.com/pruefsumme/widemelon-android">Original WideMelon</a>
</p>

This is an unofficial fork of [WideMelon for Android](https://github.com/pruefsumme/widemelon-android) by pruefsumme.
Please don't report problems with it there.

<p align="center">
  <img src="docs/screenshots/widescreen.jpg" width="860" alt="Five games, twice each: on the left in 4:3 with black bars, on the right filling the screen, with the life bars and counters at its sides">
  <br>
  <sub>Left: the original 4:3 picture. Right: widescreen, with the HUD at the sides.<br>
  Pokémon White 2, Pokémon Black, Spider-Man: Web of Shadows, Ultimate Spider-Man and Mario Kart DS, at 4x resolution in an Android emulator</sub>
</p>

<p align="center">
  <img src="docs/screenshots/sonic-rush-widescreen.png" width="860" alt="Three moments of Sonic Rush, twice each: on the left the original picture with black bars, on the right a wider one that shows more of the level at both sides">
  <br>
  <sub>Sonic Rush, the same moment of the same run. Left: the original. Right: the game draws more level at both sides</sub>
</p>

## What this fork adds

- **Real 120 Hz.** The emulated DS screen can refresh 120 times a second. No frames are generated: the game itself
  draws them.
- **Only where a patch asks for it.** A game needs a 120 fps patch. Without one it plays as always, and a patched game
  goes back to its own speed in the scenes the patch does not cover. The newest patches cover menus, texts and the title too.
- **DS processor speed.** *Settings › System › DS processor speed*: x1, x2, x4 or automatic, which is the default and
  uses x4 at 120 Hz.
- **A faster core.** Less work for the same picture in the 2D layers and the geometry engine, and a build guided by a
  profile recorded from eight games. On a computer the core needs 14 to 33 % less processor time than before the last
  round of changes.
- **The 2D on another core.** With OpenGL, a second processor core draws the 2D layers, which leaves the main one more
  time for the game. *Settings › System › Draw 2D on another core* turns it off.
- **Sound without cuts when a game slows down.** While a game runs a bit under full speed the sound is stretched, at the
  same pitch, instead of stopping several times a second.
- **No flickering sides in widescreen** in games that draw 3D on both screens in turns (Spider-Man: Friend or Foe).
- **No black frame in widescreen** in games that hide the outermost pixels of the 3D picture (Ultimate Spider-Man).
- **HUD at the sides in widescreen.** Life bars, scores and icons move to the sides of the wide picture, and dialogs stay
  in the middle. It works from the picture, not from a list of games. *Settings › WideMelon › Move the HUD to the sides*
  turns it off. It stays put where the scenery is a flat 4:3 picture, as in the battles of Pokémon Platinum.
- **2D games in widescreen.** WideMelon widens 3D scenes; here a 2D game can fill the screen too. A
  [patch](https://github.com/WonderAliceUwU/ds-3ds-60fps-120fps#cheats) makes the game draw more of its level, so nothing is
  stretched. Sonic Rush is the first one. Each screen gets wider only where it has room: with a 4:3 second display, the bottom
  one stays as the original. It needs OpenGL. [How it works](docs/refresh-120hz.md#2d-games-in-widescreen-more-picture-at-the-sides).
- **Whole cheat folders at once.** A switch on each folder turns all its cheats on or off for patches that come in
  dozens of parts.
- **A build for the Retroid Pocket Duo**, next to the general one.

On a Retroid Pocket Duo, Spider-Man: Web of Shadows with its 120 fps patch reaches 120 in the normal performance mode
standing still, with OpenGL. Busier scenes have not been measured and can drop below. No other device has been tried.

### Getting it

There is no download yet: [build it](docs/refresh-120hz.md#building). It installs next to WideMelon as "WideMelon 120"
(`io.github.pruefsumme.widemelon.p120`).

You also need a screen that runs at 120 Hz and a patch for your game. There are eighteen so far, all work in progress:
Pokémon Black, White 2, Platinum and SoulSilver, Spider-Man: Web of Shadows,
Spider-Man 3, Spider-Man: Friend or Foe, Ultimate Spider-Man, Mario Kart DS, New Super Mario Bros., Sonic Rush, Sonic Rush Adventure, Sonic Chronicles, Pokémon Ranger,
Bakugan Battle Brawlers, Ben 10: Protector of Earth, Code Lyoko and SpongeBob: The Yellow Avenger. Get them, with the progress of each and the widescreen codes for Sonic Rush, in
[ds-3ds-60fps-120fps](https://github.com/WonderAliceUwU/ds-3ds-60fps-120fps#cheats). Turn on either the 60 or the 120 fps
codes of a game, never both.

---

# About WideMelon

From here on this is the original README, without its pictures. Its downloads and package names are those of the original app, not of this fork.

WideMelon draws the 3D in DS games wider, so the top screen fills your display instead of sitting in a 4:3 box. Menus,
text and the HUD keep their normal size. No widescreen cheats or patches needed.

It's the Android version of [WideMelon](https://github.com/pruefsumme/widemelon), built on WatermelonDS and
[melonDS](https://melonds.kuribo64.net/).

## Getting started

Install the APK from the [releases page](https://github.com/pruefsumme/widemelon-android/releases/latest), pick your
ROM folder and start a game. Widescreen is on by default.

WideMelon installs next to melonDS and WatermelonDS, it doesn't replace them. The nightly installs next to the stable
version too.

## Settings worth knowing

- **Renderer:** widescreen only works with OpenGL, which is the default. Vulkan and the others stretch the picture or
  keep 4:3. A game can also have its own renderer set under *ROM Config & Details*, which overrides the global one.
- **Width:** *Auto* matches your screen. 16:9, 21:9 and a custom width are there too, but anything wider than your
  screen adds black bars.
- **Bottom screen:** tap the toggle button in game, or map *Toggle Bottom Screen* to a controller button. It can
  replace the top screen, float in a corner or sit beside it.
- **Two screens:** on handhelds like the AYN Thor the bottom screen goes on the second display by itself.
- **Black lines in Pokémon maps:** turn on *Settings › Video › Conservative coverage fix*.

Everything widescreen related is in *Settings › WideMelon*, and in game under *Widescreen & Screens*.

## Good to know

- DS games were made for 4:3. Some don't draw anything past those edges, so you might see empty sides, things popping
  in or flicker. If a game looks wrong, turn widescreen off for it.
- **Photosensitivity warning:** flicker can trigger seizures in people with photosensitive epilepsy. If a game
  flickers, turn widescreen off.
- Scenes without any 3D keep black bars, there's nothing to widen. (In this fork, a patched 2D game can fill them.)
- Hardcore RetroAchievements always runs at the normal width so it stays fair.

Everything else from WatermelonDS is still here: RetroAchievements, shaders, the layout editor, DSiWare and more.

## Launching from a frontend

For ES-DE, Daijishō and similar:

- Package: `io.github.pruefsumme.widemelon` (nightly: `io.github.pruefsumme.widemelon.nightly`)
- Activity: `me.magnum.melonds.ui.emulator.EmulatorActivity`
- Data: the ROM URI (ZIP and 7z work), with read permission

Let WideMelon scan the ROM folder first, otherwise saves end up in
`Android/data/io.github.pruefsumme.widemelon/files/saves`.

## Building

You need the Android SDK with NDK `28.0.13004108` and CMake, JDK 21, and Rust from [rustup](https://rustup.rs/).

```sh
git clone --recurse-submodules https://github.com/pruefsumme/widemelon-android.git
cd widemelon-android
./gradlew :app:assembleGitHubProdDebug
```

The APK lands in `app/build/outputs/apk/gitHubProd/debug`. Run `./gradlew :app:verify` before pushing, it does the same
checks as CI. `git config core.hooksPath .githooks` runs it on every push.

For signed builds, add `MELONDS_KEYSTORE`, `MELONDS_KEYSTORE_PASSWORD`, `MELONDS_KEY_ALIAS` and `MELONDS_KEY_PASSWORD`
to `local.properties`.

The widescreen changes to the emulator core live in
[pruefsumme/melonDS-android-lib](https://github.com/pruefsumme/melonDS-android-lib) on the `widemelon` branch.

## Credits

- [melonDS](https://github.com/melonDS-emu/melonDS) by Arisotura and contributors
- [melonDS Android](https://github.com/rafaelvcaetano/melonDS-android) by rafaelvcaetano
- [WatermelonDS](https://github.com/SapphireRhodonite/WatermelonDS) by SapphireRhodonite
- [librashader](https://github.com/SnowflakePowered/librashader) and [rcheevos](https://github.com/RetroAchievements/rcheevos)

Licensed under the GPLv3, like melonDS.
