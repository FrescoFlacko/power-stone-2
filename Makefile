# Power Stone 2 decomp. Every target runs the repo's own scripts; see README.md.
#
#   make setup GDI="your disc.gdi"   read your disc and split the executable (once)
#   make                             rebuild 1ST_READ.BIN from asm/ and check it matches the original
#   make progress                    account for every byte of the executable and update the README table
#   make check                       fail unless the README table is current
#   make shift                       prove relocatability by linking at +0x20 and +0x40
#   make shift-disc GDI="disc.gdi"   build a bootable +0x20-shifted disc (build/disc-shifted/)

.PHONY: match setup shift shift-disc progress check
# No built-in suffix rules: without this, an unknown target such as `disc` would copy disc.sh to ./disc.
.SUFFIXES:

match:
	bash build.sh

setup:
	@test -n "$(GDI)" || { echo 'usage: make setup GDI="your disc.gdi"'; exit 1; }
	bash setup.sh "$(GDI)"

progress: match
	python3 tools/accounting.py --write

check: match
	python3 tools/accounting.py --check

shift:
	python3 tools/8-build/symbolize_asm_ptrs.py --out build/shift --kept tools/8-build/shift_kept.txt
	python3 tools/8-build/shift_verify.py --out build/shift --asm-override build/shift/obj --kept tools/8-build/shift_kept.txt --strict

shift-disc: shift
	@test -n "$(GDI)" || { echo 'usage: make shift-disc GDI="your disc.gdi"'; exit 1; }
	python3 tools/8-build/build_shifted_boot.py --shift 0x20 --out build/shift --gdi "$(GDI)" --disc-out build/disc-shifted
