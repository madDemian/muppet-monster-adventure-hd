# Muppet Monster Adventure HD

**[Русский](README.md)** · [Changelog](CHANGELOG.md)

Muppet Monster Adventure (PlayStation, 2000) as a program for Windows and Apple silicon Macs: high resolution, wide screen, picture effects, mouse control and saving with one key.

![Before and after](docs/before-after.jpg)

The game is not included: you need an image of **your own disc**. The port itself was made by [darkuni](https://github.com/darkuni/muppet-monster-adventure-recomp); this project goes on top of its version 0.1.

This project adds two picture modes (Enhanced and Max), mouse control, W A S D and arrow keys, saving with **K** or **F6**, a sound output for Macs that does not crackle, a choice of W and S under water, a log with the cause of a crash, and an installer for the Mac.

## An image of your disc

You need the American version, **SLUS-01238** (the number is on the disc).

- **Windows:** in [ImgBurn](https://www.imgburn.com/) choose *Create image file from disc*. You get a `.bin` and a `.cue`; keep them in one folder.
- **Mac**, with an external drive and [Homebrew](https://brew.sh):
  ```bash
  brew install cdrdao
  ```
  ```bash
  diskutil unmountDisk $(drutil status | awk '/Name:/{print $NF}')
  ```
  ```bash
  cdrdao read-cd --read-raw --datafile muppet.bin muppet.toc
  ```
  ```bash
  toc2cue muppet.toc muppet.cue
  ```

## Install on Windows

64-bit Windows 10 or 11, about 400 MB.

1. Get `MuppetMonsterAdventure-v0.1-win64.zip` from [the port](https://github.com/darkuni/muppet-monster-adventure-recomp/releases/tag/v0.1) and unpack it, for example to `C:\Games\Muppet Monster Adventure`. The path must have **Latin letters only**, or the game does not start.
2. Drag your `.cue` onto `muppetmonster.exe`. The port imports the disc once into `assets.dat` and starts the game. Close it with F1, *Quit game*.
3. Get `Muppet-Patch.exe` from [Releases](../../releases) of this project, run it and choose the same folder.
4. Play with `muppetmonster.exe`. The port no longer needs the disc image.

Windows may warn that the file has no paid signature: *More info*, *Run anyway*. You can also [build it yourself](#build). Your earlier settings of the port are kept in `muppetmonster-before.ini`.

**Update from 1.0:** run the new `Muppet-Patch.exe` and choose the same folder.

**Undo:** delete `muppetmonster.exe`, `SDL2.dll` and `mouse.ini`, then rename `muppetmonster-original.exe` to `muppetmonster.exe` and `SDL2real.dll` to `SDL2.dll`.

## Install on a Mac

Apple silicon (M1 or later), about 2.5 GB while installing. Tested on an M3 with macOS 26. Intel Macs do not work.

1. Install Apple's command line tools if you do not have them: `xcode-select --install`
2. Download this project (**Code**, **Download ZIP**), unpack it, and in its folder run:
   ```bash
   python3 mac/install.py ~/Downloads/muppet.cue
   ```
3. Open `Muppet Monster Adventure HD.app` in `~/Games/Muppet Monster Adventure HD`.

The installer downloads the port and [Mach9](https://github.com/athei/mach9) from their own pages, checks their SHA-256, imports the disc and adds the patch. The image is only read. An `assets.dat` made by the port works in place of the `.cue`.

**Update from 1.0:** close the game, download this project again and run this in its folder; the saves and settings stay:
```bash
python3 patch.py ~/Games/"Muppet Monster Adventure HD"/game
```

**Remove:** move the folder to the Trash. Your saves are in `game/memcard1.mcd`.

## Controls

| Key | Action |
|---|---|
| W A S D, arrows | walk, choose in menus |
| mouse left and right | camera; in a dash and under water it turns Robin |
| left button, F | shoot |
| right button, E | spin attack |
| wheel press, R | triangle, back in menus |
| Space, X | jump, confirm in menus |
| Shift, Q | dash |
| C and V | camera |
| Tab, M | score, list of levels |
| Enter | pause |
| **K, F6** | **save** |
| F1, Esc | settings, frees the pointer |
| F5 held | fast-forward |
| F11 | window or full screen |

Gamepads work by themselves. **Swimming:** R dives (you need the swamp monster's amulet); under water hold Space to go forward, W goes down, S goes up.

`mouse.ini` beside the game: `Speed=100` is the sensitivity in percent, `Invert=1` swaps left and right, `Enabled=0` turns the mouse off, `NaturalUpDown=1` makes W go up under water. Restart the game after a change.

## Saving

**The game does not save by itself.** Press **K** or **F6** (Fn+F6 on a Mac) while playing: for about 15 seconds the game walks through its own menu and your keys wait. It writes to the **first slot, over** the earlier save. By hand: Enter, *SAVE GAME*, *YES*. To go on later choose *LOAD GAME* in the main menu. The saves are in `memcard1.mcd`.

## Picture

F1, *Screen filter*: *Off*, *Enhanced* or *Max*. On Windows the patch sets 6x and Max, on a Mac the installer sets 4x and Enhanced. On integrated graphics begin with *Off* and *Resolution* 3x.

## Problems

| Problem | What to do |
|---|---|
| The window flashes and closes | the path to the folder has letters outside the Latin alphabet |
| Slow | *Screen filter* Off, *Resolution* 3x |
| Textures on the ground flicker and jump | press F1 and turn *Precise geometry* off. On a Mac with 4x and Enhanced the flicker was almost gone to the eye, but it still happens now and then: the port draws the ground that way. Measured in one place of the game, the sharpest jumps fell by about 10 percent. Edges may wobble |
| The mouse does not turn the camera | click in the window or press W |
| Windows offers Sticky Keys after many presses of Shift | decline and dash with Q |
| Crash | open an Issue with `muppet-log.txt` and `muppet-log-old.txt`; look through them first, a path can hold your name |

## Tested and not tested

**Tested:** F6 (first save, over an earlier one, loading) in the hub and on the second level, on a Mac; on a Windows laptop, saving with F6 and through the game's menu, and the way to the second level; mouse, keys (K and Shift too) and the way between the first levels, on a Mac; the sound on a Mac (no break in half a minute of a silent measurement, less crackle by ear); the patch installer in Wine (install, repeat, foreign version, empty folder); the Mac installer from an `assets.dat`, up to the opening logos.

**Not tested:** the whole game; version 1.1 on real Windows, where the sound still goes through SDL; `Muppet-Patch.exe` on real Windows (the game with the same changes did start there); importing a `.cue` through the Mac installer (the import itself worked when started by hand); the commands for reading a disc on a Mac.

**Known:** on one Windows laptop with integrated AMD graphics the game crashed on the way to the second level. Later the second level opened on the same laptop, but the cause is not known, and the crash could not be repeated on a Mac. Save before you leave a level.

## Build

macOS or Linux with `mingw-w64`, `makensis`, Python 3 and the unpacked port v0.1:
```bash
bash mouse/build.sh "/path/to/port/SDL2.dll" bin && rm bin/SDL2real.dll
```
```bash
bash windows/make.sh "/path/to/port"
```
The first makes `bin/SDL2.dll`, the second `dist/Muppet-Patch.exe`. `python3 patch.py PORT_FOLDER` does the same as the installer on any system.

## Credits and licences

The [PC port](https://github.com/darkuni/muppet-monster-adventure-recomp) by darkuni (MIT, [text](docs/port-LICENSE.txt)) is the main part of the work. [SDL](https://www.libsdl.org) (zlib), [Mach9](https://github.com/athei/mach9). No files of the port or the game are here. The code of this repository is under the [MIT licence](LICENSE) and was written with the help of an AI assistant.

This is an unofficial fan project, not connected with the owners of The Muppets or Muppet Monster Adventure, and it earns nothing. The game, its names, characters and pictures belong to their owners.
