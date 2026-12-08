# Reverse-engineering notes

Addresses are for **LEGO Star Wars: The Video Game** (2005), `LegoStarwars.exe` patched to **1.0.0.2**, image base
`0x400000`, as used with the "Lego Star Wars (2005) Fix" widescreen patch. There are no symbols; every meaning below
was inferred from code and live experiments. The work was done on Linux (Lutris, Proton) with the game running, and
every change was checked in-game by a human player.

## Starting point

The widescreen fix (Chip's `d3d9.dll` wrapper) logs `[Chip] [LSW] FULL patch applied: %dx%d ar=%.6f aspect(h/w)=%.6f
ui_v29=%.6f scaled=%u`: it patches the game's camera aspect and a UI scale in memory. With it, at 32:9:
- a collected stud jumped sideways before flying to the counter;
- in Dexter's Diner the stud counter's coins overlapped the digits.

Both problems also appeared in LEGO Star Wars II once its camera was widened (see trilogy-tweaks), and the same engine
code turned out to be in this game.

## Code is encrypted on disk

`.text` (`0x401000`, size `0x24A000`) differs on every page between the file and the running process: SecuROM
decrypts it at start. All code was read from the running game (`/proc/<pid>/mem`). The add-on waits for the original
bytes before patching.

## Flying studs

1. In LSW II the stud award creates the effect with flags `0x12D`. Searching the decrypted code for `push 0x12D`
   (`68 2D 01 00 00`) found three sites (`0x46019F`, `0x482B67`, `0x48373E`), all calling **`0x47DBB0`**, the effect
   creation function (LSW II `0x4B0EF0`).
2. In it: `imul esi, esi, 0x9C; add esi, 0x32CDB80` and counts of `0x40`: the effect table is **64 records × 0x9C at
   `0x32CDB80`** (LSW II: 128 × 0xA0). Start position copied to `+0x24` and `+0x3C`, as in LSW II.
3. The only `mov esi, table + 0x3C` (`be bc db 2c 03`) is at **`0x47E306`**: the start-point loop, the same code as
   LSW II's `0x4B1636`:
   - `call 0x4B3010` projects the world start into camera units at `+0x0C` from esi (record `+0x48`);
   - a second point (centre + camera right `[0x32F3AF8..B00]` × radius) is projected, and size =
     |x_centre − x_edge| × `[0x772A74]` → `+0x24` from esi (record `+0x60`);
   - `0x47E3ED: mov dword [esi+0x14], 1.0` (`c7 46 14 00 00 80 3f`) is reached on every path.
4. Fix: at `0x47E3ED`, scale start x and size by K, then the original instruction, back to `0x47E3F4` (y is not
   scaled: in LSW II that made the stud jump down).
5. K: tried live. K = ratio / (16/9) = 2.0 at 32:9 was too small (the stud still jumped); **K = ratio / (4/3)** = 2.667
   was right: the widescreen fix keeps the HUD in a 4:3 space.

## Dexter's Diner stud counter

In LSW II the coins are placed at −(width × 0.5) − gap and gap + width × 0.5, from the measured text width that the
text draw stores. The same instruction pattern was searched in LSW1 with wildcards for the addresses:

```
left:  fld [W]; fmul [0.5]; fchs; fld [gap]          d9 05 ?? ?? ?? ?? d8 0d ?? ?? ?? ?? d9 e0 d9 05
right: fld [gap]; fmul [esp+x]; fld [W]; fmul [0.5]; faddp
```

One match each: **`0x47F1DE`** and **`0x47F255`**, both `fld dword [0x33883AC]` (`d9 05 ac 83 38 03`), half at
`0x64B3A4`, gap at `0x772ADC`. Fix: each read becomes `call WidthStub; nop`, `WidthStub` = `fld [0x33883AC];
fmul [K]; ret`, with the same K.

## Patch layout (in `src/widescreenextrafix.c`)

| Address | Original | Patch |
|---|---|---|
| `0x47E3ED` | `c7 46 14 00 00 80 3f` | `jmp StudStub` + 2 nop: `+0x0C`, `+0x24` from esi ×= K, original mov, `jmp 0x47E3F4` |
| `0x47F1DE` | `d9 05 ac 83 38 03` | `call WidthStub` + nop |
| `0x47F255` | `d9 05 ac 83 38 03` | `call WidthStub` + nop |

K = ratio / (4/3); ratio from `AspectRatio` in the INI, or `auto` = `[RESOLUTION] width / height` of the widescreen
fix's `d3d9.ini`. During live tests the routines were in the zero-filled end of `.text` (`0x64A800`, `0x64A880`,
K at `0x64A8F0`); in the add-on they are inside the DLL. Note: `.text` is read-only at run time; code placed there
must never write to it.

## Tools

| File | Purpose |
|---|---|
| `tools/research/stud_flight_live.py PID apply K \| k K \| revert \| status` | Flying-stud fix, live. |
| `tools/research/textwidth_live.py PID apply \| revert \| status` | Counter coin spacing fix, live (uses the K of the tool above). |

Never commit game executables or dumps.
