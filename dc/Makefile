# dc/Makefile - Power Stone 2 for the Dreamcast, built with modern open-source tools only:
# sh-elf-gcc 16.2.0 + binutils 2.47 + SH4ZAM. No Hitachi SHC, asmsh, lnk or wibo anywhere.
#
#   make -f dc/Makefile -j$(nproc) dc-bin     build/dc/1ST_READ.BIN
#   make -f dc/Makefile -j$(nproc) dc-disc    the same, written onto a copy of your disc: build/dc/disc/
#   make -f dc/Makefile check                 dc_asm2gas --check: every retained piece assembles to its retail bytes
#   make -f dc/Makefile toolchain             fetch (SHA-256 checked, dc/SHA256SUMS) and build the exact toolchain
#   make -f dc/Makefile clean
#
# Run from the repository root. Self-contained: the matching build (Makefile, build.sh) is not involved and
# nothing under src/ or asm/ is written. Needs 1ST_READ.BIN (your disc's executable, `make setup`) for the
# retained asm/data layout checks, and your GDI for dc-disc. docs/dc-gcc-port.md has the full story:
#
#   1. tools/dc_gcc_prepare.py writes build/dc/src/<path>.c for each of the 1,579 C units (src/game +
#      src/sdk): SHC #pragma inline_asm -> GAS functions, `a % b` -> SHC's x % 0 == 0, va_start -> gcc's,
#      conflicting local _builtin_* declarations cut; and build/dc/units.mk (objects, per-unit FPU mode).
#   2. tools/dc_asm2gas.py translates the retained asm/*.src pieces to GAS (build/dc/asm/*.S), each to stay
#      at its retail address, with its pointers to C functions as relocations; build/dc/layout.json.
#   3. sh-elf-gcc compiles every unit (-ffunction-sections), dc/dc_runtime.c, dc/dc_sh4zam_glue.c and
#      SH4ZAM (build/dc/libsh4zam.a); sh-elf-as assembles the pieces.
#   4. tools/dc_gcc_link.py packs gcc's sections into the C units' address ranges, writes the linker script
#      (dc/dc.ld + build/dc/layout.ld + build/dc/symbols.ld), links with sh-elf-ld and checks the image.

PYTHON  ?= python3
JOBS    ?= $(shell nproc 2>/dev/null || echo 4)

# The toolchain: the prebuilt one if this machine has it, else the one `make toolchain` builds in tools/.
SH_ELF  ?= $(firstword $(wildcard $(HOME)/dc-tools/sh-elf) $(abspath tools/sh-elf))
SH4ZAM  ?= $(firstword $(wildcard $(HOME)/dc-tools/sh4zam) $(abspath tools/sh4zam))
SH4ZAM_COMMIT := ff395477628e89bb403db16b17c4759cf4f788ac
GCC_VERSION   := 16.2.0
BINUTILS_VERSION := 2.47

DC_CC   := $(SH_ELF)/bin/sh-elf-gcc
DC_AS   := $(SH_ELF)/bin/sh-elf-as
DC_AR   := $(SH_ELF)/bin/sh-elf-ar
export SH_ELF

# The retail disc (only read; for dc-disc).
GDI     ?=
# Diagnostic only: a file of C unit names kept as their retail SHC bytes (bisecting a runtime difference;
# docs/dc-gcc-port.md). Leave empty for the real, all-gcc build.
RETAIL_UNITS ?=
DCB     := build/dc

# Every C unit: SHC's ABI (-mrenesas: stack-passed varargs, callee-extended arguments; -mnomacsave: SHC
# -macsave=0), SHC's single-precision FPU (-m4-single-only: double is 4 bytes, -fpu=single), and the
# semantics the decompiled C was verified under (no strict aliasing, wrapping signed arithmetic, null
# pointers that are just address 0, no FP contraction). -Os: smaller than SHC's output in total, so every
# C unit's code fits back into the address ranges SHC's left. -ffreestanding -fno-builtin and no loop
# distribution: gcc must not turn the SDK's own memset/memcpy loops into calls to themselves.
DC_FPU      := -m4-single-only
GAME_CFLAGS := -ml -Os -mrenesas -mnomacsave -std=gnu89 -ffreestanding -fno-builtin \
               -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -ffp-contract=off \
               -fno-tree-loop-distribute-patterns -ffunction-sections -fdata-sections -fno-common \
               -w -DTARGET_DC_GCC -DDREAMCAST -include dc/dc_machine.h -Iinclude -Isrc
# SH4ZAM and its glue: C11 with SH4ZAM's own (default gcc) ABI, SH4 back-end, no TLS (it would use GBR).
SHZ_CFLAGS  := -m4-single-only -ml -O2 -std=gnu11 -ffreestanding -fno-strict-aliasing -ffunction-sections \
               -fdata-sections -DSHZ_BACKEND=SHZ_SH4 -DSHZ_TLS_MODEL=SHZ_TLS_DISABLED -Idc/include -I$(SH4ZAM)/include
SHZ_SRCS    := source/shz_version.c source/sh4/shz_complex_sh4.c source/sh4/shz_matrix_sh4.c \
               source/sh4/shz_xmtrx_sh4.s source/sh4/shz_mem_sh4.s source/sw/shz_complex_sw.c \
               source/sw/shz_matrix_sw.c source/sw/shz_xmtrx_sw.c
SHZ_OBJS    := $(patsubst %,$(DCB)/sh4zam/%.o,$(notdir $(SHZ_SRCS)))
RT_OBJS     := $(DCB)/obj/dc/dc_runtime.o $(DCB)/obj/dc/dc_sh4zam_glue.o
LIBGCC       = $(shell $(DC_CC) -m4-single-only -print-libgcc-file-name)

.PHONY: all dc-bin dc-disc check clean toolchain check-toolchain dc-link
.DEFAULT_GOAL := dc-bin
all: dc-bin

# Steps 1-2 always run (they only rewrite what changed, so make recompiles only what moved), then the
# objects and the link in a second make that sees the generated object list.
dc-bin: check-toolchain
	@test -f 1ST_READ.BIN || { echo '[ERROR] 1ST_READ.BIN missing: make setup GDI="your disc.gdi" first'; exit 1; }
	$(PYTHON) tools/dc_gcc_prepare.py --cflags "$(GAME_CFLAGS)" -j $(JOBS) --json $(DCB)/prepare.json
	$(PYTHON) tools/dc_asm2gas.py --out $(DCB)/asm --layout $(DCB)/layout.json \
	    $(if $(RETAIL_UNITS),--retail-units $(RETAIL_UNITS))
	$(MAKE) -f dc/Makefile --no-print-directory dc-link

ifneq ($(filter dc-link,$(MAKECMDGOALS)),)
include $(DCB)/units.mk
PIECE_OBJS := $(patsubst %.S,%.o,$(wildcard $(DCB)/asm/*.S))
endif

dc-link: $(DCB)/1ST_READ.BIN

$(DCB)/1ST_READ.BIN: $(DC_UNIT_OBJS) $(RT_OBJS) $(PIECE_OBJS) $(DCB)/libsh4zam.a dc/dc.ld tools/dc_gcc_link.py \
                     $(DCB)/layout.json
	@printf '%s\n' $(DC_UNIT_OBJS) > $(DCB)/unit_objects.txt
	$(PYTHON) tools/dc_gcc_link.py --objects $(RT_OBJS) --objects-file $(DCB)/unit_objects.txt \
	    --pieces $(DCB)/asm --lib $(DCB)/libsh4zam.a --lib $(LIBGCC)

# C units (build/dc/src/... -> build/dc/obj/src/...); DC_FPU is -m4-single for the -fpu=mixed units
$(DCB)/obj/src/%.o: $(DCB)/src/%.c dc/dc_machine.h
	@mkdir -p $(@D)
	$(DC_CC) $(DC_FPU) $(GAME_CFLAGS) -c $< -o $@

$(DCB)/obj/dc/dc_runtime.o: dc/dc_runtime.c
	@mkdir -p $(@D)
	$(DC_CC) $(DC_FPU) $(GAME_CFLAGS) -c $< -o $@

$(DCB)/obj/dc/dc_sh4zam_glue.o: dc/dc_sh4zam_glue.c $(wildcard dc/include/*.h)
	@mkdir -p $(@D)
	$(DC_CC) $(SHZ_CFLAGS) -c $< -o $@

# retained asm/data pieces
$(DCB)/asm/%.o: $(DCB)/asm/%.S
	$(DC_AS) -little -o $@ $<

# SH4ZAM, from the pinned checkout
$(DCB)/libsh4zam.a: $(SHZ_OBJS)
	rm -f $@
	$(DC_AR) rcs $@ $^

define shz_rule
$(DCB)/sh4zam/$(notdir $(1)).o: $(SH4ZAM)/$(1) $(wildcard dc/include/*.h)
	@mkdir -p $$(@D)
	$(DC_CC) $(SHZ_CFLAGS) -c $$< -o $$@
endef
$(foreach s,$(SHZ_SRCS),$(eval $(call shz_rule,$(s))))

# A copy of the retail disc with the gcc-built executable (ECC recomputed; the disc itself is only read).
dc-disc: dc-bin
	@test -f "$(GDI)" || { echo '[ERROR] no disc image: make -f dc/Makefile dc-disc GDI="your disc.gdi"'; exit 1; }
	rm -rf $(DCB)/disc
	$(PYTHON) tools/8-build/disc_patch.py "$(GDI)" $(DCB)/disc 1ST_READ.BIN=$(DCB)/1ST_READ.BIN
	@ls $(DCB)/disc/*.gdi

check:
	$(PYTHON) tools/dc_asm2gas.py --out $(DCB)/asm --layout $(DCB)/layout.json --check

# The exact toolchain the port is built and tested with.
check-toolchain:
	@test -x "$(DC_CC)" || { echo "[ERROR] no sh-elf-gcc at $(SH_ELF): make -f dc/Makefile toolchain (or SH_ELF=...)"; exit 1; }
	@test -f "$(SH4ZAM)/include/sh4zam/shz_sh4zam.h" || { echo "[ERROR] no SH4ZAM at $(SH4ZAM): make -f dc/Makefile toolchain (or SH4ZAM=...)"; exit 1; }
	@v="$$($(DC_CC) -dumpversion)"; test "$$v" = "$(GCC_VERSION)" || { echo "[ERROR] $(DC_CC) is gcc $$v, the port is pinned to $(GCC_VERSION)"; exit 1; }
	@$(DC_AS) --version | head -1 | grep -q " $(BINUTILS_VERSION)" || { echo "[ERROR] $(DC_AS) is not binutils $(BINUTILS_VERSION)"; exit 1; }
	@if [ -d "$(SH4ZAM)/.git" ]; then c="$$(git -C "$(SH4ZAM)" rev-parse HEAD)"; \
	  test "$$c" = "$(SH4ZAM_COMMIT)" || { echo "[ERROR] SH4ZAM at $$c, the port is pinned to $(SH4ZAM_COMMIT)"; exit 1; }; fi

TC_DL   := build/dc-toolchain
TC_PREFIX := $(abspath tools/sh-elf)
toolchain:
	mkdir -p $(TC_DL)
	cd $(TC_DL) && for f in gcc-$(GCC_VERSION).tar.xz binutils-$(BINUTILS_VERSION).tar.xz sh4zam-$(SH4ZAM_COMMIT).tar.gz; do \
	  test -f $$f && continue; \
	  case $$f in gcc-*) u=https://ftp.gnu.org/gnu/gcc/gcc-$(GCC_VERSION)/$$f;; \
	              binutils-*) u=https://ftp.gnu.org/gnu/binutils/$$f;; \
	              sh4zam-*) u=https://github.com/gyrovorbis/sh4zam/archive/$(SH4ZAM_COMMIT).tar.gz;; esac; \
	  curl -fL -o $$f.part "$$u" && mv $$f.part $$f || exit 1; done
	cd $(TC_DL) && grep -v '^#' $(abspath dc/SHA256SUMS) | sha256sum -c -
	cd $(TC_DL) && rm -rf src && mkdir src && for f in *.tar.*; do tar -xf $$f -C src; done
	cd $(TC_DL)/src/gcc-$(GCC_VERSION) && ./contrib/download_prerequisites --verify
	mkdir -p $(TC_DL)/build-binutils $(TC_DL)/build-gcc
	cd $(TC_DL)/build-binutils && ../src/binutils-$(BINUTILS_VERSION)/configure --target=sh-elf --prefix=$(TC_PREFIX) \
	    --disable-nls --disable-werror && $(MAKE) -j$(JOBS) && $(MAKE) install
	cd $(TC_DL)/build-gcc && PATH=$(TC_PREFIX)/bin:$$PATH ../src/gcc-$(GCC_VERSION)/configure --target=sh-elf \
	    --prefix=$(TC_PREFIX) --enable-languages=c --with-newlib --without-headers --with-endian=little \
	    --with-cpu=m4-single-only --disable-multilib --enable-lto --disable-nls --disable-shared --disable-threads \
	    && PATH=$(TC_PREFIX)/bin:$$PATH $(MAKE) -j$(JOBS) all-gcc all-target-libgcc \
	    && PATH=$(TC_PREFIX)/bin:$$PATH $(MAKE) install-gcc install-target-libgcc
	rm -rf tools/sh4zam && mv $(TC_DL)/src/sh4zam-$(SH4ZAM_COMMIT) tools/sh4zam
	echo '*' > $(TC_PREFIX)/.gitignore; echo '*' > tools/sh4zam/.gitignore   # local installs, never committed
	@echo "toolchain ready: SH_ELF=$(TC_PREFIX) SH4ZAM=$(abspath tools/sh4zam)"

clean:
	rm -rf $(DCB)
