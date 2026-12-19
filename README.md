# lsw-tweaks

> **Made with AI.** All the technical work in this repository was done by Claude, Anthropic's AI assistant: the
> reverse engineering, the code and the documentation. We worked on the live game together: I tested every step and
> decided how it had to turn out, and the result is what I was after. I did not review the code in detail; I am a
> programmer, but not a specialist in low-level/x86 or game modding. That is why I left everything needed to check,
> rebuild or improve the work here, in case someone with that experience wants to review it or take it further. See
> [docs/RESEARCH.md](docs/RESEARCH.md).

**English** · [Español](README.es.md)

**lsw-tweaks** is an add-on for the widescreen patch of **LEGO Star Wars: The Video Game** (2005, PC). It fixes two
small things that patch leaves wrong on very wide screens. It is not a widescreen fix by itself.

## Requirement: install the widescreen fix first

lsw-tweaks needs the **"Lego Star Wars (2005) Fix"** widescreen patch, installed and working:

**https://community.pcgamingwiki.com/files/file/4005-lego-star-wars-2005-fix/**

That patch (its `d3d9.ini` calls it "Chip's wrapper") is a `d3d9.dll` and a `d3d9.ini` that go in the game folder.
It needs the game updated to **1.0.0.2** and sets the resolution, aspect ratio, HUD and frame-rate cap. Follow its
own instructions first. lsw-tweaks does not replace any of its files.

## What it fixes

### Wide screens

| Problem with the widescreen fix alone | With lsw-tweaks |
|---|---|
| A collected stud **jumps sideways** before it flies to the counter | It flies from where it was, at its size |
| In **Dexter's Diner** the stud counter's coins sit on top of the digits | Coin, digits, coin, spaced as in the original |

Tested at 3840x1080 (32:9). The counter next to the character portrait inside levels is already right with the
widescreen fix, so it is left alone.

## Coming later

- A **camera field-of-view (FOV)** setting. On very wide screens the game can feel zoomed in; the FOV setting
  pulls the camera back a little so you see more around you.

## Other versions

This mod is made for the game updated to 1.0.0.2, as the widescreen fix requires. If the mod does not recognise the
executable, it changes nothing and says so in the log. For any other version, the code is open: the addresses and how
each one was found are in [docs/RESEARCH.md](docs/RESEARCH.md), so it can be adapted, by hand or with the help of an
AI.

## Installation

There are no releases to download yet, so for now you have to build it from source (see
[Building from source](#building-from-source)). Ready-to-use releases are planned.

1. Install and set up the "Lego Star Wars (2005) Fix" (see above).
2. Get an ASI loader: [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), Win32 build,
   renamed to **`dinput8.dll`** (the game loads DirectInput 8, and `d3d9.dll` is already the widescreen fix).
3. Copy `dinput8.dll`, `WidescreenExtraFix.asi` and `WidescreenExtraFix.ini` into the game folder, next to
   `LegoStarwars.exe`, `d3d9.dll` and `d3d9.ini`. (For now the files of lsw-tweaks still use the name
   `WidescreenExtraFix`; they will be renamed in a later version.)
4. **Linux / Steam Deck (Proton, Lutris):** Wine only uses a native `dinput8.dll` if you tell it to. Add this
   environment variable (Lutris: game options, system options, environment variables):
   ```
   WINEDLLOVERRIDES=dinput8=n,b
   ```
5. Start the game. `WidescreenExtraFix.log` shows up next to the `.asi`, for example
   `Installed: ratio 3.5556 (d3d9.ini), factor 2.6667`.

To uninstall, delete `WidescreenExtraFix.asi`. The widescreen fix keeps working on its own.

## Settings (`WidescreenExtraFix.ini`)

```ini
[WidescreenExtraFix]
AspectRatio = auto
```

| Value | Meaning |
|---|---|
| `auto` (default) | `width / height` from the widescreen fix's `d3d9.ini` (`[RESOLUTION]`), so both always match. If that file is missing, the screen size. |
| `16:9`, `21:9`, `32:9`, any `width:height` (e.g. `3840:1080`) | Forces that shape. |
| a number, e.g. `2.37` | Forces that width / height ratio. |

At 4:3 or narrower nothing is patched.

## Building from source

On Arch / CachyOS:

```sh
sudo pacman -S mingw-w64-gcc python
make          # builds WidescreenExtraFix.asi
make dist     # dist/WidescreenExtraFix-1.0.zip: WidescreenExtraFix.asi, WidescreenExtraFix.ini, README.md, LICENSE
```

On other systems any i686 MinGW-w64 toolchain works. All of lsw-tweaks is in `src/widescreenextrafix.c`, and the patch
code (two small x86 routines) is inline in the same file.

## How it works (short version)

The widescreen fix widens the world camera and keeps the HUD in a 4:3 space. Two places still mix the two:
- The "fly to the counter" effect works out the start point and size of the collected stud with the world camera,
  then draws it in the HUD space. lsw-tweaks scales the start x and the start size by K = ratio / (4/3) where they
  are computed (`0x47E3ED`).
- The Dexter's Diner counter places its coins from the measured width of the digits, and that width is measured in
  fractions of the real screen width. The two reads of that width (`0x47F1DE`, `0x47F255`) are scaled by K.

The game's code is encrypted on disk (SecuROM) and decrypted at startup, so lsw-tweaks waits until the expected
original bytes show up at every patched address, and does nothing if they never match. Details in
[docs/RESEARCH.md](docs/RESEARCH.md).

## Related

The same kind of engine fixes, done the same way, for the other games of the series:
- LEGO Star Wars II: [trilogy-tweaks](https://github.com/MathiusSolis/trilogy-tweaks) (widescreen, including this
  flying-stud fix).
- LEGO Star Wars: The Complete Saga: [complete-tweaks](https://github.com/MathiusSolis/complete-tweaks) (stud pickup
  and stutter).
- LEGO Pirates of the Caribbean: [pirates-tweaks](https://github.com/MathiusSolis/pirates-tweaks).
- LEGO Indiana Jones: The Original Adventures: [indy-tweaks](https://github.com/MathiusSolis/indy-tweaks).
- LEGO Indiana Jones 2: The Adventure Continues: [indy-adventures-tweaks](https://github.com/MathiusSolis/indy-adventures-tweaks).
- LEGO Batman 2: DC Super Heroes: [lego-batman2-tweaks](https://github.com/MathiusSolis/lego-batman2-tweaks).
- The LEGO Movie Videogame: [lego-movie-tweaks](https://github.com/MathiusSolis/lego-movie-tweaks).
- LEGO Jurassic World: [lego-jurassic-world-tweaks](https://github.com/MathiusSolis/lego-jurassic-world-tweaks).
- LEGO Marvel's Avengers: [lego-marvel-avengers-tweaks](https://github.com/MathiusSolis/lego-marvel-avengers-tweaks).
- LEGO Marvel Super Heroes: [lego-marvel-super-heroes-tweaks](https://github.com/MathiusSolis/lego-marvel-super-heroes-tweaks).
- LEGO Harry Potter: Years 5-7: [lego-harry-potter-years-5-7-tweaks](https://github.com/MathiusSolis/lego-harry-potter-years-5-7-tweaks).
- LEGO Harry Potter Collection: [lego-harry-potter-collection-tweaks](https://github.com/MathiusSolis/lego-harry-potter-collection-tweaks).

## Credits

- The author of the "Lego Star Wars (2005) Fix" widescreen patch (PCGamingWiki community files). lsw-tweaks only
  builds on top of it and contains none of its code.
- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) by ThirteenAG.
- Tools: capstone, gdb, GNU binutils / MinGW-w64.

## License

GPL-3.0-only, see [LICENSE](LICENSE). LEGO, Star Wars and the game belong to their respective owners. This
repository contains no game files.
