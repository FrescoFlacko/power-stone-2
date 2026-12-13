/*
 * dc/dc.ld - linker script of the sh-elf-gcc Dreamcast build (make -f dc/Makefile dc-bin).
 *
 * The image is linked at the retail address 0x0C010000 (the P0 view of the 0x8C010000 that IP.BIN loads
 * 1ST_READ.BIN to and jumps to; the retained asm and data hold 0x0C... addresses, so the gcc build uses
 * the same view). Everything ends below the retail end of the image, 0x0C304399, so the game's BSS
 * (0x0C304400...) and its heap and stacks above it stay where the retail executable has them.
 *
 * tools/dc_gcc_link.py generates the two included files from build/dc/layout.json:
 *   build/dc/symbols.ld  PROVIDE(_name = address) for every symbols.txt global no object defines;
 *   build/dc/layout.ld   SECTIONS: each retained asm/data piece (build/dc/asm/*.S, section .dcfix.<addr>)
 *                        at its retail address, then the holes the C units leave, filled section by
 *                        section with gcc output (-ffunction-sections -fdata-sections), with an ASSERT
 *                        per hole and a catch-all for archive members in the largest one.
 * The link runs with --orphan-handling=error: no input section is placed by accident.
 */
OUTPUT_FORMAT("elf32-shl")
OUTPUT_ARCH(sh)
ENTRY(_blob_0c010000)

INCLUDE build/dc/symbols.ld
INCLUDE build/dc/layout.ld
