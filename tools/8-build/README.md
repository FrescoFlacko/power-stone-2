# tools/8-build: relocation and discs

| tool | what it does |
|---|---|
| [symbolize_asm_ptrs.py](symbolize_asm_ptrs.py) | `make shift`, step 1: rewrites the in-image pointers of the retained assembly as relocatable expressions, skipping the audited non-pointers in [shift_kept.txt](shift_kept.txt). |
| [shift_verify.py](shift_verify.py) | `make shift`, step 2: links every object at `+0x00` (must MATCH), `+0x20` and `+0x40` and checks that every word either moves by exactly the shift or stays the same. |
| [build_shifted_boot.py](build_shifted_boot.py) | `make shift-disc`: a bootable disc with the `+0x20` image. |
| [disc_patch.py](disc_patch.py) | Build a playable disc image: a copy of the original GDI with some files replaced (`disc.sh`, `dc/Makefile`). |

What `make shift` proves and what it does not: [docs/shift-relocatability.md](../../docs/shift-relocatability.md).
