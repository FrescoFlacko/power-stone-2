#!/usr/bin/env python3
"""Symbolize in-image 32-bit pointers in retained asm/*.src pieces for relocatability. Stdlib only.

    python3 tools/8-build/symbolize_asm_ptrs.py [--out build/shift] [--kept tools/8-build/shift_kept.txt]

Reads the active asm/*.src pieces from build/link.sub, skips all audited non-pointer
addresses/ranges in --kept, rewrites genuine in-image 32-bit pointers to relocatable
.DATA.L expressions into <out>/asm/, and assembles only the rewritten pieces into
<out>/obj/ using asmsh.exe under wibo.
"""
import argparse
import bisect
import concurrent.futures
import hashlib
import os
import re
import struct
import sys

_TOOLS_DIR = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)
import toolpath  # noqa: E402,F401
import wibo  # noqa: E402

import shift_verify as SV  # noqa: E402


def expr_for(sym, byte_off, top_off):
    parts = [sym]
    if byte_off:
        parts.append(f"H'{byte_off:X}")
    if top_off:
        parts.append(f"H'{top_off:X}")
    return '+'.join(parts)


def parse_asm_file(path, start_addr):
    """Parse an asm/*.src file into (header_lines, items, footer_lines) where each item is
    (addr, width, raw_line). Fails if unexpected directives appear."""
    lines = open(path, encoding='latin-1').read().splitlines()
    header = []
    items = []
    footer = []
    in_body = False
    pos = start_addr
    exports = set()
    for line in lines:
        s = line.strip()
        if s.startswith('.EXPORT'):
            exports.add(s.split()[1])
        if not in_body:
            if s.startswith(('.DATA.W', '.DATA.B', '.DATA.L')):
                in_body = True
            else:
                header.append(line)
                continue
        if s.startswith('.END'):
            footer.append(line)
            continue
        if footer:
            footer.append(line)
            continue
        if s.startswith('.DATA.W'):
            items.append((pos, 2, line))
            pos += 2
        elif s.startswith('.DATA.B'):
            items.append((pos, 1, line))
            pos += 1
        elif s.startswith('.DATA.L'):
            items.append((pos, 4, line))
            pos += 4
        else:
            # Unexpected label or directive inside raw asm/ file
            items.append((pos, 0, line))
    return header, items, footer, exports


def main(argv=None):
    ap = argparse.ArgumentParser(description='Symbolize pointers in retained asm/*.src pieces')
    ap.add_argument('--out', default='build/shift', help='Output base directory (writes asm/ and obj/)')
    ap.add_argument('--kept', default='tools/8-build/shift_kept.txt', help='Audited non-pointer ranges file')
    ap.add_argument('--jobs', type=int, default=8, help='Parallel asmsh workers')
    args = ap.parse_args(argv)

    base = int(open('BASE').read().strip(), 16)
    orig = open('1ST_READ.BIN', 'rb').read()
    end = base + len(orig)

    if not os.path.isfile('build/link.sub'):
        sys.exit('[ERROR] build/link.sub not found; run bash build.sh first')

    kept_rows = SV.load_kept(args.kept) if args.kept and os.path.isfile(args.kept) else []

    def is_kept(addr):
        return any(s <= addr < e for s, e, _, _ in kept_rows)

    funcs = {}
    for line in open('functions.txt'):
        if line.startswith('F '):
            p = line.split()
            funcs[int(p[1], 16)] = p[3]

    inputs, _ = SV.parse_link_sub('build/link.sub')
    active_asm = set()
    for inp in inputs:
        bn = os.path.basename(inp.replace('\\', '/'))
        if not bn.startswith('c_'):
            active_asm.add(bn[:-4] + '.src')

    # Build exact ownership spans
    objs = []
    for line in open('objects.txt'):
        fn = line.strip()
        m = re.match(r'^([0-9a-fA-F]{8})_(.+)\.src$', fn)
        if m:
            objs.append((int(m.group(1), 16), fn))
    objs.sort()
    asm_spans = []
    asm_by_fn = {}
    for i, (a, fn) in enumerate(objs):
        nxt = objs[i + 1][0] if i + 1 < len(objs) else end
        asm_spans.append((a, nxt, fn))
        asm_by_fn[fn] = (a, nxt)
    asm_starts = [r[0] for r in asm_spans]

    c_spans = []
    for line in open('build/units.txt'):
        p = line.split()
        if not p:
            continue
        c_spans.append((int(p[1], 16), int(p[2], 16), 'C_CODE', p[0]))
        if len(p) > 4 and p[3] != '-':
            c_spans.append((int(p[3], 16), int(p[4], 16), 'C_DATA', p[0]))
    c_spans.sort()
    c_starts = [r[0] for r in c_spans]

    def owner(addr):
        i = bisect.bisect_right(c_starts, addr) - 1
        if i >= 0 and c_spans[i][0] <= addr < c_spans[i][1]:
            return c_spans[i][2], c_spans[i][3], c_spans[i][0], c_spans[i][1]
        i = bisect.bisect_right(asm_starts, addr) - 1
        if i >= 0 and asm_spans[i][0] <= addr < asm_spans[i][1]:
            return 'ASM', asm_spans[i][2], asm_spans[i][0], asm_spans[i][1]
        return 'UNKNOWN', 'unknown', 0, 0

    # Collect per-file rewrites, imports, local labels, and exported reloc labels
    rewrites = {}       # fn -> {addr: expr}
    imports = {}        # fn -> set(sym)
    local_labels = {}   # fn -> {even_addr: label_name}
    export_labels = {}  # fn -> {even_addr: sym_name}

    counts = {'fe': 0, 'self': 0, 'other_asm': 0, 'c_data': 0}

    for fn in sorted(active_asm):
        s, e = asm_by_fn[fn]
        # Align scan start up to 4-byte boundary
        a0 = (s + 3) & ~3
        for a in range(a0, e - 3, 4):
            if is_kept(a):
                continue
            val = struct.unpack_from('<I', orig, a - base)[0]
            if not SV.in_image_region(val, base, end):
                continue
            canon = (val & 0x1FFFFFFF) | 0x0C000000
            top_off = val - canon
            tk, tname, ts, te = owner(canon)

            if canon in funcs:
                sym = '_' + funcs[canon]
                rewrites.setdefault(fn, {})[a] = expr_for(sym, 0, top_off)
                imports.setdefault(fn, set()).add(sym)
                counts['fe'] += 1
            elif tk == 'ASM' and tname == fn:
                even = canon & ~1
                lbl = f'L_{even:08X}'
                local_labels.setdefault(fn, {})[even] = lbl
                rewrites.setdefault(fn, {})[a] = expr_for(lbl, canon - even, top_off)
                counts['self'] += 1
            elif tk == 'ASM':
                if tname not in active_asm:
                    sys.exit(f'[ERROR] 0x{a:08x} ({fn}) points to inactive asm {tname} (0x{canon:08x})')
                even = canon & ~1
                sym = f'_reloc_{even:08x}'
                export_labels.setdefault(tname, {})[even] = sym
                imports.setdefault(fn, set()).add(sym)
                rewrites.setdefault(fn, {})[a] = expr_for(sym, canon - even, top_off)
                counts['other_asm'] += 1
            elif tk == 'C_DATA':
                sym = f'_data_{ts:08x}'
                imports.setdefault(fn, set()).add(sym)
                rewrites.setdefault(fn, {})[a] = expr_for(sym, canon - ts, top_off)
                counts['c_data'] += 1
            else:
                sys.exit(f'[ERROR] 0x{a:08x} ({fn}) -> 0x{val:08x} targets {tk} {tname} '
                         f'(not FUNC_ENTRY, not ASM, not C_DATA); add to {args.kept} if non-pointer')

    edit_files = sorted(set(rewrites) | set(export_labels))
    asm_out = os.path.join(args.out, 'asm')
    obj_out = os.path.join(args.out, 'obj')
    os.makedirs(asm_out, exist_ok=True)
    os.makedirs(obj_out, exist_ok=True)

    # Remove stale files in asm_out / obj_out that are no longer in edit_files
    wanted_src = set(edit_files)
    wanted_obj = {fn[:-4] + '.obj' for fn in edit_files}
    for d, wanted in ((asm_out, wanted_src), (obj_out, wanted_obj)):
        for existing in os.listdir(d):
            if existing not in wanted:
                os.remove(os.path.join(d, existing))

    to_assemble = []
    for fn in edit_files:
        s, e = asm_by_fn[fn]
        header, items, footer, orig_exports = parse_asm_file(os.path.join('asm', fn), s)
        fn_rew = rewrites.get(fn, {})
        fn_loc = local_labels.get(fn, {})
        fn_exp = export_labels.get(fn, {})
        fn_imp = imports.get(fn, set()) - orig_exports - set(fn_exp.values())

        # Verify no label targets the upper halfword (a+2) of a rewritten .DATA.L
        for a in fn_rew:
            if (a + 2) in fn_loc or (a + 2) in fn_exp:
                sys.exit(f'[ERROR] {fn}: label targets upper halfword 0x{a+2:08x} inside pointer at 0x{a:08x}')

        # Insert .IMPORT and new .EXPORT lines right before .SECTION (or after existing .EXPORT)
        new_header = list(header)
        ins_idx = next((i for i, l in enumerate(new_header) if l.lstrip().startswith('.SECTION')), len(new_header))
        decls = []
        for sym in sorted(fn_imp):
            decls.append(f'          .IMPORT     {sym}')
        for sym in sorted(set(fn_exp.values()) - orig_exports):
            decls.append(f'          .EXPORT     {sym}')
        new_header[ins_idx:ins_idx] = decls

        out_lines = list(new_header)
        i = 0
        n_items = len(items)
        while i < n_items:
            addr, width, raw = items[i]
            if addr in fn_exp:
                out_lines.append(f'{fn_exp[addr]}:')
            if addr in fn_loc:
                out_lines.append(f'{fn_loc[addr]}:')
            if addr in fn_rew:
                if width != 2 or i + 1 >= n_items or items[i + 1][1] != 2 or items[i + 1][0] != addr + 2:
                    sys.exit(f'[ERROR] {fn}: pointer at 0x{addr:08x} does not span two .DATA.W lines')
                out_lines.append(f'          .DATA.L     {fn_rew[addr]}')
                i += 2
            else:
                out_lines.append(raw)
                i += 1
        out_lines.extend(footer)
        text = '\n'.join(out_lines) + '\n'

        src_path = os.path.join(asm_out, fn)
        obj_path = os.path.join(obj_out, fn[:-4] + '.obj')
        need_write = True
        if os.path.isfile(src_path):
            if open(src_path, encoding='latin-1').read() == text:
                need_write = False
        if need_write:
            open(src_path, 'w', encoding='latin-1').write(text)
        if need_write or not os.path.isfile(obj_path) or os.path.getmtime(src_path) > os.path.getmtime(obj_path):
            to_assemble.append((src_path, obj_path))

    print(f'[symbolize] {sum(counts.values()):,} pointers symbolized across {len(edit_files)} asm files '
          f'(FE={counts["fe"]}, self={counts["self"]}, other_asm={counts["other_asm"]}, C_DATA={counts["c_data"]})')
    print(f'[symbolize] assembling {len(to_assemble)}/{len(edit_files)} modified files...')

    if to_assemble:
        tools = SV.find_sdk_tools()
        if 'asmsh' not in tools:
            sys.exit('[ERROR] asmsh.exe not found')
        env = os.environ.copy()
        tools_bin = os.environ.get('DC_TOOLS_BIN', os.path.expanduser('~/dc-tools/bin'))
        if tools_bin not in env.get('PATH', '').split(os.pathsep) and os.path.isdir(tools_bin):
            env['PATH'] = tools_bin + os.pathsep + env.get('PATH', '')

        def do_asm(pair):
            sp, op = pair
            if os.path.exists(op):
                os.remove(op)
            sp_w = sp.replace('/', '\\')
            op_w = op.replace('/', '\\')
            res = wibo.run_wibo(tools['asmsh'], [sp_w, f'-object={op_w}', '-cpu=sh4', '-endian=little'],
                                env=env, timeout=60, allowed_warnings=(816, 817, 874, 875))
            if res.returncode != 0 or not os.path.isfile(op):
                return (sp, wibo.process_output(res))
            return None

        errs = []
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
            for err in pool.map(do_asm, to_assemble):
                if err is not None:
                    errs.append(err)
        if errs:
            for sp, msg in errs[:5]:
                sys.stderr.write(f'[ERROR] asmsh failed on {sp}:\n{msg[-1500:]}\n')
            sys.exit(f'[ERROR] {len(errs)} asmsh failures')
        print(f'[symbolize] assembled {len(to_assemble)} objects cleanly into {obj_out}')


if __name__ == '__main__':
    main()
