# Tools

The scripts the builds run. All are Python 3 standard library only. `toolpath.py` puts every folder here on
the import path, so a tool imports another by name wherever it lives.

| tool | what it does |
|---|---|
| [accounting.py](accounting.py) | `make progress`: which build input supplies each byte of the executable; refuses to report unless the build matches and the inputs cover the file exactly once. |
| [gdi_read.py](gdi_read.py) | List or extract files from a Dreamcast GDI, across every data track. |
| [1-2-baseline/](1-2-baseline/) | Splitting the executable into assembly, and laying compiled C units out like the original. |
| [3-assets/](3-assets/) | The text map, the model map and the texture overview. |
| [8-build/](8-build/) | The relocation check and disc images. |
| [buildcache.py](buildcache.py) | Content stamps for `build.sh`'s C units, so that only changed units recompile. |
| [linkdefs.py](linkdefs.py) | The identifiers a C header contributes to `build.sh`'s linker defines. |
| [srcpaths.py](srcpaths.py) | Where the C sources and headers live. |
| [wibo.py](wibo.py), [processes.py](processes.py), [retry_wibo.sh](retry_wibo.sh) | Running the Hitachi tools under `wibo` with time limits. |
| [docker_check.sh](docker_check.sh), [tools-image/](tools-image/) | Docker mode: the check `build.sh` sources and the image it builds. |
| [gen_globals_header.py](gen_globals_header.py) | Generates `include/ps2_globals.h`, one extern per game global. |
| [gen_pc_protos.py](gen_pc_protos.py) | Generates `include/ps2_protos.h` (non-SHC builds only) from every non-static C definition. |
| [dc_gcc_prepare.py](dc_gcc_prepare.py), [dc_asm2gas.py](dc_asm2gas.py), [dc_gcc_link.py](dc_gcc_link.py) | The `sh-elf-gcc` build ([docs/dc-gcc-port.md](../docs/dc-gcc-port.md)). |
| [pc_prepare_sources.py](pc_prepare_sources.py), [pc_host_check.py](pc_host_check.py) | The non-SHC view of a unit, which the gcc build reuses; a host `gcc -fsyntax-only` check of the game's C. |
| [matching/core.py](matching/core.py) | The assembly model `fill.py` measures compiled units with. |
