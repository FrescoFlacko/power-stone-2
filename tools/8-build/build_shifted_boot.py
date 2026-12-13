#!/usr/bin/env python3
"""Build a bootable +0x20-shifted Dreamcast 1ST_READ.BIN (entry fixed at 0x0C010000). Stdlib only.

    python3 tools/8-build/build_shifted_boot.py [--shift 0x20] [--out build/shift] [--gdi DISC.gdi --disc-out build/disc-shifted]

Keeps 0c010000_blob_0c010000.obj at 0x0C010000 (with _sbinit_program_start symbolized),
inserts a +shift byte NOP pad at 0x0C010080, and links all remaining 2,028 objects
(every function and every data table) shifted by +shift bytes. Cross-checks the shifted
body byte-for-byte against build/shift/shift1.bin!
"""
import argparse
import os
import shutil
import struct
import subprocess
import sys

_TOOLS_DIR = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)
import toolpath  # noqa: E402,F401
import wibo  # noqa: E402

import shift_verify as SV  # noqa: E402

BOOT_END = 0x0C010080
BSS_START = 0x0C304400


def main(argv=None):
    ap = argparse.ArgumentParser(description='Build bootable shifted 1ST_READ.BIN')
    ap.add_argument('--shift', default='0x20', help='Positive multiple of 32 bytes (default 0x20; must fit before BSS 0x0C304400)')
    ap.add_argument('--out', default='build/shift', help='Output dir (must have build/shift/obj from symbolize_asm_ptrs.py)')
    ap.add_argument('--gdi', default='', help='Optional source GDI to patch into --disc-out')
    ap.add_argument('--disc-out', default='build/disc-shifted', help='Output dir for patched GDI')
    args = ap.parse_args(argv)

    shift = int(args.shift, 0)
    if shift <= 0 or (shift % 32):
        sys.exit('[ERROR] --shift must be a positive multiple of 32 bytes')

    base = int(open('BASE').read().strip(), 16)
    orig = open('1ST_READ.BIN', 'rb').read()
    end = base + len(orig)
    if end + shift > BSS_START:
        sys.exit(f'[ERROR] shifted image end 0x{end + shift:08x} overlaps BSS start 0x{BSS_START:08x}')

    ov_dir = os.path.join(args.out, 'obj')
    if not os.path.isdir(ov_dir):
        sys.exit(f'[ERROR] {ov_dir} missing; run make shift first')

    tools = SV.find_sdk_tools()
    env = os.environ.copy()
    tools_bin = os.environ.get('DC_TOOLS_BIN', os.path.expanduser('~/dc-tools/bin'))
    if tools_bin not in env.get('PATH', '') and os.path.isdir(tools_bin):
        env['PATH'] = tools_bin + os.pathsep + env.get('PATH', '')

    # Assemble pad object of `shift` bytes of NOP (0x0009)
    pad_src = os.path.join(args.out, f'boot_pad_{shift:x}.src')
    pad_obj = os.path.join(args.out, f'boot_pad_{shift:x}.obj')
    pad_lines = ['          .SECTION    P, CODE, ALIGN=2'] + ["          .DATA.W     H'0009"] * (shift // 2) + ['          .END']
    open(pad_src, 'w').write('\n'.join(pad_lines) + '\n')
    if os.path.exists(pad_obj):
        os.remove(pad_obj)
    pad_src_w = pad_src.replace('/', '\\')
    pad_obj_w = pad_obj.replace('/', '\\')
    res = wibo.run_wibo(tools['asmsh'],
                        [pad_src_w, f'-object={pad_obj_w}', '-cpu=sh4', '-endian=little'],
                        env=env, timeout=30, allowed_warnings=(816, 817, 874, 875))
    if res.returncode != 0 or not os.path.isfile(pad_obj):
        sys.exit(f'[ERROR] asmsh failed on {pad_src}:\n{wibo.process_output(res)}')

    inputs, defines = SV.parse_link_sub('build/link.sub')
    # Apply build/shift/obj overlays
    new_inputs = []
    for inp in inputs:
        bn = os.path.basename(inp.replace('\\', '/'))
        cand = os.path.join(ov_dir, bn)
        new_inputs.append(cand.replace('/', '\\') if os.path.isfile(cand) else inp)

    assert '0c010000_blob_0c010000.obj' in new_inputs[0], f'unexpected first input: {new_inputs[0]}'
    boot_inputs = [new_inputs[0], pad_obj.replace('/', '\\')] + new_inputs[1:]

    # Shift defines in [BOOT_END, end) by +shift; keep boot block (< BOOT_END) and RAM/BSS (>= end) unchanged
    boot_defs = []
    in_boot_defs = 0
    shifted_defs = 0
    for sym, addr in defines:
        if SV.in_image_region(addr, BOOT_END, end):
            boot_defs.append((sym, addr + shift))
            shifted_defs += 1
        else:
            if SV.in_image_region(addr, base, BOOT_END):
                in_boot_defs += 1
            boot_defs.append((sym, addr))
    print(f'[boot-shift] pad=+0x{shift:x} at 0x{BOOT_END:08x}; defines: {shifted_defs} shifted, {in_boot_defs} in boot block')

    # Link at base (0x0C010000) with our pre-shifted defines (so pass shift=0 to link_at)
    tag = f'shifted_boot_{shift:x}'
    bin_data = SV.link_at(tools, args.out, tag, base, end, 0, boot_inputs, boot_defs, env)
    expected_len = len(orig) + shift
    if len(bin_data) != expected_len:
        sys.exit(f'[FAIL] unexpected shifted_boot length: {len(bin_data)} vs expected {expected_len}')

    # Cross-check boot header [0..0x80) against orig[0..0x80): only 0x0c01002c (_sbinit_program_start) should differ by +shift!
    boot_diffs = []
    for off in range(0, 0x80, 4):
        w0 = struct.unpack_from('<I', orig, off)[0]
        wb = struct.unpack_from('<I', bin_data, off)[0]
        if w0 != wb:
            boot_diffs.append((base + off, w0, wb))
    print(f'[boot-shift] boot block (0x0c010000..0x0c010080) diffs: {len(boot_diffs)}')
    for a, w0, wb in boot_diffs:
        print(f'  0x{a:08x}: 0x{w0:08x} -> 0x{wb:08x} (delta=+0x{(wb-w0)&0xffffffff:x})')
    if boot_diffs != [(0x0C01002C, 0x0C2AE900, 0x0C2AE900 + shift)]:
        sys.exit('[FAIL] unexpected diff in boot block!')

    # Cross-check shifted body bin_data[0x80+shift:] against build/shift/shift1.bin[0x80:] if shift == 0x20
    shift1_path = os.path.join(args.out, 'shift1.bin')
    if shift == 0x20 and os.path.isfile(shift1_path):
        s1 = open(shift1_path, 'rb').read()
        body_boot = bin_data[0x80 + shift:]
        body_s1 = s1[0x80:]
        assert len(body_boot) == len(body_s1)
        diffs = []
        for off in range(0, len(body_boot) - 3, 4):
            wb = struct.unpack_from('<I', body_boot, off)[0]
            ws = struct.unpack_from('<I', body_s1, off)[0]
            if wb != ws:
                diffs.append((base + 0x80 + off, wb, ws))
        print(f'[boot-shift] body cross-check vs shift1.bin: {len(diffs)} diffs (expected: only boot-block refs 0c010000/0c010060)')
        for a, wb, ws in diffs:
            print(f'  orig_addr=0x{a:08x} (shifted=0x{a+shift:08x}): boot=0x{wb:08x} vs shift1=0x{ws:08x}')
            if not (ws - wb == shift and base <= wb < BOOT_END):
                sys.exit(f'[FAIL] unexpected body mismatch at 0x{a:08x}')

    out_bin = os.path.join(args.out, 'shifted_boot.bin')
    shutil.copyfile(os.path.join(args.out, f'{tag}.bin'), out_bin)
    print(f'[boot-shift] PASS: wrote {out_bin} ({len(bin_data):,} bytes; end=0x{base+len(bin_data):08x} < BSS 0x{BSS_START:08x})')

    if args.gdi:
        if os.path.exists(args.disc_out):
            shutil.rmtree(args.disc_out)
        cmd = [sys.executable, 'tools/8-build/disc_patch.py', args.gdi, args.disc_out, f'1ST_READ.BIN={out_bin}']
        print('[boot-shift] patching disc:', ' '.join(cmd))
        r = subprocess.run(cmd)
        if r.returncode != 0:
            sys.exit(r.returncode)
        print(f'[boot-shift] DONE: bootable +0x{shift:x}-shifted disc ready at {args.disc_out}')


if __name__ == '__main__':
    main()
