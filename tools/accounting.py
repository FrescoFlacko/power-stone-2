#!/usr/bin/env python3
"""Accounting: which build input supplies each byte of 1ST_READ.BIN. Stdlib only. Run in the repo after `make`.

    python3 tools/accounting.py            print the accounting
    python3 tools/accounting.py --write    also rewrite the block between <!-- accounting --> markers in README.md
    python3 tools/accounting.py --check    exit 1 unless README.md's block is current
    python3 tools/accounting.py --asm      also list every function that is not built from C

It reads what the build actually linked (build/link.sub, build/units.txt, the compiler's assembly text in
build/obj/c_*.s) and refuses to report unless

  * 1ST_READ.BIN has the supported release's SHA-1 and build/out.bin is byte-identical to it;
  * every linked object is either a C unit (c_<unit>.obj, compiled from src/) or a piece of asm/ (generated
    from your disc by setup.sh, raw words only);
  * those objects' address ranges cover the image exactly once: no gap, no overlap, nothing past the end.

So the rows always add up to the size of the file. Counting rules:

  C units       a unit's code range is [start, end) of its `/* @unit start-end */` header, its constant data
                the `@data` range. Function bytes are the sizes in functions.txt; the rest of a code range is
                literal pools, alignment and the fill between functions.
  inline asm    a line of a `#pragma inline_asm` body. SHC copies those lines into its assembly output as
                written (4 spaces of indent; its own lines have 10), once per expansion, so they are counted
                per expansion: 2 bytes per instruction or .DATA.W, 4 per .DATA.L.
  patched       instructions rewritten after compilation by a unit's .patches file (2 bytes per `new` line).
  summary row   code bytes = the C units' code ranges + the assembly functions; assembly = those functions +
                inline asm + patched. C is rounded down to a tenth of a percent and assembly takes the rest.
  from the disc everything else: the asm/ pieces. A piece whose address is a function in functions.txt counts
                its function's size as assembly code; the remaining bytes are data.
"""
import argparse
import bisect
import hashlib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SHA1 = '5279581723942c1548c343cc78a7b8e4258ebbca'
BEGIN, END = '<!-- accounting -->', '<!-- /accounting -->'


def fail(message):
    sys.exit('[ERROR] ' + message)


def load():
    image_path = ROOT/'1ST_READ.BIN'
    for needed in (image_path, ROOT/'build/out.bin', ROOT/'build/link.sub', ROOT/'build/units.txt'):
        if not needed.is_file():
            fail('%s is missing: run `make setup GDI=...` and `make` first' % needed.relative_to(ROOT))
    image = image_path.read_bytes()
    if hashlib.sha1(image).hexdigest() != SHA1:
        fail('1ST_READ.BIN is not the supported release (SHA-1 %s expected)' % SHA1)
    if (ROOT/'build/out.bin').read_bytes() != image:
        fail('build/out.bin differs from 1ST_READ.BIN: the build does not match')
    return image


def account():
    image = load()
    base = int((ROOT/'BASE').read_text().split()[0], 16)
    end = base + len(image)
    functions = {}
    for line in (ROOT/'functions.txt').read_text().splitlines():
        p = line.split()
        if p and p[0] == 'F':
            functions[int(p[1], 16)] = (int(p[2]), p[3])

    units = {}
    for line in (ROOT/'build/units.txt').read_text().splitlines():
        p = line.split()
        if p:
            units[p[0]] = (int(p[1], 16), int(p[2], 16), None if p[3] == '-' else (int(p[3], 16), int(p[4], 16)))
    sources = dict(line.split(None, 1) for line in (ROOT/'build/unit_sources.txt').read_text().splitlines() if line)

    # What the link really took, in order.
    ranges, asm_starts, seen_units = [], [], set()
    for line in (ROOT/'build/link.sub').read_text().splitlines():
        if not line.startswith('input '):
            continue
        name = line.split('\\')[-1].strip()
        if not name.endswith('.obj'):
            fail('link input %s is not an object' % name)
        name = name[:-4]
        if name.startswith('c_'):
            unit = name[2:-5] if name.endswith('_data') and name[2:-5] in units else name[2:]
            if unit not in units:
                fail('link input %s is not a C unit of build/units.txt' % name)
            if not (ROOT/sources[unit].strip()).is_file():
                fail('C unit %s has no source' % unit)
            seen_units.add(unit)
        else:
            if not re.match(r'[0-9a-f]{8}_', name) or not (ROOT/'asm'/(name + '.src')).is_file():
                fail('link input %s is neither a C unit nor an asm/ piece' % name)
            asm_starts.append(int(name[:8], 16))
    if seen_units != set(units):
        fail('C units not linked: %s' % ', '.join(sorted(set(units) - seen_units)[:5]))
    for unit, (start, stop, data) in units.items():
        ranges.append((start, stop, 'c_code', unit))
        if data:
            ranges.append((data[0], data[1], 'c_data', unit))
    starts = sorted([r[0] for r in ranges] + asm_starts + [end])
    for start in asm_starts:
        ranges.append((start, starts[bisect.bisect_right(starts, start)], 'asm', ''))
    ranges.sort()
    at = base
    for start, stop, kind, unit in ranges:
        if start != at or stop <= start:
            fail('the linked objects do not cover the image exactly once at %08X (%s %s)' % (start, kind, unit))
        at = stop
    if at != end:
        fail('the linked objects end at %08X, the image at %08X' % (at, end))

    code = sorted((s, e) for s, e, k, _ in ranges if k == 'c_code')
    code_starts = [s for s, _ in code]

    def in_c(address):
        i = bisect.bisect_right(code_starts, address) - 1
        return i >= 0 and code[i][0] <= address < code[i][1]

    c_functions = {a: v for a, v in functions.items() if in_c(a)}
    asm_functions = {a: v for a, v in functions.items() if not in_c(a)}
    for a, (size, name) in asm_functions.items():
        if a not in asm_starts:
            fail('function %s at %08X is in no C unit and is not an asm/ piece' % (name, a))

    # Inline assembly, per expansion, from the compiler's own assembly text.
    inline = 0
    inline_units = 0
    for unit in units:
        text = ROOT/'build/obj'/('c_%s.s' % unit)
        if not text.is_file():          # a -goptimize unit is compiled straight to an object
            if 'inline_asm' in (ROOT/sources[unit].strip()).read_text(errors='replace'):
                fail('C unit %s has inline assembly but no assembly text to count it in' % unit)
            continue
        found = 0
        for line in text.read_text(encoding='latin-1').splitlines():
            if not re.match(r' {1,9}\S', line):
                continue
            word = line.split(';', 1)[0].split()
            if not word or word[0].endswith(':') and len(word) == 1:
                continue
            op = (word[1] if word[0].endswith(':') else word[0]).upper()
            if op in ('.IMPORT', '.EXPORT', '.GLOBAL', '.ALIGN'):
                continue
            found += 4 if op == '.DATA.L' else 2
        inline += found
        inline_units += bool(found)

    patched = 0
    for path in sorted((ROOT/'src').rglob('*.patches')):
        patched += 2 * sum(1 for line in path.read_text().splitlines() if line.split()[:1] == ['new'])

    c_code = sum(e - s for s, e, k, _ in ranges if k == 'c_code')
    c_data = sum(e - s for s, e, k, _ in ranges if k == 'c_data')
    asm_total = sum(e - s for s, e, k, _ in ranges if k == 'asm')
    c_function_bytes = sum(size for size, _ in c_functions.values())
    asm_function_bytes = sum(size for size, _ in asm_functions.values())
    rows = [
        ('Compiled from C: function code', c_function_bytes - inline - patched),
        ('C units: `#pragma inline_asm` lines (%d units)' % inline_units, inline),
        ('C units: instructions patched after compiling', patched),
        ('C units: literal pools, alignment and fill between functions', c_code - c_function_bytes),
        ('C units: constant data', c_data),
        ('From your disc: the %d functions with no C' % len(asm_functions), asm_function_bytes),
        ('From your disc: data', asm_total - asm_function_bytes),
    ]
    if sum(n for _, n in rows) != len(image):
        fail('the rows add up to %d, the image is %d bytes' % (sum(n for _, n in rows), len(image)))
    return {'size': len(image), 'rows': rows, 'functions': len(functions), 'c_functions': len(c_functions),
            'c_function_bytes': c_function_bytes, 'asm_function_bytes': asm_function_bytes,
            'code_bytes': c_code + asm_function_bytes, 'code_asm': asm_function_bytes + inline + patched,
            'c_bytes': c_code + c_data, 'asm_bytes': asm_total, 'units': len(units),
            'asm_list': sorted((a, s, n) for a, (s, n) in asm_functions.items())}


def share(part, whole):
    """Rounded down to a hundredth of a percent, so no share is overstated."""
    return '%.2f%%' % (part * 10000 // whole / 100)


def render(r):
    n, c = r['functions'], r['c_functions']
    code = r['c_function_bytes'] + r['asm_function_bytes']
    # The one-line summary, counted as the Sonic Adventure 2 decompilation counts its own: code bytes are the
    # C units' code ranges plus the assembly functions; assembly is those functions, the inline assembly lines
    # and the patched instructions. C is rounded down to a tenth, assembly takes the rest.
    c_tenths = (r['code_bytes'] - r['code_asm']) * 1000 // r['code_bytes']
    out = [BEGIN,
           '| | Binaries | Code bytes | C | Assembly |', '|---|---:|---:|---:|---:|',
           '| Main executable | 1 | %s | %d.%d%% | %d.%d%% |'
           % (format(r['code_bytes'], ','), c_tenths // 10, c_tenths % 10, (1000 - c_tenths) // 10,
              (1000 - c_tenths) % 10),
           '',
           '| | Count | Bytes | Share |', '|---|---:|---:|---:|',
           '| Functions compiled from C | %s of %s | %s | %s of function bytes |'
           % (format(c, ','), format(n, ','), format(r['c_function_bytes'], ','), share(r['c_function_bytes'], code)),
           '| Functions kept as assembly | %s of %s | %s | %s of function bytes |'
           % (format(n - c, ','), format(n, ','), format(r['asm_function_bytes'], ','),
              share(r['asm_function_bytes'], code)),
           '| Executable built from the C units | %s units | %s | %s of the file |'
           % (format(r['units'], ','), format(r['c_bytes'], ','), share(r['c_bytes'], r['size'])),
           '| Executable read from your disc | | %s | %s of the file |'
           % (format(r['asm_bytes'], ','), share(r['asm_bytes'], r['size'])),
           '',
           'Every byte of `1ST_READ.BIN`, by the build input that supplies it:',
           '',
           '| Source | Bytes | Share |', '|---|---:|---:|']
    for label, count in r['rows']:
        out.append('| %s | %s | %s |' % (label, format(count, ','), share(count, r['size'])))
    out += ['| **`1ST_READ.BIN`** | **%s** | |' % format(r['size'], ','), END]
    return '\n'.join(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--write', action='store_true', help='rewrite the accounting block in README.md')
    ap.add_argument('--check', action='store_true', help='exit 1 unless README.md is current')
    ap.add_argument('--asm', action='store_true', help='list the functions not built from C')
    args = ap.parse_args()
    result = account()
    block = render(result)
    print(block.replace(BEGIN + '\n', '').replace('\n' + END, ''))
    if args.asm:
        print()
        for address, size, name in result['asm_list']:
            print('%08x %6d %s' % (address, size, name))
    readme = ROOT/'README.md'
    text = readme.read_text(encoding='utf-8')
    if BEGIN not in text or END not in text:
        fail('README.md has no accounting block')
    current = text[text.index(BEGIN):text.index(END) + len(END)]
    if args.write and current != block:
        readme.write_text(text.replace(current, block), encoding='utf-8')
        print('\nREADME.md updated')
    elif args.check and current != block:
        sys.exit('\n[ERROR] README.md is out of date: run python3 tools/accounting.py --write')


if __name__ == '__main__':
    main()
