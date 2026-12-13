# Contributing

Contributions are welcome. Nearly every function in the game already has C that rebuilds its original bytes, but plenty of that C still needs to be understood.

These are all worth sending:

- a better name, or a comment that explains what the game does
- a struct field typed in `include/ps2_*.h` in place of a raw offset
- a clearer C spelling of a function that still matches
- an improvement to the tools or to either build

Not sure about something? Open an issue, or a draft pull request with what you have. [README.md](README.md#quick-start) gets you to a first build, [ENGINE.md](ENGINE.md) explains the code and [MODDING.md](MODDING.md) covers changing the game.

## The tree

| Path | What |
|---|---|
| [`src/game/`](src/game) | The game, by subsystem: `actor`, `effect`, `item`, `menu`, `net`, `render`, `sound`, `stage`, `system`, `vmu` |
| [`src/sdk/`](src/sdk) | The libraries it links: Shinobi, Kamui2, CRI ADX, the modem stack, the SHC runtime |
| [`include/`](include) | Shared types (`ps2_*.h`); `ps2_globals.h` and `ps2_protos.h` |
| [`functions.txt`](functions.txt), [`symbols.txt`](symbols.txt) | Every function's address, size and name; addresses the C uses that no file defines |
| `asm/`, `objects.txt` | Generated from your disc by `make setup`; never committed |
| [`tools/`](tools/README.md) | The scripts the builds run |
| [`dc/`](dc) | The `sh-elf-gcc` + SH4ZAM Dreamcast build ([MODDING.md](MODDING.md#gcc-port)) |
| [`pc/`](pc) | Portable C for SH-4-only helpers (`TARGET_PC` builds) |

## Sending a change

Send pull requests against `main`. Keep one change per commit, with a subject that says what changes. In the pull request, say what changed, which [checks](#checks) you ran and what's still uncertain.

Contributions are under the repository's [MIT license](LICENSE). Never commit the disc's files, or anything extracted or built from them: `1ST_READ.BIN`, `asm/`, `objects.txt`, `build/` and `.env` are git-ignored for that reason.

## Checks

Run the checks in every row that applies. All of them need the disc.

| What changed | Run | Must show |
|---|---|---|
| Anything | `bash build.sh` | `MATCH: build/out.bin is byte-identical to 1ST_READ.BIN` |
| Anything in `src/`, `functions.txt` or the unit headers | `make progress` | The README table changes only as you expect |
| Pointers, data tables, `symbols.txt`, retained assembly | `make shift` | base `+0x00` `MATCH`, no bad deltas, no unkept fixed words |
| An extern in `src/game`, or a type in `include/ps2_*.h` | `python3 tools/gen_globals_header.py --check` and `python3 tools/gen_pc_protos.py --check` | Both exit 0 (rerun the tool without `--check` to regenerate) |
| `dc/`, or C the GCC port compiles | `make -f dc/Makefile check` and `make -f dc/Makefile dc-bin` | Both succeed |

### Matching rules

- **Bytes.** `build.sh` compiles every `@unit` file with SHC, lays it out at its original address (`tools/1-2-baseline/fill.py`) and links the image. Only `MATCH` merges.
- **No warnings.** SHC must compile a unit with no diagnostics. The build treats any SHC error or warning as a failure.
- **Recipe.** A unit's first line is its header, `/* @unit <start>-<end> [options] */`. Use only the established options: `@fill`, `@poolalign`, `@data`, `-align16` and `-extra=a=400`. The global compiler flags in `build.sh` don't change.
- **Honest source.** No inline assembly except `#pragma inline_asm` helpers for instructions SHC can't emit (FPU bank and matrix instructions). No numeric address that points into the image: refer to code and image data by symbol, so the C survives `make shift` and the GCC port.

## Writing for this tree

All of `src/` is C89 for SHC 5.x: declarations before statements and `/* */` comments. Byte fields keep the signedness the code reads them with, because `exts.b` and `extu.b` are different instructions. When code needs a PC-only form, put it under `#ifdef TARGET_PC` and keep the matching spelling in the other branch.

[`.clang-format`](.clang-format) and [`.editorconfig`](.editorconfig) give the formatting for `src/game` and `include/ps2_*.h`: 4-space indents, 100 columns and Linux braces. clang-format never sorts includes: SHC lays out BSS in the order names are first declared, so moving an include can move bytes. Keep `#pragma inline_asm` bodies between `/* clang-format off */` and `/* clang-format on */`. Run `bash build.sh` after formatting: layout alone shouldn't change the bytes, but a reordered declaration can.

A comment says what the code can't. Explain a reason, a unit or a hardware detail rather than narrating the statements, and don't assign intent the bytes don't show.

### Names

- Keep `FUN_<address>` until the code's uses establish a role.
- A name is `lower_snake_case`, subsystem first, two to six words and at most 48 characters.
- A rename changes `functions.txt` (or `symbols.txt` for a global) and every use in `src/` and `include/`; the build must still `MATCH`.
- Names from SDK signatures keep their SDK spelling.

## What passing means

- `MATCH` shows that the matching build is the retail executable. It says nothing about the GCC port or the portable `TARGET_PC` code.
- `make shift` checks every word of three links, but only the matching tree. A runtime claim needs an emulator run, and a hardware claim needs a console.
