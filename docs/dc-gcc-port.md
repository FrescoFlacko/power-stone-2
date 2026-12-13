# Modern Dreamcast build: sh-elf-gcc 16.2.0 + binutils 2.47 + SH4ZAM (`make -f dc/Makefile`)

Power Stone 2 (USA) rebuilt for the **real Dreamcast** from the decompiled C with open-source tools only:
`sh-elf-gcc 16.2.0`, `binutils 2.47` and [SH4ZAM](https://github.com/gyrovorbis/sh4zam). No Hitachi SHC, asmsh,
lnk, elf2bin or wibo runs anywhere in it. The output is a bootable `1ST_READ.BIN` and a copy of your disc with it,
so you can change the C and play the result on hardware or in an emulator. This is the counterpart of the matching
build (`bash build.sh`, which stays byte-identical to the retail disc).

```sh
make -f dc/Makefile -j$(nproc) dc-bin       # build/dc/1ST_READ.BIN            (~30 s from clean on 24 threads)
make -f dc/Makefile -j$(nproc) dc-disc GDI="path/to/your disc.gdi"   # build/dc/disc/*.gdi (your disc, with the gcc executable)
make -f dc/Makefile check                   # asm translation check
make -f dc/Makefile toolchain               # fetch (SHA-256 checked) and build the exact gcc/binutils/SH4ZAM
make -f dc/Makefile clean
```

Needs `1ST_READ.BIN` at the repository root (`make setup GDI=...`: the retained asm pieces' layout and their
byte-for-byte check come from it) and your GDI for `dc-disc` (`GDI=...`, required). Nothing from the disc goes into git; everything is written
under `build/dc/`. `src/`, `asm/`, `Makefile` and `build.sh` are only read: `bash build.sh` still prints
`MATCH: build/out.bin is byte-identical to 1ST_READ.BIN`.

## 1. Toolchain

| Piece | Version | Where |
|---|---|---|
| gcc | 16.2.0, `--target=sh-elf --enable-languages=c --with-newlib --without-headers --with-endian=little --with-cpu=m4-single-only --disable-multilib --enable-lto` | `SH_ELF`, else `~/dc-tools/sh-elf` if it exists, else `tools/sh-elf` (what `make -f dc/Makefile toolchain` builds) |
| binutils | 2.47 | same prefix |
| SH4ZAM | commit `ff395477628e89bb403db16b17c4759cf4f788ac` | `SH4ZAM`, else `~/dc-tools/sh4zam` if it exists, else `tools/sh4zam` |

`check-toolchain` (run by `dc-bin`) refuses another gcc or binutils version or another SH4ZAM commit.
`make -f dc/Makefile toolchain` downloads `gcc-16.2.0.tar.xz`, `binutils-2.47.tar.xz` and the SH4ZAM archive into
`build/dc-toolchain/`, checks them against `dc/SHA256SUMS` (`sha256sum -c`), builds binutils and gcc + libgcc
into `tools/sh-elf` with the configuration above, and unpacks SH4ZAM into `tools/sh4zam`. Both directories get a
`.gitignore` of `*`, so a local toolchain is never committed. The toolchain is freestanding (no newlib): the game
brings its own C library (`src/sdk/runtime`), and SH4ZAM's few libc headers come from `dc/include/`.

## 2. Architecture

```
src/**/*.c (1,579 units) --tools/dc_gcc_prepare.py--> build/dc/src/**/*.c --sh-elf-gcc--> build/dc/obj/src/**/*.o --.
dc/dc_runtime.c, dc/dc_sh4zam_glue.c + SH4ZAM ------------------------------------> build/dc/obj/dc, libsh4zam.a -|
asm/*.src (retained pieces) --tools/dc_asm2gas.py--> build/dc/asm/*.S --sh-elf-as--> build/dc/asm/*.o -------------|
                                                     build/dc/layout.json ----------------------------------------|
                                         tools/dc_gcc_link.py: pack + dc/dc.ld + sh-elf-ld + objcopy <-------------'
                                                  -> build/dc/1ST_READ.BIN (3,097,497 bytes, the retail size)
```

### 2.1 What stays where it is, and why

The retail executable is 3,097,497 bytes at `0x0C010000` (the P0 view of the `0x8C010000` IP.BIN loads it to; the
image's own pointers are `0x0C...`, so the gcc build links in the same view). The matching build has the C units
plus the asm that has no C form:

| Part | Pieces | Bytes | In the gcc build |
|---|---:|---:|---|
| C units (`src/game` 1,085 + `src/sdk` 494) | 1,579 | 1,930,412 (SHC code + constant data) | **compiled by sh-elf-gcc**, packed into these address ranges |
| retained pieces that start at a no-C-form function (renderer, FPU-bank matrix routines, Hitachi runtime, interrupt entry, ...). The functions themselves are 62,018 bytes; the rest is data that follows them in the same piece, such as the AICA ARM7 driver body and VMU minigame image fragments | 194 | 629,326 | assembled by `sh-elf-as` at its retail address |
| retained data (tables, textures, AICA ARM7 driver, VMU minigames, modem DSP firmware, boot stub) | 237 | 538,263 | assembled by `sh-elf-as` at its retail address |
| ROM bytes behind a C-unit symbol other code uses by address (`kmi_null_list`) | 1 | 96 | kept at its retail address |

The retained code is raw SH-4 words (`.DATA.W H'2FE6`) full of PC-relative branches and pool loads. That includes
300+ `BSR`s from one piece into another and hundreds of `MOV.L @(disp,PC)` into its own pools. Moving it would
mean disassembling and reassembling it all. Keeping every non-C piece at its retail address needs neither, and it
keeps every absolute address they hold correct. That covers the BSS (`0x0C304400`...), the heap and the stacks:
the gcc image ends exactly where the retail image ends, so nothing above it moves.

gcc's output then goes into the 205 address ranges the C units leave free ("holes", 1,925,908 bytes). Every
unit is compiled with `-ffunction-sections -fdata-sections`. `tools/dc_gcc_link.py` packs the 10,470 resulting
sections into the holes (largest first, first fit, each at its own alignment) and names every one explicitly in
the generated linker script. gcc output is smaller than SHC's in total, so it fits with room to spare:

| | SHC 5.x (retail) | sh-elf-gcc 16.2.0 `-Os` | |
|---|---:|---:|---|
| `src/game` units | 1,512,152 | 1,435,652 | -5.1 % |
| `src/sdk` units | 418,260 | 372,528 | -10.9 % |
| all C, as linked (incl. runtime, SH4ZAM glue, libgcc `__movmem_i4`, alignment) | 1,930,412 | 1,808,626 | -6.3 % |
| free in the holes | | 117,262 | |
| whole image | 3,097,497 | 3,097,497 | same size, same place |

### 2.2 Pointers between the fixed pieces and the gcc code

`tools/dc_asm2gas.py` scans every 32-bit word of every fixed piece for in-image values. This is the same scan as
`tools/8-build/symbolize_asm_ptrs.py`, with the audited non-pointers of `tools/8-build/shift_kept.txt`. A word
pointing to a C function's entry becomes a relocation, `.ualong _name[+0x80000000|+0xA0000000]` (2,181 words:
interrupt and callback tables, task tables, the boot stub's jump to `sbinit_program_start`). `.ualong` is needed
because a piece may start 2 bytes past a 4-byte boundary and GAS aligns a `.long` by its section offset. A word
pointing into another fixed piece keeps its value (39,000+ words).

Three exceptions are value-equal to a C function entry but are address **bounds**. They stay retail
(`BOUNDARY_WORDS`):

* `0x0C1A3D6C` and `0x0C1A3D70`, the Katana section table's end of the initialised-data section. It is
  `0x0C2AE900`, which is also where `sbinit_program_start` starts in the retail image. The first gcc image
  relocated them, so `sbinit_initialize_sections` copied initial data up to the function's *new* address and
  overwrote about 70 KB of RAM. Flycast stopped two seconds in with `Fatal: SH4 exception when blocked`
  (section 4 shows how it was found);
* `0x0C2FE510`, the root library descriptor's end of the boot stub's table area (`0x0C010080`, where
  `gdrom_debug_print_error_code` starts).

C code reaches the fixed pieces by name. Each piece exports its asmsh symbol (`.EXPORT _foo` → `.global _foo`),
and sh-elf-gcc prefixes C names with `_` exactly like SHC, so `foo` in C is `_foo` in both. Every other
`symbols.txt` global (BSS, hardware-adjacent tables) gets `PROVIDE(_name = address)` in `build/dc/symbols.ld`.
Two `symbols.txt` names sit on C function entries and become aliases: `PART_ERROR` → `ADXERR_CallErrFunc` and
`data_0c131798` → `effect_attached_model_pop_off_tick`. The C units' constant data that retained asm points into
(the sound-test name strings in `debug_sound_test_menu`, the PPP script table in `network_ppp_script`) keeps its
retail asm piece; gcc's copy is the unit's own.

**Entry stubs.** A control-flow walk of the retained code finds every PC-relative reference that leaves its piece.
Exactly 5 land in C: `_fmtout` and `_xtostr` (asm) `BSR` into `formatter_stream_write_bytes`,
`formatter_stream_file_error`, `buffer_clear_if_status_one`, `runtime_format_integer_digits` and
`decimal_apply_digit_carry`. A 12-16-byte stub at each retail entry forwards with every register intact:
`mov.l r0,@-r15; mov.l @(lit,pc),r0; jmp @r0; mov.l @r15+,r0; .long _f`. The literal is aligned from the retail
address; GAS cannot relocate a 12-bit `BRA` across objects. One `MOVA` that reaches past its piece is a base
pointer into the piece's own data and is audited (`PCREL_ALLOW`).

### 2.3 The asmsh → GAS translator (`tools/dc_asm2gas.py`)

`translate_line` handles:

* the directives `.CPU`, `.SECTION name, CODE|DATA, ALIGN=n`, `.EXPORT`/`.GLOBAL`, `.IMPORT`, `.DATA.L/.W/.B`,
  `.SDATA` (with `""` and `<H'xx>`), `.RES.B/W/L`, `.ALIGN`, `.EQU` and `.END`;
* the literals `H'`, `D'`, `B'` and `O'`/`Q'`, and `;` comments (outside strings);
* instructions as asmsh writes them (GAS takes the mnemonics and the `@-R15`, `@(disp,Rn)`, `XMTRX`, `FVn`
  operands as they are), except that the register move `FMOV.S FRm,FRn` becomes `FMOV`.

Code pieces become `"ax"` sections and data pieces `"aw"` sections (GAS pads executable sections to an even size).
Each piece goes in its own section `.dcfix.<addr>` at its retail address. **Check:** `make -f dc/Makefile check`
assembles every piece with `sh-elf-as`, links it at
its retail address with its imports defined there, and compares: **434/434 pieces are byte-identical to
`1ST_READ.BIN`** (1,171,589 bytes). After the real link, `dc_gcc_link.py` repeats the comparison on the final image.
Every fixed piece must match retail except its relocated pointer words, and each of those must hold its gcc
function's new address.

### 2.4 Compiling the C (`tools/dc_gcc_prepare.py`, `dc/dc_machine.h`)

Flags (`dc/Makefile`, `GAME_CFLAGS`):

```
-m4-single-only -ml -Os -mrenesas -mnomacsave -std=gnu89 -ffreestanding -fno-builtin -fno-strict-aliasing -fwrapv
-fno-delete-null-pointer-checks -ffp-contract=off -fno-tree-loop-distribute-patterns -ffunction-sections
-fdata-sections -fno-common -DTARGET_DC_GCC -DDREAMCAST -include dc/dc_machine.h -Iinclude -Isrc
```

* **ABI = SHC's.** gcc objects call, and are called by, retained SHC code, so the calling convention must be the
  Renesas one. `-mrenesas` makes every argument of a variadic call go on the stack (the retail
  `debug_text_printf` reads even its named `format` from `@(4,r15)`), the callee extend `char`/`short` arguments
  and the caller extend returned ones. `-mnomacsave` makes MACH/MACL call-clobbered (SHC `-macsave=0`).
  `-m4-single-only` gives SHC `-fpu=single`: `double` is 4 bytes and FPSCR.PR is 0. Struct layout is natural
  alignment with `long long` aligned to 4, which is SHC's layout. `-fpack-struct` is *not* used: it would break
  SH4ZAM's 8-byte-aligned matrices.
* **Semantics the C was verified under:** no strict aliasing, wrapping signed arithmetic, null pointers that are just
  address 0, no FP contraction. `-ffreestanding -fno-builtin -fno-tree-loop-distribute-patterns`: gcc must not turn
  the SDK's own `memset`/`memcpy` loops into calls to themselves.
* **Four units use real 64-bit doubles.** The `long double` runtime (`_xti`, `_log10`, `_unpack`, `_duchek`) is
  SHC `-fpu=mixed`/`-fpu=double`, so it is compiled `-m4-single`: 64-bit doubles, single-precision mode at entry,
  and the same DR4 layout (FR4 = high word) as the SHC callers expect.

The prepare step writes a scratch copy of each unit with the same number of lines; `src/` is never touched.
`build/dc/prepare.json` lists every rewrite.

| Rewrite | Count | Why |
|---:|---:|---|
| `#pragma inline_asm(f)` + SHC asm body → real GAS function | 56 | gcc has no inline_asm; see below |
| `a % b` → `a % ((b) ?: 1)` (non-literal `b`; `%=` too) | 177 | SHC's runtime gives `x % 0 == 0` (`_modls`); gcc computes `x - (x / 0) * 0` = `x` |
| polling loops: the fixed-address globals a loop's test reads become `(*(volatile __typeof__(g) *)&(g))` when the loop writes none of the test's variables | 44 | gcc keeps such a global in a register (SHC re-reads it), so a wait for an interrupt-driven counter or flag never sees it change; see section 3 |
| `va_start` macro or already-expanded statement → `__dc_va_start` (`__builtin_va_start`) | 10 | the units' `&last + sizeof(last)` relies on SHC's frame layout |
| hex pp-number glued to a sign (`0x12e-0x120`) | 14 | one invalid token for gcc, two for SHC (`tools/pc_prepare_sources.fix_text`) |
| conflicting in-unit declarations (`int f();` before a prototyped definition: given the prototype) | 2 | gcc rejects what SHC accepts |
| call with more arguments than the unit's own prototype: extra dropped | 1 | SHC passed it in a register and the callee ignored it |

**`#pragma inline_asm`.** SHC pastes the body at the call site with the arguments in R4-R7/FR4-FR11 and takes the
result from R0/FR0. That is exactly a function call, so each body becomes a function in a top-level `__asm__`
(section `.text.dcasm.<unit>.<f>`), and the C definition becomes `extern T f(...) __asm__("dcasm_<unit>_<f>")`.
The translation makes labels local, converts `.DATA.L/.W` and `H'xx`, and appends `rts; nop` unless the body
already ends in its own `RTS` + delay slot.

* **Chains.** Some bodies leave FPSCR.FR flipped, the stack 16 bytes deeper, or R4/R5 live for the next body.
  `matrix_add_and_project_point` is one (`begin(m); finish();`), and `matrix_screen_projection` has a 3-piece
  chain. Pieces are chained until FR, SZ and R15 are all restored and fused into the first function; the others
  become empty. The prepare step refuses a chain whose pieces are not called back to back.
* **Register audit.** It refuses a body that writes R8-R14 or an unsaved FR12-FR15. It tracks FRCHG/FSCHG, so
  back-bank writes are not mistaken for front-bank ones, and it checks that R15 comes back balanced.
* **Check:** every body without a literal pool assembles to exactly the bytes SHC expanded at its call site in
  `1ST_READ.BIN` (45 of the 47 non-empty functions: the 9 chain followers are empty; the other two differ only in where the literal pool sits).

These helpers keep their state in **XMTRX**, the real back FPU bank, which the retained renderer uses too. gcc
never allocates XF0-XF15, so C, inline_asm helpers and asm all share one matrix, as on the retail disc.

**`dc/dc_machine.h`** (force-included) defines SHC's builtins:

* **Inline asm, the instruction SHC emits:** `_builtin_get_cr`/`set_cr`, `get_imask`/`set_imask`,
  `get_vbr`/`set_vbr` (`void *`: the game does byte arithmetic on it), `get_gbr`/`set_gbr`,
  `get_fpscr`/`set_fpscr`, `tas`, `trapa`, `prefetch`, `sleep`, `fsqrt` (`_builtin_sqrtf`, correctly rounded) and
  `fsrra`.
* **`_builtin_fipr`:** inline `FIPR FV4,FV8` with the vector elements in SHC's order. SH4ZAM's `shz_dot8f` either
  computes in C or permutes the elements, which can change the last bit.
* **SH4ZAM:** `_builtin_ftrv`, `_builtin_ld_ext` and `_builtin_st_ext` call `dc/dc_sh4zam_glue.c`, which uses
  `shz_xmtrx_transform_vec4` and `shz_xmtrx_load/store_unaligned_4x4` (paired `FMOV` for 8-byte-aligned matrices,
  `FRCHG` + `FMOV.S` for the rest).
* `fabsf`, `strcpy`, `strcmp`: gcc's `__builtin_` forms.

A unit's own conflicting `_builtin_*` declaration is cut from its scratch copy.

### 2.5 SH4ZAM integration

`libsh4zam.a` is built from the pinned checkout (`source/sh4/*.c/.s`, `source/sw/*.c`, `shz_version.c`) with
`-m4-single-only -ml -O2 -std=gnu11 -DSHZ_BACKEND=SHZ_SH4 -DSHZ_TLS_MODEL=SHZ_TLS_DISABLED`. TLS is disabled
because SH TLS lives in GBR, which the game's renderer sets itself (`_builtin_set_gbr(&render_view_state)`). The
glue and SH4ZAM use gcc's default SH ABI, as KallistiOS does. For the glue's three signatures (pointers in R4/R5,
a float in FR0 or nothing back, no varargs, no structures) that is the same register assignment as the Renesas
ABI of the game units. `dc/include/{assert,math,string,stdio}.h` are declaration-only freestanding headers for
SH4ZAM; the members that would need libm (`sinf`/`cosf`/`sqrtf` in the C fallbacks) are never pulled into the link.

### 2.6 Runtime (`dc/dc_runtime.c`)

gcc divides by calling `__sdivsi3_i4i`/`__udivsi3_i4i` (and `__sdivsi3_i4`/`__udivsi3_i4` for `-m4-single`).
These helpers forward to SHC's own `_divls`/`_divlu`, which are still in the image as retained asm. They save
every register except R0, so any clobber list gcc assumes holds, and x / 0 returns 0 and sets errno 1102 exactly
as the retail game did. `%` gets `x % 0 == 0` from the source rewrite above. The only libgcc member the link
pulls in is `__movmem_i4` (structure copies).

### 2.7 Link (`tools/dc_gcc_link.py`, `dc/dc.ld`)

`dc/dc.ld` sets `OUTPUT_FORMAT("elf32-shl")`, `ENTRY(_blob_0c010000)` and includes the two generated files:

* `build/dc/symbols.ld`;
* `build/dc/layout.ld`: one output section per fixed piece at its retail address and one per hole, listing its
  gcc sections file by file, plus an `ASSERT` per hole. A catch-all for archive members goes last in script order
  and is placed behind the explicit contents of the largest hole.

`sh-elf-ld` runs with `--orphan-handling=error` (a section the script does not place stops the link) and
`--no-undefined`; overlapping sections are an error. `objcopy -O binary` writes the image from `0x0C010000`. Then
come the checks: the image is no longer than retail, the boot stub is the retail one, the fixed pieces match
retail (above), and every entry stub jumps to its function. The result is in `build/dc/link_report.json`.

The boot path: IP.BIN → `0x8C010000` (retail boot stub: CCR setup) → `jmp` through its relocated literal to
gcc's `sbinit_program_start` → section init → `ov_lib_register_list` → `system_main_frame_loop`.

## 3. Runtime check in Flycast 2.7

The gcc-built disc was run in Flycast v2.7 (HLE BIOS) on 2026-12-12: boot, the title, the menus, a 60-second
1-ON-1 battle and a 60-second 4-fighter ARCADE battle, with no crash, hang or stall, and with the title and
menus reached within two frames of the retail disc. A clean `make clean && make dc-disc` reproduces the same
`1ST_READ.BIN` bit for bit. That is an emulator run; it does not stand in for hardware.

The two runtime differences the first gcc image had, and their fixes:

1. **Boot.** It stopped after 2 s with `Fatal: SH4 exception when blocked`: two Katana section-table bounds had been
   relocated (section 2.2, `BOUNDARY_WORDS`).
2. **Speed.** Every load was about 30 % slower: the title at VBlank 578 vs 477, and a 124-frame stage load that
   failed `no_stalls`. gcc had hoisted `system_vblank_count` out of the GD-ROM loader's wait-for-vblank loop
   (`while (tick == system_vblank_count) { ... }`; only a rare path calls anything). Each wait therefore ran
   0x600000 iterations instead of ending at the next vblank. The polling-loop rewrite (section 2.4) fixed it and
   44 loops like it.

## 4. Finding a runtime difference: retail-unit bisection

`RETAIL_UNITS=<file of unit names>` (`dc_asm2gas.py --retail-units`) builds a **diagnostic** image. The listed C
units keep their retail SHC bytes (their `asm/` files) at their retail addresses, and the rest is gcc. Pointers
between the two are relocated as for the asm pieces, and `link_report.json` says it is diagnostic. Halving the
set narrows a crash down to one unit in about 11 builds, at about 1 minute each with Flycast's boot scenario.
`DC_LINK_RESERVE=0x80` shrinks the archive reserve when the gcc subset is small. The first gcc image stopped in
Flycast with `Fatal: SH4 exception when blocked`:

1. **Halving.** The halves narrowed it to `src/sdk` units 1,234-1,257. Those split into runtime helpers, which
   booted, and `shinobi_startup_init` + `shinobi_passport_loader`.
2. **One unit.** `shinobi_startup_init` alone reproduced the crash. Its gcc code was equivalent to SHC's, so the
   difference had to be an address.
3. **The cause.** Searching the image for its functions' retail addresses found the section-table words of section
   2.2 sitting next to `sbinit_data_ram_end`.

The slow loads (section 3) were found the same way, with a timing yardstick instead of a crash: the VBlank of the
first startup milestone (retail 296, gcc 391). SDK-retail + game-gcc was slow and game-retail + SDK-gcc was fast;
halving the game units then ended at `gdrom_file_loader`.

Flycast 2.7's Windows release reads `Debug.GDBEnabled` but has the GDB stub compiled out, so the bisection replaced
a debugger. Never ship a `RETAIL_UNITS` image: it contains SHC output.

## 5. Limits and notes

* The build needs `1ST_READ.BIN` because the retained pieces' layout (and their check) is read from it, just as
  `build.sh` needs it for `MATCH`. The pieces' contents come from `asm/`, which `make setup` writes from your disc.
* gcc code is not cycle-identical to SHC's. Game logic runs per frame, so it does not depend on timing, but
  anything that counts CPU cycles behaves differently.
* Holes: 117 KB are free today. A change that makes some C much bigger still fits as long as the total does;
  `dc_gcc_link.py` fails with the overflow size if it does not.
