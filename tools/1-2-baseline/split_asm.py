#!/usr/bin/env python3
"""Split a Dreamcast executable into one Hitachi asmsh source per function. Stdlib only.

    split_asm.py <1ST_READ.BIN> <base hex> <report.txt> <out dir>

<report.txt> is DcReport output ("F <addr> <size> <name>" lines), or a functions.txt, which may also
hold "D <addr> 0 <name>" lines: a data boundary (where a C unit's @data range starts or ends), not
a function. Every entry starts a new file that runs to the next entry, so the files cover the binary exactly; in input order and
linked with ALIGN=2 they rebuild it byte for byte. Each file exports its label (_<name>) so C that
replaces a function can call the others by name.

The body is emitted as data words: that is what guarantees the byte match on day one. Turning a
file into real instructions (and then C) is the decomp work itself.
Writes <out dir>/asm/*.src, <out dir>/objects.txt (link order) and <out dir>/functions.txt
("F <addr> <size> <name>", the committed function list setup.sh splits from).
"""
import os as _tp_os, sys as _tp_sys  # noqa: E401  every tools folder on the import path (tools/toolpath.py)
_tp_sys.path.insert(0, _tp_os.path.normpath(_tp_os.path.join(_tp_os.path.dirname(_tp_os.path.abspath(__file__)), '..')))
import toolpath  # noqa: E402,F401
from array import array
import os
import re
import sys

_WORD_LINES = ["          .DATA.W     H'%04X" % x for x in range(65536)]


def _write_if_changed(path, text):
    data = text.encode("utf-8")
    try:
        with open(path, "rb") as rf:
            if rf.read() == data:
                return False
    except OSError:
        pass
    with open(path, "wb") as wf:
        wf.write(data)
    return True


def main():
    if len(sys.argv) != 5:
        raise SystemExit(__doc__)
    data = open(sys.argv[1], "rb").read()
    base = int(sys.argv[2], 16)
    end = base + len(data)
    names = {}
    for line in open(sys.argv[3]):
        p = line.split()
        if len(p) >= 4 and p[0] in ("F", "D"):
            a = int(p[1], 16)
            if base <= a < end:
                names[a] = p[3]
    starts = sorted(set(names) | {base})
    used = set()
    out = os.path.join(sys.argv[4], "asm")
    os.makedirs(out, exist_ok=True)
    order = []
    word_lines = _WORD_LINES
    need_swap = sys.byteorder != "little"
    for i, a in enumerate(starts):
        b = starts[i + 1] if i + 1 < len(starts) else end
        name = re.sub(r"[^A-Za-z0-9_]", "_", names.get(a, "blob_%08x" % a))
        if name in used:
            name = "%s_%08x" % (name, a)
        used.add(name)
        label = "_" + name
        fname = "%08x_%s.src" % (a, name)
        chunk = data[a - base:b - base]
        even_len = len(chunk) & ~1
        words = array("H")
        words.frombytes(chunk[:even_len])
        if need_swap:
            words.byteswap()
        lines = ["; %08x-%08x %s (%d bytes)" % (a, b, name, len(chunk)),
                 "          .SECTION    P, CODE, ALIGN=2",
                 "          .EXPORT     %s" % label,
                 "%s:" % label]
        lines.extend(word_lines[w] for w in words)
        if len(chunk) & 1:
            lines.append("          .DATA.B     H'%02X" % chunk[-1])
        lines.append("          .END")
        _write_if_changed(os.path.join(out, fname), "\n".join(lines) + "\n")
        order.append(fname)
    _write_if_changed(os.path.join(sys.argv[4], "objects.txt"), "\n".join(order) + "\n")
    if os.path.abspath(sys.argv[3]) != os.path.abspath(os.path.join(sys.argv[4], "functions.txt")):
        fn_lines = []
        for line in open(sys.argv[3]):
            p = line.split()
            if len(p) >= 4 and p[0] in ("F", "D") and base <= int(p[1], 16) < end:
                fn_lines.append("%s %s %s %s\n" % (p[0], p[1], p[2], p[3]))
        _write_if_changed(os.path.join(sys.argv[4], "functions.txt"), "".join(fn_lines))
    print("%d files, %d named, %d bytes" % (len(order), sum(1 for a, n in names.items() if not n.startswith(("FUN_", "data_"))), len(data)))


if __name__ == "__main__":
    main()
