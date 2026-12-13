#!/usr/bin/env python3
"""The PC view of a unit: a scratch copy with the local function declarations that conflict with
include/ps2_protos.h taken out, line for line.

src/ stays exactly as SHC reads it. For the host compile (tools/pc_host_check.py) every unit is copied to
build/pc/<same path>, compiled there with the prototype header, and each local declaration gcc reports as
`conflicting types for 'f'` against the header is cut from the copy; then the copy is compiled again, until no
cuttable conflict is left. The conflicts are found fresh on every run, from the current sources.

What is cut, and how:

  * a declaration statement whose declarators all conflict is replaced by
    `/* pc: declaration replaced by ps2_protos.h */` followed by as many newlines as it spanned;
  * in a statement that also declares something else (`extern int f(int), table[];`, `extern int rand(), f();`)
    only the conflicting declarators go, each replaced by `/* pc: f replaced by ps2_protos.h */`, with the commas
    that no longer separate anything blanked; the decl-specifiers and the other declarators stay;
  * other code on the same lines is left alone, so every line keeps its number and gcc's diagnostics (which the
    harness maps from build/pc/... back to src/...) point at the real source line.

Refused (left in the copy, reported with a reason): a conflict inside a definition or initialised declaration
(`{`/`}` in the statement), a statement a preprocessor directive runs through, something that does not parse as a
function declarator (function pointers, K&R definitions' parameter lists), and a conflict located in a file other
than the unit itself (a shared header).

The 64-bit build needs a few more rewrites of the copy (`fix_text` before the first compile, `fix_calls` after
each one); each keeps the line count, and each is listed in the unit's result under 'fixed':

  * a hex pp-number glued to a sign (`0x12e-0x120`, one invalid token for gcc, two for SHC) gets a space;
  * a call whose arity disagrees with the prototype (SH-4 passes arguments in registers, so the original simply
    ignored extra ones and read whatever the callee found in the rest): extra arguments are commented out
    (refused when one has a side effect), missing ones are passed as 0;
  * a call whose int and float arguments are interleaved differently from the prototype (SH-4 gives ints R4-R7
    and floats FR4-FR11 independently, so both orders compiled to the same code) is reordered by class, from
    the types of the local declaration that was cut, or failing that from the argument text;
  * the result of a function defined `void` that a caller uses (the original returned whatever R0 held) becomes
    `(f(...), 0)`, or a cast to the cut local declaration's return type when the prototype returns `void *`;
  * an array whose size goes negative because a struct with pointers is bigger on a 64-bit host
    (`char pad[300 - sizeof(T)]`) gets size 1 there: that struct's layout differs from the Dreamcast's anyway.
"""
from bisect import bisect_right
from collections import namedtuple
import os
from pathlib import Path
import re
import sys

PROTOS = 'include/ps2_protos.h'
SCRATCH = 'build/pc'
MAX_PASSES = 10
STATEMENT_NOTE = '/* pc: declaration replaced by ps2_protos.h */'

AKA = r"(?: \{aka '[^']*'\})?"
CONFLICT_RE = re.compile(r"^conflicting types for '([^']+)'(?:; have '(.*?)'" + AKA + ")?$")
PREVIOUS_RE = re.compile(r"^previous (?:declaration|definition|implicit declaration) of '([^']+)'"
                         r"(?: with type '(.*?)'" + AKA + ")?$")

SPECIFIER_START = {'extern', 'static', 'typedef', 'const', 'volatile', 'struct', 'union', 'enum', 'void', 'char',
                   'short', 'int', 'long', 'float', 'double', 'signed', 'unsigned', 'register', 'auto'}
C_KEYWORDS = SPECIFIER_START | {'return', 'if', 'else', 'while', 'for', 'do', 'switch', 'case', 'default', 'goto',
                                'break', 'continue', 'sizeof'}
QUALIFIERS = {'const', 'volatile'}
IDENT = re.compile(r'[A-Za-z_]\w*$')

Tok = namedtuple('Tok', 'start end line col text')
TOKEN = re.compile(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'|\.?\d(?:[eEpP][+-]|[\w.])*|[A-Za-z_]\w*'
                   r'|\.\.\.|\S')


# ----------------------------------------------------------------------------------------------------------------
# gcc's conflicts

def conflicts_of(diags):
    """`conflicting types` errors in parsed gcc diagnostics (pc_host_check.parse_output), with the type gcc gives
    the local declaration and the file/type of the declaration it conflicts with."""
    out = []
    for d in diags:
        m = CONFLICT_RE.match(d['message']) if d['severity'] == 'error' else None
        if not m:
            continue
        prev = next((n for n in d.get('notes', []) if PREVIOUS_RE.match(n['message'])), None)
        pm = PREVIOUS_RE.match(prev['message']) if prev else None
        out.append({'file': d['file'], 'line': d['line'], 'col': d['col'], 'function': m.group(1),
                    'local_type': m.group(2) or '', 'previous_file': prev['file'] if prev else '',
                    'previous_type': (pm.group(2) or '') if pm else '',
                    'promotion_note': any('default promotion' in n['message'] for n in d.get('notes', []))})
    return out


def classify_conflict(c):
    """Why the local declaration disagrees with the prototype (from gcc's two type strings)."""
    def split(t):
        m = re.match(r'^(.*?)\((.*)\)$', t)
        if not m:
            return t, None
        ret, inner = m.group(1).strip(), m.group(2).strip()
        if inner == '':
            return ret, None
        parts, depth, cur = [], 0, ''
        for ch in inner:
            if ch == ',' and depth == 0:
                parts.append(cur.strip())
                cur = ''
                continue
            depth += ch in '(['
            depth -= ch in ')]'
            cur += ch
        parts.append(cur.strip())
        return ret, ([] if parts == ['void'] else parts)

    lr, lp = split(c['local_type'])
    pr, pp = split(c['previous_type'])
    if lp is None and c['promotion_note']:
        return 'unprototyped, promotable parameters'
    if lp is not None and pp is not None and len(lp) != len(pp):
        return 'arity'
    if lr != pr:
        return 'return type'
    if lp is not None and pp is not None:
        diff = [(a, b) for a, b in zip(lp, pp) if a != b]
        if diff and all(b.startswith('void *') for _, b in diff) and all('*' in a for a, _ in diff):
            return 'pointer type (prototype has a void * stand-in)'
        return 'parameter type'
    return 'other'


# ----------------------------------------------------------------------------------------------------------------
# the text transform

def line_starts(text):
    return [0] + [m.end() for m in re.finditer('\n', text)]


def scan(text):
    """(tokens, directives): code tokens outside comments and preprocessor directives, and the (start, end)
    offsets of every directive (with its backslash continuations)."""
    starts = line_starts(text)
    toks, directives = [], []
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if c.isspace():
            i += 1
            continue
        if text.startswith('\\\n', i) or text.startswith('\\\r\n', i):
            i = text.index('\n', i) + 1
            continue
        if text.startswith('/*', i):
            j = text.find('*/', i + 2)
            i = n if j < 0 else j + 2
            continue
        if text.startswith('//', i):
            j = text.find('\n', i)
            i = n if j < 0 else j
            continue
        line = bisect_right(starts, i)
        if c == '#' and not text[starts[line - 1]:i].strip():
            j = i
            while True:
                k = text.find('\n', j)
                if k < 0:
                    k = n
                    break
                if text[j:k].rstrip('\r').endswith('\\'):
                    j = k + 1
                    continue
                break
            directives.append((i, k))
            i = k
            continue
        m = TOKEN.match(text, i)
        toks.append(Tok(i, m.end(), line, i - starts[line - 1] + 1, m.group()))
        i = m.end()
    return toks, directives


def find_token(toks, starts, line, col, name):
    """Index of the token `name` gcc located at line:col (byte column; any `name` on that line as a fallback)."""
    if 1 <= line <= len(starts):
        off = starts[line - 1] + col - 1
        k = bisect_right([t.start for t in toks], off) - 1
        if 0 <= k < len(toks) and toks[k].start == off and toks[k].text == name:
            return k
    hits = [k for k, t in enumerate(toks) if t.line == line and t.text == name]
    return hits[0] if len(hits) == 1 else None


def statement_bounds(toks, k):
    """(first, last) token indices of the declaration statement holding token k (last = its ';'), or a reason."""
    st = k
    while st > 0 and toks[st - 1].text not in (';', '{', '}'):
        st -= 1
    en, depth = st, 0
    while en < len(toks):
        tk = toks[en].text
        if tk in ('{', '}'):
            return None, 'part of a definition or an initialiser'
        if tk == ';' and depth == 0:
            break
        depth += tk in '(['
        depth -= tk in ')]'
        if depth < 0:
            return None, 'not a declaration'
        en += 1
    if en >= len(toks) or en < k:
        return None, 'not a declaration'
    first, second = toks[st].text, (toks[st + 1].text if st + 1 < en else '')
    if first not in SPECIFIER_START and not (IDENT.match(first) and first not in C_KEYWORDS
                                             and (second == '*' or IDENT.match(second))):
        return None, 'not a declaration'
    return (st, en), None


def declarators(toks, st, en):
    """Split the statement's tokens st..en-1 at top-level commas: [(first, last)] index ranges and the commas."""
    parts, commas, depth, cur = [], [], 0, st
    for k in range(st, en):
        tk = toks[k].text
        if tk == ',' and depth == 0:
            parts.append((cur, k - 1))
            commas.append(k)
            cur = k + 1
            continue
        depth += tk in '(['
        depth -= tk in ')]'
    parts.append((cur, en - 1))
    return parts, commas


def function_declarator(toks, part, k):
    """Start index of the function declarator for name token k inside the declarator range `part`, or None when
    k is not the name of a function declarator (a function pointer, a K&R definition's parameter list, ...)."""
    a, b = part
    if not (a <= k < b) or toks[k + 1].text != '(':
        return None
    depth, q = 0, k + 1
    while q <= b:
        depth += toks[q].text in '(['
        depth -= toks[q].text in ')]'
        if depth == 0:
            break
        q += 1
    if q > b:
        return None
    depth = 0
    for t in toks[q + 1:b + 1]:
        depth += t.text in '(['
        depth -= t.text in ')]'
        if depth <= 0 and t.text not in ('(', ')', '[', ']'):
            return None
    s = k
    while s > a and (toks[s - 1].text in ('*', '(')
                     or (toks[s - 1].text in QUALIFIERS and s - 2 >= a and toks[s - 2].text == '*')):
        s -= 1
    return s


def blank(text, start, end, note=''):
    """Replacement for text[start:end]: `note`, then the newlines it held (spaces if there is no note)."""
    nl = text.count('\n', start, end)
    if note:
        return note + '\n' * nl
    return ''.join(ch if ch == '\n' else ' ' for ch in text[start:end])


def strip_declarations(text, targets):
    """Cut the declarators named by `targets` ([{'line', 'col', 'function', ...}], gcc's locations) from `text`.

    Returns (new text, done, refused): done/refused are the targets with 'how' ('statement' or 'declarator') or
    'reason' added. The new text has the same number of lines, and every untouched line is unchanged."""
    toks, directives = scan(text)
    starts = line_starts(text)
    by_statement, done, refused = {}, [], []
    for t in targets:
        k = find_token(toks, starts, t['line'], t['col'], t['function'])
        if k is None:
            refused.append(dict(t, reason=f"'{t['function']}' not found at line {t['line']}"))
            continue
        bounds, why = statement_bounds(toks, k)
        if bounds is None:
            refused.append(dict(t, reason=why))
            continue
        by_statement.setdefault(bounds, []).append((k, t))

    edits = []
    for (st, en), hits in sorted(by_statement.items()):
        parts, commas = declarators(toks, st, en)
        cut = {}
        for k, t in hits:
            p = next(i for i, (a, b) in enumerate(parts) if a <= k <= b)
            s = function_declarator(toks, parts[p], k)
            if s is None:
                refused.append(dict(t, reason='not a function declarator'))
                continue
            cut.setdefault(p, (s if p == 0 else parts[p][0], []))[1].append(t)
        if not cut:
            continue
        if len(cut) == len(parts):
            ranges = [(toks[st].start, toks[en].end, STATEMENT_NOTE)]
            how = 'statement'
        else:
            ranges = [(toks[cut[p][0]].start, toks[parts[p][1]].end,
                       f"/* pc: {cut[p][1][0]['function']} replaced by ps2_protos.h */") for p in sorted(cut)]
            kept = [i for i in range(len(parts)) if i not in cut]
            keep_commas = {commas[i - 1] for i in kept[1:]}
            ranges += [(toks[c].start, toks[c].end, '') for c in commas if c not in keep_commas]
            how = 'declarator'
        lo, hi = toks[st].start, toks[en].end
        if any(lo <= d0 < hi for d0, _ in directives):
            refused += [dict(t, reason='a preprocessor directive runs through the declaration')
                        for p in cut for t in cut[p][1]]
            continue
        edits += ranges
        done += [dict(t, how=how) for p in sorted(cut) for t in cut[p][1]]

    out, pos = [], 0
    for start, end, note in sorted(edits):
        out += [text[pos:start], blank(text, start, end, note)]
        pos = end
    out.append(text[pos:])
    return ''.join(out), done, refused


# ----------------------------------------------------------------------------------------------------------------
# 64-bit rewrites: pp-numbers, call sites, negative pads

HEX_SIGN = re.compile(r'0[xX][0-9a-fA-F]*[eE](?=[+-])')
TOO_MANY_RE = re.compile(r"^too many arguments to function '([^']+)'")
TOO_FEW_RE = re.compile(r"^too few arguments to function '([^']+)'")
VOID_RE = re.compile(r'^void value not ignored as it ought to be$')
ARGTYPE_RE = re.compile(r"^incompatible type for argument (\d+) of '([^']+)'")
ARRAY_RE = re.compile(r"^size of array '([^']+)' is too large$")
SIDE_EFFECT = re.compile(r'\+\+|--|[^=!<>]=[^=]|^=[^=]|\w\s*\(')
FLOAT_WORDS = {'float', 'double'}


def fix_text(text):
    """Rewrites needed before gcc can tokenize the unit: `0x12e-0x120` -> `0x12e -0x120`. (new text, fixes)"""
    toks, _ = scan(text)
    edits, fixed = [], []
    for t in toks:
        m = HEX_SIGN.match(t.text)
        if m and m.end() < len(t.text):
            edits.append((t.start + m.end(), t.start + m.end(), ' '))
            fixed.append({'line': t.line, 'col': t.col, 'kind': 'pp-number', 'function': t.text})
    return apply_edits(text, edits), fixed


def apply_edits(text, edits):
    out, pos = [], 0
    for start, end, rep in sorted(edits):
        out += [text[pos:start], rep]
        pos = end
    out.append(text[pos:])
    return ''.join(out)


def split_params(inner):
    """'int a, float (*f)(int, int)' -> ['int a', 'float (*f)(int, int)'] ([] for '' and 'void')."""
    parts, depth, cur = [], 0, ''
    for ch in inner:
        if ch == ',' and depth == 0:
            parts.append(cur.strip())
            cur = ''
            continue
        depth += ch in '(['
        depth -= ch in ')]'
        cur += ch
    if cur.strip():
        parts.append(cur.strip())
    return [] if parts in ([], ['void']) else parts


def header_protos(path):
    """{name: (return text, [parameter texts], variadic)} from the generated one-line prototypes."""
    out = {}
    for line in Path(path).read_text().splitlines():
        m = re.match(r'^(?!#|/\*)(.*?\b)(\w+)\((.*)\);$', line)
        if m:
            params = split_params(m.group(3))
            out[m.group(2)] = (m.group(1).strip(), [p for p in params if p != '...'], '...' in params)
    return out


def type_class(t):
    """'float' for a float/double passed by value (SH-4 FR register), 'int' for anything else."""
    t = re.sub(r'\b(const|volatile|register)\b', '', t)
    if '*' in t or '(' in t or '[' in t:
        return 'int'
    return 'float' if set(re.findall(r'\w+', t)) & FLOAT_WORDS else 'int'


def arg_class(text):
    """Guess an argument's register class from its text (no local declaration to go by)."""
    s = text.strip()
    if re.match(r'^-?\(?\s*(\d+\.\d*|\.\d+|\d+\.?\d*[eE][+-]?\d+)[fF]?\b', s) or re.match(r'^\(\s*(float|double)\s*\)', s):
        return 'float'
    if s.startswith('&') or re.match(r'^-?(0[xX][0-9a-fA-F]+|\d+)[uUlL]*$', s):
        return 'int'
    return None


def call_at(toks, k):
    """For name token k followed by '(': (index of '(', index of ')', [(first, last) of each argument])."""
    if k + 1 >= len(toks) or toks[k + 1].text != '(':
        return None
    depth, q, cur, args = 0, k + 1, k + 2, []
    while q < len(toks):
        tk = toks[q].text
        if tk in '([{':
            depth += 1
        elif tk in ')]}':
            depth -= 1
            if depth == 0:
                if cur <= q - 1:
                    args.append((cur, q - 1))
                return k + 1, q, args
        elif tk == ',' and depth == 1:
            args.append((cur, q - 1))
            cur = q + 1
        q += 1
    return None


def enclosing_call(toks, k, name):
    """The call of `name` whose argument list holds token k: (name index, call_at(...)) or None."""
    for j in range(k, -1, -1):
        if toks[j].text == name:
            c = call_at(toks, j)
            if c and c[0] < k <= c[1]:
                return j, c
    return None


def fix_calls(text, diags, rel, protos, locals_=None):
    """Rewrite the call sites gcc reported (see the module docstring). Returns (new text, fixed, refused)."""
    toks, _ = scan(text)
    starts = line_starts(text)
    offsets = [t.start for t in toks]
    locals_ = locals_ or {}
    jobs = {}   # name token index -> {'kind', 'function', 'args': {argument numbers}, 'diag'}
    fixed, refused = [], []

    def token_at(d):
        if not (1 <= d['line'] <= len(starts)):
            return None
        off = starts[d['line'] - 1] + d['col'] - 1
        k = bisect_right(offsets, off) - 1
        return k if 0 <= k < len(toks) and toks[k].start == off else None

    for d in diags:
        if d['severity'] != 'error' or d['file'] != rel:
            continue
        msg = d['message']
        k = token_at(d)
        m = TOO_MANY_RE.match(msg) or TOO_FEW_RE.match(msg)
        if m:
            kind = 'too many' if msg.startswith('too many') else 'too few'
            if k is None or toks[k].text != m.group(1):
                refused.append(dict(d, function=m.group(1), reason='call not found'))
                continue
            jobs.setdefault(k, {'kind': kind, 'function': m.group(1), 'diag': d})
            continue
        if VOID_RE.match(msg):
            while k is not None and k < len(toks) and toks[k].text in ('=', '*', '(', '!', '-'):
                k += 1
            if k is None or k >= len(toks) or not IDENT.match(toks[k].text) or not call_at(toks, k):
                refused.append(dict(d, function='', reason='void call not found'))
                continue
            jobs.setdefault(k, {'kind': 'void result', 'function': toks[k].text, 'diag': d})
            continue
        m = ARGTYPE_RE.match(msg)
        if m:
            name = m.group(2)
            hit = enclosing_call(toks, k, name) if k is not None else None
            if hit is None:
                refused.append(dict(d, function=name, reason='call not found'))
                continue
            jobs.setdefault(hit[0], {'kind': 'argument order', 'function': name, 'diag': d})
            continue
        m = ARRAY_RE.match(msg)
        if m and k is not None:
            # gcc points at the declarator name; the size is the next [...]
            j = k if toks[k].text == m.group(1) else next(
                (i for i in range(k, min(k + 8, len(toks))) if toks[i].text == m.group(1)), None)
            if j is not None and j + 1 < len(toks) and toks[j + 1].text == '[':
                jobs.setdefault(j, {'kind': 'negative pad', 'function': m.group(1), 'diag': d})
            else:
                refused.append(dict(d, function=m.group(1), reason='array not found'))

    edits, spans = [], []
    for k in sorted(jobs):
        job = jobs[k]
        d, name = job['diag'], job['function']
        where = {'file': d['file'], 'line': d['line'], 'col': d['col'], 'function': name, 'kind': job['kind']}
        if job['kind'] == 'negative pad':
            depth, q = 0, k + 1
            while q < len(toks):
                depth += toks[q].text == '['
                depth -= toks[q].text == ']'
                if depth == 0:
                    break
                q += 1
            lo, hi = toks[k + 2].start, toks[q - 1].end
            if any(a < hi and lo < b for a, b in spans):
                continue
            expr = text[lo:hi]
            edits.append((lo, hi, f'((long)({expr}) > 0 ? ({expr}) : 1)'))
            spans.append((lo, hi))
            fixed.append(where)
            continue
        c = call_at(toks, k)
        if not c:
            refused.append(dict(where, reason='call not found'))
            continue
        lp, rp, args = c
        lo, hi = toks[k].start, toks[rp].end
        if any(a < hi and lo < b for a, b in spans):
            continue    # nested in a call fixed in this pass: the next pass sees it again
        proto = protos.get(name)
        if job['kind'] == 'void result':
            ret = proto[0] if proto else 'void'
            local_ret = locals_.get(name, ('', None))[0]
            call = text[lo:hi]
            if ret == 'void':
                rep = f'({call}, 0)'
            elif local_ret and '*' in local_ret:
                rep = f'(({local_ret}){call})'
            else:
                refused.append(dict(where, reason=f'returns {ret!r}, no local type to cast to'))
                continue
            edits.append((lo, hi, rep))
            spans.append((lo, hi))
            fixed.append(where)
            continue
        if proto is None:
            refused.append(dict(where, reason='no prototype in the header'))
            continue
        nparams = len(proto[1])
        if job['kind'] == 'too many':
            extra = args[nparams:]
            if not extra:
                refused.append(dict(where, reason='argument count unclear (macro?)'))
                continue
            dropped = text[toks[extra[0][0]].start:toks[extra[-1][1]].end]
            if SIDE_EFFECT.search(dropped):
                refused.append(dict(where, reason=f'dropped argument has a side effect: {dropped.strip()}'))
                continue
            a = toks[args[nparams - 1][1]].end if nparams else toks[lp].end
            b = toks[rp].start
            edits.append((a, b, blank(text, a, b, '/* pc: extra argument(s) dropped */')))
        elif job['kind'] == 'too few':
            missing = nparams - len(args)
            if missing <= 0:
                refused.append(dict(where, reason='argument count unclear (macro?)'))
                continue
            sep = ', ' if args else ''
            edits.append((toks[rp].start, toks[rp].start, sep + ', '.join(['0'] * missing)
                          + ' /* pc: missing argument(s) */'))
        else:   # argument order
            want = [type_class(p) for p in proto[1]]
            local = locals_.get(name, ('', None))[1]
            if local is not None and len(local) == len(args):
                have = [type_class(p) for p in local]
                source = 'local declaration'
            else:
                have = [arg_class(text[toks[a].start:toks[b].end]) for a, b in args]
                source = 'argument text'
                if None in have:
                    # the one unknown class is whatever makes the counts agree
                    for cls in ('int', 'float'):
                        need = want.count(cls) - have.count(cls)
                        if need == have.count(None):
                            have = [cls if h is None else h for h in have]
                            break
            if len(have) != len(want) or None in have or sorted(have) != sorted(want):
                refused.append(dict(where, reason=f'argument classes {have} do not fit {want}'))
                continue
            pools = {cls: [i for i, h in enumerate(have) if h == cls] for cls in ('int', 'float')}
            order = [pools[cls].pop(0) for cls in want]
            if order == list(range(len(args))):
                refused.append(dict(where, reason='argument order already matches by class'))
                continue
            texts = [text[toks[a].start:toks[b].end] for a, b in args]
            a0, b0 = toks[args[0][0]].start, toks[args[-1][1]].end
            nl = text.count('\n', a0, b0)
            joined = ', '.join(' '.join(texts[i].split()) for i in order)
            edits.append((a0, b0, joined + '\n' * nl))
            where['source'] = source
        spans.append((lo, hi))
        fixed.append(where)
    return apply_edits(text, edits), fixed, refused


def local_signatures(stripped):
    """{function: (return text, [parameter texts] or None)} from the cut declarations' gcc types."""
    out = {}
    for c in stripped:
        m = re.match(r'^(.*?)\((.*)\)$', c.get('local_type') or '')
        if m:
            inner = m.group(2).strip()
            out[c['function']] = (m.group(1).strip(), split_params(inner) if inner else None)
    return out


# ----------------------------------------------------------------------------------------------------------------
# scratch copies

def scratch_path(root, rel, scratch=SCRATCH):
    """build/pc/<rel>; never a path under src/."""
    root = Path(root).resolve()
    path = (root/scratch/rel).resolve()
    if path == root/rel or (root/'src') in path.parents:
        raise ValueError(f'scratch copy {path} would be written under src/')
    return path


def prepare_unit(root, rel, compile_fn, scratch=SCRATCH, protos=PROTOS):
    """Write the PC view of unit `rel` to the scratch tree and compile it until nothing more can be fixed.

    compile_fn(scratch file relative to root) -> (exit status, diagnostics with file names mapped back to `rel`).
    Returns {'path', 'exit', 'diagnostics' (of the final compile), 'stripped', 'refused', 'fixed'}."""
    root = Path(root)
    path = scratch_path(root, rel, scratch)
    path.parent.mkdir(parents=True, exist_ok=True)
    text = (root/rel).read_bytes().decode('latin-1')
    old = path.read_bytes() if path.is_file() else None
    old_times = (path.stat().st_atime_ns, path.stat().st_mtime_ns) if old is not None else None
    header = Path(protos).name
    hprotos = None
    text, fixed = fix_text(text)
    for f in fixed:
        f['file'] = rel
    stripped, refused, seen, seen_calls = [], [], set(), set()
    for _ in range(MAX_PASSES):
        path.write_bytes(text.encode('latin-1'))
        status, diags = compile_fn(path.relative_to(root.resolve()).as_posix())
        targets = []
        for c in conflicts_of(diags):
            key = (c['file'], c['line'], c['col'], c['function'])
            if Path(c['previous_file']).name != header or key in seen:
                continue
            seen.add(key)
            if c['file'] != rel:
                refused.append(dict(c, reason=f"declared in {c['file']}, not in the unit"))
                continue
            targets.append(c)
        if targets:
            text, done, ref = strip_declarations(text, targets)
            stripped += done
            refused += ref
            if done:
                continue
        if status == 0 or not (root/protos).is_file():
            break
        if hprotos is None:
            hprotos = header_protos(root/protos)
        text2, done, ref = fix_calls(text, diags, rel, hprotos, local_signatures(stripped))
        for r in ref:
            key = (r['line'], r['col'], r['function'], r['reason'])
            if key not in seen_calls:
                seen_calls.add(key)
                refused.append(r)
        if not done:
            break
        fixed += done
        text = text2
    else:
        path.write_bytes(text.encode('latin-1'))
        status, diags = compile_fn(path.relative_to(root.resolve()).as_posix())
    if old is not None and path.read_bytes() == old:
        os.utime(path, ns=old_times)    # unchanged view: keep make's object up to date
    key = lambda c: (c['file'], c['line'], c['col'], c['function'])  # noqa: E731
    return {'path': path, 'exit': status, 'diagnostics': diags, 'stripped': sorted(stripped, key=key),
            'refused': sorted(refused, key=key), 'fixed': sorted(fixed, key=key)}


def main(argv=None):
    """Write the PC view of every unit (or --unit ...) under build/pc and say whether all compile."""
    import argparse
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import pc_host_check as host
    ap = argparse.ArgumentParser(description='Write the PC views (build/pc/<unit>) and compile-check them.')
    ap.add_argument('--root', default=str(Path(__file__).resolve().parents[1]))
    ap.add_argument('--arch', default='-m64', choices=['-m32', '-m64'])
    ap.add_argument('--scratch', default=SCRATCH)
    ap.add_argument('-j', '--jobs', type=int)
    ap.add_argument('--json', help='write pc_host_check\'s full result here')
    ap.add_argument('--unit', action='append', help='only these units')
    ap.add_argument('--also', action='append', default=[],
                    help='prepare these units too (e.g. SDK units that a PC build links)')
    args = ap.parse_args(host.arch_argv(sys.argv[1:] if argv is None else argv))
    todo = args.unit or (host.units(args.root) + [u for u in args.also if u not in host.units(args.root)])
    res = host.run(args.root, PROTOS, args.jobs, todo, arch=args.arch, scratch=args.scratch)
    if args.json:
        import json
        Path(args.json).parent.mkdir(parents=True, exist_ok=True)
        Path(args.json).write_text(json.dumps(res, indent=1, sort_keys=True) + '\n')
    t = res['totals']
    print(f"pc views: {t['units']} units in {args.scratch}/, {t['errors']} errors in {t['units_with_errors']} units; "
          f"{t['stripped_declarations']} declarations cut, 64-bit rewrites {t['fixed']}")
    for u in res['units']:
        for d in u['diagnostics']:
            if d['severity'] == 'error':
                print(f"{d['file']}:{d['line']}:{d['col']}: error: {d['message']}", file=sys.stderr)
    return 1 if t['errors'] else 0


if __name__ == '__main__':
    sys.exit(main())
