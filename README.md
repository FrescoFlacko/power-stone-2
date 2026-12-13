# Power Stone 2 (USA) — Dreamcast decompilation

A complete, **byte-matching C decompilation** of the Sega Dreamcast game **Power Stone 2** (Capcom, 2000,
USA release T1211N). The C, compiled with the game's original Hitachi SHC compiler, rebuilds the game's
`1ST_READ.BIN` **byte for byte**.

<!-- accounting -->
| | Binaries | Code bytes | C | Assembly |
|---|---:|---:|---:|---:|
| Main executable | 1 | 1,985,110 | 96.7% | 3.3% |

| | Count | Bytes | Share |
|---|---:|---:|---:|
| Functions compiled from C | 10,145 of 10,339 | 1,827,284 | 96.71% of function bytes |
| Functions kept as assembly | 194 of 10,339 | 62,018 | 3.28% of function bytes |
| Executable built from the C units | 1,579 units | 1,930,412 | 62.32% of the file |
| Executable read from your disc | | 1,167,085 | 37.67% of the file |

Every byte of `1ST_READ.BIN`, by the build input that supplies it:

| Source | Bytes | Share |
|---|---:|---:|
| Compiled from C: function code | 1,825,612 | 58.93% |
| C units: `#pragma inline_asm` lines (37 units) | 1,668 | 0.05% |
| C units: instructions patched after compiling | 4 | 0.00% |
| C units: literal pools, alignment and fill between functions | 95,808 | 3.09% |
| C units: constant data | 7,320 | 0.23% |
| From your disc: the 194 functions with no C | 62,018 | 2.00% |
| From your disc: data | 1,105,067 | 35.67% |
| **`1ST_READ.BIN`** | **3,097,497** | |
<!-- /accounting -->

The build rebuilds the whole file and compares it with your disc's. Every function that has a C form is
compiled from C; the functions kept as assembly use instructions or register conventions SHC has no C for, or
were hand-written. The data (tables, textures, the sound driver, modem firmware) and those functions are not
source in this repository: `setup.sh` reads them from your disc as raw words. [Verify it
yourself](#verify-it-yourself) explains how each number is counted and how to check it.

`make shift` also relinks the image at `+0x20` and `+0x40` and checks every pointer word, and
`make -f dc/Makefile dc-disc` builds the same C with `sh-elf-gcc` 16.2.0 and SH4ZAM, with no Hitachi tools.

**This repository contains no game code, data or SDK files.** You supply your own disc; `setup.sh`
generates everything game-derived on your machine, and `.gitignore` keeps it out of git. See
[LICENSE](LICENSE).

| | |
|:---:|:---:|
| ![Main menu](docs/images/runtime/A1_02_main_menu.png) | ![1-ON-1 battle](docs/images/runtime/A1_05_battle_1on1_late.png) |
| Main menu | 1-ON-1 battle |
| ![4-player ARCADE battle](docs/images/runtime/A2_05_battle_arcade4p_late.png) | ![Auto load OK after a VMU save](docs/images/runtime/B2_shifted_reboot_auto_load_ok.png) |
| 4-player ARCADE battle | Next boot: the VMU save auto-loads |

The screenshots are the relocated (`+0x20`) build running in Flycast v2.7.

## Quick start

You need:

- your own copy of the disc as a `.gdi` with its track files;
- Python 3.10 or later (standard library only);
- Hitachi's SHC 5.1 Release 08 toolchain: `shc`, `asmsh`, `lnk` and `elf2bin` (`SDK_PATH`, any folder layout:
  the tools are found by name). A Katana SDK R9 has it;
- the five other SHC releases that 64 SDK units were built with. The build looks for each at
  `$DC_SDK_ROOT/shc-v<release>-dl/bin/shc.exe` (`DC_SDK_ROOT` defaults to `~/sdk`) with its compiler
  phases beside it, for `<release>` = `5.0r26`, `5.0r28`, `5.1r01`, `5.1r11` and `5.1r13`, and refuses one
  whose SHA-256 differs from the pin in [tools/1-2-baseline/units.py](tools/1-2-baseline/units.py);
- [`wibo`](https://github.com/decompals/wibo) 1.1.0 (Linux x86_64; the release binary is pinned by SHA-256
  in [tools/tools-image/Dockerfile](tools/tools-image/Dockerfile)), on `PATH`. Docker can stand in for it
  in `make` only: `make shift` runs `wibo` directly.

All six compilers are published as `shc-v<release>.tar.gz` in the
[decompme/compilers](https://github.com/decompme/compilers/releases/tag/compilers) release, and the build
matches with those copies alone:

```sh
mkdir -p ~/sdk && cd ~/sdk
for v in 5.0r26 5.0r28 5.1r01 5.1r08 5.1r11 5.1r13; do
  mkdir -p shc-v$v-dl
  curl -fsSL https://github.com/decompme/compilers/releases/download/compilers/shc-v$v.tar.gz | tar -xz -C shc-v$v-dl
done                                              # then: SDK_PATH="$HOME/sdk/shc-v5.1r08-dl"
```

```sh
make setup GDI="path/to/your disc.gdi"            # extract and verify 1ST_READ.BIN, generate asm/
echo 'SDK_PATH="/path/to/katana-sdk"' > .env      # once: where your SDK is (not committed)
export DC_LOCAL=1                                 # wibo from PATH instead of Docker (Linux x86_64)
make                                              # build: must end with MATCH
```

`make` (which runs `build.sh`) ends with `MATCH: build/out.bin is byte-identical to 1ST_READ.BIN`. The
first build compiles and assembles everything (about 8 minutes on 24 threads), later builds only what
changed. Without `DC_LOCAL=1`, `make` runs the tools in Docker instead and builds its own small tools
image the first time (Docker must be running; the container runs as root, so on Linux `build/` ends up
owned by root). Keep the checkout and `SDK_PATH` short: SHC 5.0 fails on long paths with
`3307 Compiler version mismatch`.

### Verify it yourself

```sh
make                 # ends with MATCH only if build/out.bin is byte-identical to your disc's 1ST_READ.BIN
make progress        # the accounting above, recomputed from what the build just linked
make check           # fails unless the table in this README is exactly that accounting
```

`setup.sh` accepts only the release whose `1ST_READ.BIN` has the SHA-1 under [Supported version](#supported-version),
so `MATCH` means the build output is that file.

[`tools/accounting.py`](tools/accounting.py) then assigns every byte of the file to the build input that supplied
it. It reads the link's own input list, and stops unless each input is either a C unit compiled from `src/` or a
piece of `asm/`, and unless their address ranges cover the file exactly once. The rows therefore add up to the
file's size. Its counting rules:

- **Compiled from C** is function code inside a C unit's address range, by the sizes in `functions.txt`. The C
  units are compiled from `src/` and `include/` alone: that step reads neither `asm/` nor `1ST_READ.BIN`.
- **`#pragma inline_asm` lines** are assembly written inside C sources, for instructions SHC cannot emit. They
  are counted per expansion from the compiler's assembly output and are not counted as C.
- **Patched instructions** are the two instructions one unit's `.patches` file rewrites after compiling.
- **From your disc** is everything in `asm/`: raw words that `setup.sh` copies from your executable. The 194
  functions among them are listed by `python3 tools/accounting.py --asm`.
- Shares are rounded down.

What this does not show: that the C behaves like the original on every input (a byte-identical build makes that
moot for the matching build, but not for the gcc build), or that a function kept as assembly could not be
written in C.

### Relocation check

```sh
make shift                                        # relink at +0x20 and +0x40 and check every word
make shift-disc GDI="path/to/your disc.gdi"       # a bootable +0x20-shifted disc image (build/disc-shifted/)
```

Run these in the same shell as the build. [docs/shift-relocatability.md](docs/shift-relocatability.md)
describes what the check proves.

### Modern Dreamcast build (`sh-elf-gcc` + SH4ZAM)

For modding and homebrew without the Hitachi compiler, build a bootable Dreamcast `.gdi` with
`sh-elf-gcc` 16.2.0, binutils 2.47 and [SH4ZAM](https://github.com/gyrovorbis/sh4zam):

```sh
make -f dc/Makefile toolchain                       # once: fetch (SHA-256 verified) and build the toolchain
make -f dc/Makefile -j$(nproc) dc-disc GDI="path/to/your disc.gdi"
```

See [docs/dc-gcc-port.md](docs/dc-gcc-port.md) for how it works and [MODDING.md](MODDING.md) for a worked
example of changing gameplay C and rebuilding a playable disc image.

## Supported version

| | |
|---|---|
| Release | POWER STONE 2 USA, T1211N, V1.000, 2000-04-28, region U (USA) |
| `1ST_READ.BIN` | 3,097,497 bytes, SHA-1 `5279581723942c1548c343cc78a7b8e4258ebbca` |
| Linked at | `0x0C010000` |
| SDK era | Shinobi 1.62 (Aug 1999), kamui2 16,3,2,0, CRI ADX 5.66 / SJ 5.50, NAOMI LIBRARY 0.9, Network/modem libraries (Feb 2000); built with Katana SDK R9 (SHC 5.1 Release 08) |

Other releases are different builds: `setup.sh` refuses them rather than produce a broken split.

## How it works

`functions.txt` lists every function (address, size, name) and is the source of truth for boundaries;
`setup.sh` splits the executable into one assembly file per function under `asm/`. A C file whose first
line is

```c
/* @unit <start>-<end> [@data <dstart>-<dend>] [@fill ...] [@poolalign N] [@shc <release>] [shc options] */
```

replaces every assembly file in that address range: `build.sh` compiles it with SHC, lays it out exactly like
the original (`tools/1-2-baseline/fill.py`), assembles and links it in place, and the result must still
`MATCH`. A unit is one original source file: its functions share literal pools, so all of it has to match.

## What is here

| Path | What |
|---|---|
| [src/](src/) | The C: `src/game/` (the game, by subsystem), `src/sdk/` (the bundled Sega and middleware libraries), `src/ref/` (reference C for routines that stay assembly; not built) |
| [include/](include/) | Shared headers: `ps2_*.h` types, `ps2_globals.h`, `ps2_protos.h` and `ps2_sh4_compat.h` (the last two for non-SHC builds) |
| [dc/](dc/) | The `sh-elf-gcc` + SH4ZAM Dreamcast build |
| [pc/](pc/) | Portable C for SH-4-only helpers (`TARGET_PC` builds) |
| [ENGINE.md](ENGINE.md), [MODDING.md](MODDING.md), [CONTRIBUTING.md](CONTRIBUTING.md) | How the engine works, how to change the game, how to contribute |
| [functions.txt](functions.txt) | Every function: address, size, name. `asm/` is generated from it |
| [symbols.txt](symbols.txt) | Addresses the C uses that no file defines (RAM, data inside assembly) |
| [sdk.txt](sdk.txt), [BASE](BASE) | Which code belongs to the bundled SDK; the link address |
| [models.txt](models.txt), [model-map/](model-map/) | What is known about the game's 3D models and the map built from it (addresses and names only, no game bytes) |
| [Makefile](Makefile), [build.sh](build.sh), [setup.sh](setup.sh), [disc.sh](disc.sh), [textures.sh](textures.sh) | Build commands, the matching build, setup from your disc, disc images, a texture overview |
| [tools/](tools/README.md) | The scripts those commands run, and the accounting ([tools/accounting.py](tools/accounting.py)) |

**Local only (git-ignored):** `1ST_READ.BIN`, `asm/`, `objects.txt` (your executable and the assembly
generated from it), `text-map/` and `text-dump/` (the game's text), `build/` (build output), `.env` (your
SDK path).

## Model map

`setup.sh` also builds `model-map/game.dcgs` (with `tools/3-assets/model_map.py`): every model it recognises
in the disc files, the table in the executable that holds it, the texture lists, every sound it recognises
(CRI ADX and AHX streams, and the sound banks), and, where a skeleton is known, characters assembled from
their parts. It is plain tab-separated text and it is **committed**: it holds addresses, offsets, sizes and
names only, no game bytes or text. `models.txt` holds what is known about the models, one rule per line (the
syntax is in the header of `tools/3-assets/model_map.py`).

You can browse the game's models, animations, textures, sounds and text in
[Shuriken Explorer](https://consolesplayingconsoles.github.io/dc-shuriken-explorer/).

## Credits and acknowledgements

- **[reshaped](https://github.com/reshaped)** — [sonic-adventure](https://github.com/reshaped/sonic-adventure)
  and [sonic-adventure-2](https://github.com/reshaped/sonic-adventure-2): direct inspiration and reference for
  the `src/` layout, `@patch` convention, `.clang-format` style, byte accounting table, developer docs
  (`ENGINE.md` / `MODDING.md` / `CONTRIBUTING.md`), SHC matching patterns, and the `sh-elf-gcc` + SH4ZAM
  Dreamcast build.
- **[consolesplayingconsoles](https://github.com/consolesplayingconsoles)** (Francesc Montserrat) —
  [dc-decomp-kickoff](https://github.com/consolesplayingconsoles/dc-decomp-kickoff) v1.0+7692390, which
  bootstrapped this repository, its baseline splitting, SH-4 equivalence harness, asset maps and build
  pipeline, plus [Shuriken Explorer](https://consolesplayingconsoles.github.io/dc-shuriken-explorer/) for
  browsing the game's assets and code.
- **[decompals](https://github.com/decompals)** — [wibo](https://github.com/decompals/wibo), which runs
  Hitachi's Windows SHC toolchain natively on Linux and makes the matching build possible.
- **[decomp.me](https://decomp.me)** — [decompme/compilers](https://github.com/decompme/compilers), which
  maintains the compiler archive hosting the six Hitachi SHC releases (`5.0r26` through `5.1r13`) used by
  this build.
- **Falco Girgis and contributors** — [SH4ZAM](https://github.com/gyrovorbis/sh4zam), supplying the SH-4
  SIMD/matrix/math routines used by the modern `sh-elf-gcc` Dreamcast build (`dc/`).
- **[Flycast](https://github.com/flyinghead/flycast)** (flyinghead and contributors) — Dreamcast emulator
  used to test and verify both the `+0x20`-relocated matching build and the modern GCC + SH4ZAM build.
- **[GNU GCC](https://gcc.gnu.org/)** and **[GNU Binutils](https://www.gnu.org/software/binutils/)** — the
  open-source `sh-elf` cross-toolchain powering `make -f dc/Makefile dc-disc`.
- **[Ghidra](https://github.com/NationalSecurityAgency/ghidra)** (NSA) — used for initial binary analysis
  and symbol recovery.

## License

The decompiled C, headers, tools and documentation are released under the [MIT License](LICENSE).

## Third-party sources and legal

The build needs Hitachi's SHC compilers and tools, which are not part of this repository. The sources of
such material named here (the `decompme/compilers` release linked above, or a Katana SDK)
are named solely as examples of where the material required can be found. We have no affiliation with, and
make no representation regarding, those sources, their contents, or their licensing. You are
solely responsible for determining whether you are entitled to obtain and use any such material.

This repository contains no copyrighted game assets, ROMs, disc images, binaries or Sega/Hitachi SDK files;
you must supply your own legally obtained USA copy of Power Stone 2. Power Stone 2 and its publisher's
trademarks belong to their owners. This project is not affiliated with or endorsed by them.
