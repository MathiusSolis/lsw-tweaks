# Lego Star Wars (2005) Fix – Widescreen Extra Fix

> **Made with AI.** The reverse engineering, the patch, and this documentation were done by an AI assistant
> (Claude, by Anthropic), working live on the game with the author, who tested every step in-game and decided how
> the result should look. The author is a programmer, but not a low-level/x86 or game modding specialist. Everything
> needed to check, rebuild or improve the work is in this repository, so that someone with that expertise can verify
> it or take it further. See [docs/RESEARCH.md](docs/RESEARCH.md).

**English** · [Español](README.es.md)

An **add-on** for the widescreen patch of **LEGO Star Wars: The Video Game** (2005, PC). It fixes two small things
that patch leaves on very wide screens. It is not a widescreen fix on its own.

## Requirement: install the widescreen fix first

This add-on needs the **"Lego Star Wars (2005) Fix"** widescreen patch, installed and working:

**https://community.pcgamingwiki.com/files/file/4005-lego-star-wars-2005-fix/**

That patch (its `d3d9.ini` calls it "Chip's wrapper") is a `d3d9.dll` + `d3d9.ini` that go in the game folder, needs
the game updated to **1.0.0.2**, and sets the resolution, aspect ratio, HUD and frame-rate cap. Follow its own
instructions first. This add-on does not replace any of its files.

## What it fixes

| Problem with the widescreen fix alone | With this add-on |
|---|---|
| A collected stud **jumps sideways** before it flies to the counter | It flies from where it was, at its size |
| In **Dexter's Diner** the stud counter's coins sit on top of the digits | Coin, digits, coin, spaced as in the original |

Tested at 3840x1080 (32:9). The counter next to the character portrait inside levels is already correct with the
widescreen fix and is not changed.

## Installation

1. Install and set up the "Lego Star Wars (2005) Fix" (see above).
2. Get an ASI loader: [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), Win32 build,
   renamed to **`dinput8.dll`** (the game loads DirectInput 8, and `d3d9.dll` is already the widescreen fix).
3. Copy `dinput8.dll`, `WidescreenExtraFix.asi` and `WidescreenExtraFix.ini` into the game folder, next to
   `LegoStarwars.exe`, `d3d9.dll` and `d3d9.ini`.
4. **Linux / Steam Deck (Proton, Lutris):** Wine only uses a native `dinput8.dll` when asked. Add the environment
   variable (Lutris: game options, system options, environment variables):
   ```
   WINEDLLOVERRIDES=dinput8=n,b
   ```
5. Start the game. `WidescreenExtraFix.log` appears next to the `.asi`, for example
   `Installed: ratio 3.5556 (d3d9.ini), factor 2.6667`.

To uninstall, delete `WidescreenExtraFix.asi`. The widescreen fix keeps working on its own.

## Settings (`WidescreenExtraFix.ini`)

```ini
[WidescreenExtraFix]
AspectRatio = auto
```

| Value | Meaning |
|---|---|
| `auto` (default) | `width / height` from the widescreen fix's `d3d9.ini` (`[RESOLUTION]`), so both always agree. If that file is missing, the screen size. |
| `16:9`, `21:9`, `32:9`, any `width:height` (e.g. `3840:1080`) | Force that shape. |
| a number, e.g. `2.37` | Force that width / height ratio. |

At 4:3 or narrower nothing is patched.

## Building from source

On Arch / CachyOS:

```sh
sudo pacman -S mingw-w64-gcc python
make          # builds WidescreenExtraFix.asi
make dist     # dist/WidescreenExtraFix-1.0.zip: WidescreenExtraFix.asi, WidescreenExtraFix.ini, README.md, LICENSE
```

Any i686 MinGW-w64 toolchain works on other systems. The whole add-on is `src/widescreenextrafix.c`; the patch code
(two small x86 routines) is inline in the same file.

## How it works (short version)

The widescreen fix widens the world camera and keeps the HUD in a 4:3 space. Two places still mix the two:
- The "fly to the counter" effect computes the collected stud's start point and size with the world camera, then
  draws it in the HUD space. The add-on scales the start x and the start size by K = ratio / (4/3) where they are
  computed (`0x47E3ED`).
- The Dexter's Diner counter places its coins from the measured width of the digits, which is measured in fractions
  of the real screen width. The two reads of that width (`0x47F1DE`, `0x47F255`) are scaled by K.

The game's code is encrypted on disk (SecuROM) and decrypted at start, so the add-on waits until the expected
original bytes appear at every patched address, and does nothing if they never match. Details in
[docs/RESEARCH.md](docs/RESEARCH.md).

## Related

The same engine fixes, made the same way, for the other games of the series:
- LEGO Star Wars II: TrilogyTweaks (widescreen, including this flying-stud fix).
- LEGO Star Wars: The Complete Saga: StudGrab (stud pickup) and StutterFix (stutter).

## Credits

- The author of the "Lego Star Wars (2005) Fix" widescreen patch (PCGamingWiki community files). This add-on only
  builds on top of it and contains none of its code.
- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) by ThirteenAG.
- Tools: capstone, gdb, GNU binutils / MinGW-w64.

## License

GPL-3.0-only, see [LICENSE](LICENSE). LEGO, Star Wars and the game belong to their respective owners. This
repository contains no game files.
