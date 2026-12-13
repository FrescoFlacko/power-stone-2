# Modding

This tree rebuilds Power Stone 2's `1ST_READ.BIN` byte for byte, so a mod starts from source that reproduces the retail game. Change the C, rebuild, put the executable on a copy of your disc and play it. [ENGINE.md](ENGINE.md) explains where things live.

You need your own disc as a `.gdi` with its track files, and a working matching build. [README.md](README.md#quick-start) covers that: `make` must print `MATCH`. Never share the disc's files or a modified executable. Share your source changes.

## Choosing a build

| Build | Compiler | What can change | Output |
|---|---|---|---|
| [Matching tree](#matching-tree) | Hitachi SHC 5.1 | Any number of units, each within its address range | `build/out.bin` |
| [GCC port](#gcc-port) | `sh-elf-gcc` 16.2 + SH4ZAM | Any C unit, within its unit's address range | `build/dc/disc/` |

Every unit sits at its retail address, and the retained assembly calls into it there. Edits that keep the code the same size need no room: a constant, a comparison, a table value or a branch target. Code that grows needs room. The GCC port has the most room, because `gcc -Os` code is smaller than SHC's.

## Where the knobs are

| What | Where | Value |
|---|---|---|
| Starting health | [`player_block_copy.c`](src/game/actor/player_block_copy.c), and refilled between rounds by `round_present_fighters_refill_hp` in [`round_stage_flow_and_victory_states.c`](src/game/system/round_stage_flow_and_victory_states.c) | `1000.0f` at `+0x160` |
| Stones needed to change form | `pickup.count < 3` in [`actor_action_movement_and_pickup_states.c`](src/game/actor/actor_action_movement_and_pickup_states.c) | 3 |
| Power gauge cap | [`actor_held_item_throw_states.c`](src/game/actor/actor_held_item_throw_states.c) | `1000.0f` |
| How long a dropped item stays | [`item_ground_motion_states.c`](src/game/item/item_ground_motion_states.c) | 600 frames (blinks after 480; kind 54: 1,200) |
| Item kinds | `item_definitions` (`0x0C2738B8`), 52 bytes per kind ([`include/ps2_item.h`](include/ps2_item.h)) | |
| Stage props and hazards | [`src/game/stage/`](src/game/stage), one behaviour per unit. The stage controller's per-area timer table is `stage_area_round_times` | |
| Menu defaults restored at boot | `main_reset_menu_defaults` in [`system_main_startup_shutdown.c`](src/game/system/system_main_startup_shutdown.c) | `game_settings`, `game_save_data` |

Timers count frames: at 60 Hz, 60 frames are one second.

## Matching tree

To change several units, edit them in `src/` and build with:

```sh
DC_EXPECT_CHANGES=1 bash build.sh
```

`build.sh` then reports `DIFFERS` instead of failing, and `build/out.bin` is your game. Put it on a copy of your disc:

```sh
python3 tools/8-build/disc_patch.py "path/to/your disc.gdi" build/disc-mod 1ST_READ.BIN=build/out.bin
```

[`disc_patch.py`](tools/8-build/disc_patch.py) writes the new file sector by sector and recomputes each sector's EDC and ECC. Emulators ignore stale ECC, but GDEMU and real hardware may not. If the file grew, it moves into free sectors and only its directory entry changes. The original disc is only read.

Keep the unit's first line, its `/* @unit ... */` header, unchanged. Don't commit a mod to `src/`: the [contribution checks](CONTRIBUTING.md#checks) require `MATCH`.

### Relocation and pointers

`make shift` links the whole image at `+0x20` and `+0x40` and checks every word. A word must either move by exactly the shift or stay the same in all three links. `make shift-disc GDI=...` then builds a bootable `+0x20` disc in `build/disc-shifted/`. [docs/shift-relocatability.md](docs/shift-relocatability.md) records the proof.

Both commands check the unmodified tree: the `+0x00` link must equal `1ST_READ.BIN`, so they refuse a modded build. They are what make layout changes safe. Keep your mod relocatable:

- Refer to code and image data by symbol, never by number. A numeric address inside the image (`0x0C010000` up to `0x0C304399`) stops being correct when anything moves. [`tools/8-build/shift_verify.py`](tools/8-build/shift_verify.py) lists every in-image word that doesn't move in `build/shift/fixed.txt`.
- [`tools/8-build/shift_kept.txt`](tools/8-build/shift_kept.txt) lists the audited exceptions: words that look like pointers but aren't. Add one only with the reason.
- RAM beyond the image (BSS, the banks at `0x0C900000` and up) may stay numeric. [ENGINE.md](ENGINE.md#memory-map) has the map.
- The shifted image must end before BSS at `0x0C304400`. At `+0x20` there are 71 bytes to spare.

## GCC port

[`dc/Makefile`](dc/Makefile) builds the same game with free tools only: `sh-elf-gcc` 16.2.0, binutils 2.47 and SH4ZAM. No Hitachi tool runs. [docs/dc-gcc-port.md](docs/dc-gcc-port.md) describes it.

```sh
make -f dc/Makefile toolchain                                   # once: the pinned toolchain (dc/SHA256SUMS)
make -f dc/Makefile -j$(nproc) dc-bin                           # build/dc/1ST_READ.BIN
make -f dc/Makefile -j$(nproc) dc-disc GDI="path/to/your disc.gdi"   # build/dc/disc/
make -f dc/Makefile check                                       # translator check
```

The build compiles every C unit in `src/game` and `src/sdk` with gcc and translates the retained assembly to GAS at its retail addresses. Then it packs gcc's sections into the units' address ranges. Only the words that point to C function entries are relocated. The image has the retail size.

The port keeps the ABI and FPU mode the C was verified under: `-mrenesas -mnomacsave -m4-single-only`, no strict aliasing and wrapping signed arithmetic. Two things to keep in mind when you write new C for it:

- **Division by zero.** SHC's runtime gives `x / 0 == 0` and `x % 0 == 0`. The port forwards division to SHC's helpers and rewrites `%` to keep that.
- **Polling loops.** gcc may hoist a global out of a loop that waits for an interrupt to change it. `tools/dc_gcc_prepare.py` rewrites the polls it finds into `volatile` reads. In new code, declare such a variable `volatile`.

## Testing in Flycast

Boot the disc image you built in Flycast (v2.7 is the version this tree was checked with) and compare against the original disc: anything you didn't change should behave the same. Test save changes with a VMU image you can lose.

A Flycast run doesn't stand in for hardware. If you claim something about the console, test it on one and say which.
