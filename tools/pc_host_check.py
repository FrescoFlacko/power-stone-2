#!/usr/bin/env python3
"""Host (PC) compile check of the game's C: every src/game/**/*.c and pc/*.c through gcc -fsyntax-only.

    python3 tools/pc_host_check.py                       with include/ps2_protos.h (the PC view)
    python3 tools/pc_host_check.py --no-protos           baseline: the units as they are, without the header
    python3 tools/pc_host_check.py --json out.json       also write the machine-readable result
    python3 tools/pc_host_check.py --strips              also list every local declaration cut from the PC view
                                                         (and every conflict that could not be cut)

src/ is never written. With the header, each unit is first copied to build/pc/<same path> by
tools/pc_prepare_sources.py, which cuts the local function declarations that conflict with the header from the
copy (line numbers kept), and the copy is compiled as

    gcc -std=c89 -m32 -DTARGET_PC -DPS2_UNIT_<stem> -include include/ps2_protos.h -Iinclude -Isrc
        -iquote <the unit's directory> -fsyntax-only -Wimplicit build/pc/<unit>

(`-m32` when gcc can target it, else `-m64`; `--arch -m64` checks a 64-bit target; the result says
which). The PC view also gets the 64-bit call-site rewrites of tools/pc_prepare_sources.py (listed as 'fixed'). Diagnostics name src/<unit>, not the copy.
They are grouped by kind: the -W option when gcc names one, else the message with quoted names and numbers
blanked. Call sites whose arity or argument types disagree with the prototype are listed separately: they are real
bugs for a PC port.

The JSON is stable (sorted, relative paths, no timings), so two runs can be diffed.
"""
import argparse
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parent))
import pc_prepare_sources as prep  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
PROTOS = 'include/ps2_protos.h'
WARNINGS = ['-Wimplicit']
COLUMNS = ['-fdiagnostics-column-unit=byte']   # gcc >= 11: tabs count 1, as in the file

DIAG_RE = re.compile(r'^(?P<file>[^:\n]+):(?P<line>\d+):(?P<col>\d+): (?P<sev>fatal error|error|warning|note): '
                     r'(?P<msg>.*?)(?: \[(?P<flag>-W[^\]]+)\])?$')
ARITY_RE = re.compile(r"^too (?:many|few) arguments to function '([^']+)'")
ARGTYPE_RES = [
    re.compile(r"^passing argument (\d+) of '([^']+)'"),
    re.compile(r"^incompatible type for argument (\d+) of '([^']+)'"),
]
classify_conflict = prep.classify_conflict


def stem_macro(stem):
    return 'PS2_UNIT_' + re.sub(r'[^A-Za-z0-9_]', '_', stem)


def units(root):
    root = Path(root)
    files = sorted((root/'src/game').rglob('*.c')) + sorted((root/'pc').glob('*.c'))
    return [f.relative_to(root).as_posix() for f in files]


def pick_arch(cc='gcc'):
    """-m32 when the compiler and the C library can build for it (multilib: gcc-multilib + 32-bit libc headers), else -m64."""
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp)/'probe.c'
        src.write_text('#include <stdlib.h>\n#include <math.h>\nint probe(void) { return (int)sizeof(size_t); }\n')
        r = subprocess.run([cc, '-m32', '-c', str(src), '-o', str(Path(tmp)/'probe.o')],
                           capture_output=True, text=True)
        return '-m32' if r.returncode == 0 else '-m64'


def command(rel, arch, protos, cc='gcc', path=None):
    """gcc's command for unit `rel` (compiling `path`, its scratch copy, when given)."""
    unit = rel != '<unit>.c'
    cmd = [cc, '-std=c89', arch, '-DTARGET_PC', '-D' + (stem_macro(Path(rel).stem) if unit else 'PS2_UNIT_<stem>')]
    if protos:
        cmd += ['-include', protos]
    cmd += ['-Iinclude', '-Isrc']
    if path:
        cmd += ['-iquote', Path(rel).parent.as_posix() if unit else '<unit dir>']
    cmd += ['-fsyntax-only', '-fno-diagnostics-show-caret', '-fdiagnostics-color=never'] + COLUMNS + WARNINGS
    return cmd + [path or rel]


def arch_argv(argv):
    """`--arch -m64` -> `--arch=-m64` (argparse would read -m64 as an option of its own)."""
    argv = list(argv)
    for i in range(len(argv) - 1):
        if argv[i] == '--arch' and argv[i + 1] in ('-m32', '-m64'):
            argv[i:i + 2] = ['--arch=' + argv[i + 1]]
            break
    return argv


def kind_of(msg, flag):
    if flag:
        return flag
    k = re.sub(r" \{aka '[^']*'\}", '', msg)
    k = re.sub(r"'[^']*'", "'X'", k)
    k = re.sub(r'"[^"]*"', '"X"', k)
    return re.sub(r'\b\d+\b', 'N', k)


def parse_output(text):
    """gcc stderr -> list of diagnostics (dicts); notes are attached to the diagnostic they follow."""
    diags = []
    for line in text.splitlines():
        m = DIAG_RE.match(line)
        if not m:
            continue
        d = {'file': m['file'], 'line': int(m['line']), 'col': int(m['col']), 'severity': m['sev'],
             'message': m['msg'], 'flag': m['flag'] or ''}
        if d['severity'] == 'note':
            if diags:
                diags[-1].setdefault('notes', []).append(
                    {'file': d['file'], 'line': d['line'], 'message': d['message']})
            continue
        if d['severity'] == 'fatal error':
            d['severity'] = 'error'
        d['kind'] = kind_of(d['message'], d['flag'])
        diags.append(d)
    return diags


def call_site(d):
    """A diagnostic about a call's arity or argument type: (category, function, argument) or None."""
    m = ARITY_RE.match(d['message'])
    if m:
        return 'arity', m.group(1), None
    for r in ARGTYPE_RES:
        m = r.match(d['message'])
        if m:
            return 'argument type', m.group(2), int(m.group(1))
    if d['message'].startswith('void value not ignored'):
        return 'void result used', None, None
    return None


def compile_file(root, rel, arch, protos, cc='gcc', path=None):
    """(exit status, diagnostics) of one gcc run; diagnostics in the scratch copy `path` are named `rel`."""
    env = dict(os.environ, LC_ALL='C', LANG='C')
    r = subprocess.run(command(rel, arch, protos, cc, path), cwd=root, capture_output=True, text=True, env=env)
    diags = parse_output(r.stderr)
    if path:
        for d in diags:
            for x in [d] + d.get('notes', []):
                if x['file'] == path:
                    x['file'] = rel
    return r.returncode, diags


def compile_one(root, rel, arch, protos, cc='gcc', scratch=prep.SCRATCH):
    """Without the header: the unit itself. With it: its PC view, prepared in the scratch tree."""
    if not protos:
        status, diags = compile_file(root, rel, arch, protos, cc)
        return {'unit': rel, 'exit': status, 'diagnostics': diags, 'stripped': [], 'refused': [], 'fixed': []}
    view = prep.prepare_unit(root, rel, lambda path: compile_file(root, rel, arch, protos, cc, path),
                             scratch, protos)
    return {'unit': rel, 'exit': view['exit'], 'diagnostics': view['diagnostics'], 'stripped': view['stripped'],
            'refused': view['refused'], 'fixed': view.get('fixed', [])}


def run(root=ROOT, protos=PROTOS, jobs=None, only=None, cc='gcc', arch=None, scratch=prep.SCRATCH):
    root = Path(root)
    arch = arch or pick_arch(cc)
    todo = only or units(root)
    with ThreadPoolExecutor(max_workers=jobs or os.cpu_count() or 4) as ex:
        results = list(ex.map(lambda rel: compile_one(root, rel, arch, protos, cc, scratch), todo))
    return summarize(results, arch, protos, cc, scratch)


def summarize(results, arch, protos, cc='gcc', scratch=prep.SCRATCH):
    by_kind = defaultdict(lambda: {'error': 0, 'warning': 0, 'units': set()})
    calls, conflicts, stripped, refused, fixed = [], [], [], [], []
    for r in results:
        for d in r['diagnostics']:
            k = by_kind[(d['severity'], d['kind'])]
            k[d['severity']] += 1
            k['units'].add(r['unit'])
            c = call_site(d)
            if c:
                calls.append({'unit': r['unit'], 'file': d['file'], 'line': d['line'], 'category': c[0],
                              'function': c[1], 'argument': c[2], 'message': d['message']})
        conflicts += [dict(c, unit=r['unit']) for c in prep.conflicts_of(r['diagnostics'])]
        stripped += [dict(c, unit=r['unit'], **{'class': classify_conflict(c)}) for c in r.get('stripped', [])]
        refused += [dict(c, unit=r['unit']) for c in r.get('refused', [])]
        fixed += [dict(c, unit=r['unit']) for c in r.get('fixed', [])]
    kinds = [{'severity': sev, 'kind': kind, 'count': v[sev], 'units': len(v['units'])}
             for (sev, kind), v in by_kind.items()]
    kinds.sort(key=lambda k: (k['severity'] != 'error', -k['count'], k['kind']))
    totals = {
        'units': len(results),
        'units_clean': sum(1 for r in results if not r['diagnostics']),
        'units_with_errors': sum(1 for r in results if any(d['severity'] == 'error' for d in r['diagnostics'])),
        'errors': sum(1 for r in results for d in r['diagnostics'] if d['severity'] == 'error'),
        'warnings': sum(1 for r in results for d in r['diagnostics'] if d['severity'] == 'warning'),
        'conflicting_declarations': len(conflicts),
        'stripped_declarations': len(stripped),
        'units_stripped': len({c['unit'] for c in stripped}),
        'strip_refused': len(refused),
        'fixed': dict(sorted(Counter(c['kind'] for c in fixed).items())),
        'call_sites': dict(sorted(Counter(c['category'] for c in calls).items())),
    }
    return {
        'compiler': cc, 'arch': arch, 'protos': protos or None,
        'command': ' '.join(command('<unit>.c', arch, protos, cc, f'{scratch}/<unit>.c' if protos else None)),
        'totals': totals, 'kinds': kinds,
        'call_sites': sorted(calls, key=lambda c: (c['file'], c['line'], c['message'])),
        'conflicts': sorted(conflicts, key=lambda c: (c['file'], c['line'], c['function'])),
        'stripped': sorted(stripped, key=lambda c: (c['file'], c['line'], c['col'], c['function'])),
        'strip_refused': sorted(refused, key=lambda c: (c['file'], c['line'], c['col'], c['function'])),
        'fixed': sorted(fixed, key=lambda c: (c['file'], c['line'], c['col'], c['function'], c['kind'])),
        'units': sorted(({'unit': r['unit'], 'errors': sum(d['severity'] == 'error' for d in r['diagnostics']),
                          'warnings': sum(d['severity'] == 'warning' for d in r['diagnostics']),
                          'diagnostics': r['diagnostics']} for r in results), key=lambda u: u['unit']),
    }


def text_table(res, top=40):
    t = res['totals']
    out = [f"{res['command']}",
           f"units {t['units']}: clean {t['units_clean']}, with errors {t['units_with_errors']}; "
           f"errors {t['errors']}, warnings {t['warnings']}; conflicting declarations "
           f"{t['conflicting_declarations']}; call sites {t['call_sites']}",
           f"PC view: {t['stripped_declarations']} conflicting local declarations cut in {t['units_stripped']} "
           f"units, {t['strip_refused']} not cut/fixed; 64-bit rewrites {t['fixed']}",
           '', f"{'severity':8} {'count':>6} {'units':>6}  kind"]
    for k in res['kinds'][:top]:
        out.append(f"{k['severity']:8} {k['count']:6} {k['units']:6}  {k['kind']}")
    if len(res['kinds']) > top:
        out.append(f'... {len(res["kinds"]) - top} more kinds (see --json)')
    return '\n'.join(out)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--root', default=str(ROOT))
    ap.add_argument('--no-protos', action='store_true', help='baseline: do not force-include the prototypes')
    ap.add_argument('--protos', default=PROTOS)
    ap.add_argument('--scratch', default=prep.SCRATCH, help='where the PC views go (relative to --root)')
    ap.add_argument('--cc', default='gcc')
    ap.add_argument('--arch', choices=['-m32', '-m64'],
                    help='default: -m32 if available; -m64 checks a 64-bit target')
    ap.add_argument('-j', '--jobs', type=int)
    ap.add_argument('--json', help='write the full result here')
    ap.add_argument('--top', type=int, default=40, help='kinds in the text table')
    ap.add_argument('--unit', action='append', help='only these units (repo-relative paths)')
    ap.add_argument('--strips', action='store_true',
                    help='list the local declarations cut from the PC view, and the conflicts left in it')
    args = ap.parse_args(arch_argv(sys.argv[1:] if argv is None else argv))
    protos = None if args.no_protos else args.protos
    res = run(args.root, protos, args.jobs, args.unit, args.cc, args.arch, args.scratch)
    if args.json:
        Path(args.json).write_text(json.dumps(res, indent=1, sort_keys=True) + '\n')
    print(text_table(res, args.top))
    if args.strips:
        print()
        for c in res['stripped']:
            print(f"  cut {c['file']}:{c['line']}: {c['function']}: {c['how']}: {c['class']}: "
                  f"local '{c['local_type']}' vs '{c['previous_type']}'")
        for c in res['fixed']:
            print(f"  fixed {c['file']}:{c['line']}: {c['function']}: {c['kind']}")
        for c in res['strip_refused']:
            print(f"  NOT CUT {c['file']}:{c['line']}: {c['function']}: {c['reason']}")
    return 0


if __name__ == '__main__':
    sys.exit(main())
