# Relocatability (`make shift`)

Power Stone 2 USA (`1ST_READ.BIN`, `3,097,497 B`, base `0x0C010000`) passes the static
SA2-style dual-shift relocatability check (`make shift`), and a **`+0x20`-shifted** bootable disc image
runs in **Flycast v2.7**.

Scope: both are a **uniform shift** of the matching link: every function and table moves by the same
amount and keeps its distance to every other. A non-uniform relink of the SHC objects, where functions
move relative to each other, is **unproven**: no tool here attempts it.

## 1. Static Dual-Shift Proof (`make shift`)

```sh
make shift
```

Runs two reproducible, disc-independent tools:
1. `tools/8-build/symbolize_asm_ptrs.py` — reads the active retained `asm/*.src` pieces,
   skips every audited non-pointer range in `tools/8-build/shift_kept.txt`, rewrites all
   **12,385** genuine in-image 32-bit pointers (function tables, string tables, struct
   tables, Katana `.INIT`/`.FINI` tables, and retained SH-4 literal pools) to relocatable
   `.DATA.L` expressions, and assembles the 59 modified pieces into `build/shift/obj/`.
2. `tools/8-build/shift_verify.py --strict` — links all **2,029** objects three times:
   - **`base (+0x00)`**: byte-identical `MATCH` against `1ST_READ.BIN` (`3,097,497` bytes)
   - **`shift1 (+0x20)`**: `start P(0C010020)` + all in-image `define`s shifted `+0x20`
   - **`shift2 (+0x40)`**: `start P(0C010040)` + all in-image `define`s shifted `+0x40`

### Verified Result
- **Length invariant:** `3,097,497` bytes at `+0x00`, `+0x20`, and `+0x40`
- **4-byte aligned words:** `774,374` total
  - **Cleanly shifted by `(+0x20, +0x40)`:** **`41,691`** (`29,306` from matching C units & relocatable in-image `@bss`, `12,385` from symbolized retained `asm/` tables & pools)
  - **Fixed non-image words:** `732,236`
  - **Bad deltas:** **`0`**
  - **Fixed in-image words:** `447` — **`447` kept, `0` unkept, `0` stale kept rows** against `tools/8-build/shift_kept.txt` (87 SH-4 instruction/switch-table pairs in `C_CODE`, 4 in `ASM_F`, embedded non-SH-4 VMU minigame images A/B/C, AICA ARM7 sound driver, Conexant R6793 modem DSP firmware, and verified byte LUTs/RGB565 textures).
- **Zero hardcoded in-image hex addresses** remain across all `1,579` matching `@unit` C files.

## 2. Bootable `+0x20`-Shifted Disc (`make shift-disc`)

```sh
make shift-disc GDI="/path/to/Power Stone 2 (USA).gdi"
```

Runs `tools/8-build/build_shifted_boot.py`:
- Keeps the 128-byte Dreamcast boot stub (`0c010000_blob_0c010000.obj`) anchored at `0x0C010000` with its symbolized jump target `_sbinit_program_start` relocated to **`0x0C2AE920`** (`0x0C2AE900 + 0x20`).
- Inserts a 32-byte (`+0x20`) NOP pad at `0x0C010080`, shifting **all 10,339 functions (100% of game + SDK) and all data tables** from `0x0C010080..0x0C304399` to `0x0C0100A0..0x0C3043B9` (71 bytes safely below BSS start `0x0C304400`).
- Cross-checks the entire shifted body byte-for-byte against `build/shift/shift1.bin` (only the 3 boot-block Lib-Handle pointers at `0x0C2FE504..0x0C2FE50C` remain anchored to `0x0C010000`/`0x0C010060`).
- Patches `1ST_READ.BIN` (`3,097,529` bytes) into `build/disc-shifted/` via `tools/8-build/disc_patch.py` with recomputed ECMA-130 EDC and P/Q Reed-Solomon ECC parity.

## 3. Flycast v2.7 runtime check

The `+0x20`-shifted disc was booted in Flycast v2.7 (HLE BIOS) and played through the title, the menus,
1-ON-1 and 4-player ARCADE battles, and a VMU save that auto-loaded on the next boot. Its frames matched a
control run of the retail disc with the same inputs. That is an emulator run; it does not stand in for
hardware.
