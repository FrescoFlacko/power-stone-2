#!/usr/bin/env python3
"""gen_globals_header.py: generate include/ps2_globals.h, one extern per game global. Stdlib only.

    python3 tools/gen_globals_header.py              write include/ps2_globals.h
    python3 tools/gen_globals_header.py --check      exit 1 if the file is missing or out of date
    python3 tools/gen_globals_header.py --stdout     print the header instead of writing it
    python3 tools/gen_globals_header.py --json F     also write the per-global result to F

A global is a symbols.txt name that a C unit under src/game declares as an object with `extern`
(file or block scope). The header declares it once, with the type every declaring unit agrees on,
when that type can be written with plain C types and the shared headers' types (include/ps2_*.h):

  - types are compared after resolving typedefs (`u8` is `unsigned char`, `typedef ModelPart Model;`
    is `ModelPart`) and object-like macros (`#define Vec3 Vec3_s4` section renames); qualifiers,
    signedness and width count; `T x[]` agrees with `T x[N]` (the header then says `[N]`);
  - a struct, union or enum defined in a shared header is that header's type; one defined in a unit
    (or another header) is unit-private, even when two units hold identical copies;
  - a declaration whose type names a shared-header type sits in an `#ifdef <GUARD>` block of that
    header's include guard: it is only seen by units that already include the header, so units
    with a local type of the same name are not disturbed. Include this header after the ps2_*.h
    headers.

Left out, and listed in the header's closing comment with the reason:
  conflict    the declaring units disagree on the type (p4-fix-conflicting-globals Task 4 unifies them)
  private     the agreed type is unit-private (a local struct/union/enum, or a non-shared header's type)
  unwritable  the agreed type cannot be spelled here (an array size that is not a constant)
  collision   some unit or header uses the name for something else (a macro, typedef, enumerator,
              function, or a non-extern definition), which a file-scope extern would break

Re-runnable: units are read with any `#include "ps2_globals.h"` skipped, and once units include the
header and drop their local externs, the current header's own declarations count as one more
declaring file for every global a src/game unit still names. Output is sorted and stable.
The preprocessor is approximated (comments, line splices, object-like #define/#undef, #if 0,
#ifdef/#ifndef/defined(), quoted includes from the file's folder, include/ and src/); function-like
macros are not expanded. Check every result by compiling the units.
"""
import argparse
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUTPUT = 'include/ps2_globals.h'
GUARD = 'PS2_GLOBALS_H'

TYPE_WORDS = {'void', 'char', 'short', 'int', 'long', 'float', 'double', 'signed', 'unsigned'}
QUALS = ('const', 'volatile')
STORAGE = {'extern', 'static', 'register', 'auto', 'typedef'}
SCALAR = {
    ('void',): 'void', ('char',): 'char', ('signed', 'char'): 'signed char',
    ('unsigned', 'char'): 'unsigned char', ('short',): 'short', ('short', 'int'): 'short',
    ('signed', 'short'): 'short', ('signed', 'short', 'int'): 'short', ('unsigned', 'short'): 'unsigned short',
    ('unsigned', 'short', 'int'): 'unsigned short', ('int',): 'int', ('signed',): 'int',
    ('signed', 'int'): 'int', ('unsigned',): 'unsigned int', ('unsigned', 'int'): 'unsigned int',
    ('long',): 'long', ('long', 'int'): 'long', ('signed', 'long'): 'long', ('signed', 'long', 'int'): 'long',
    ('unsigned', 'long'): 'unsigned long', ('unsigned', 'long', 'int'): 'unsigned long',
    ('float',): 'float', ('double',): 'double', ('long', 'double'): 'long double',
}
WORD_ORDER = ['unsigned', 'signed', 'short', 'long', 'char', 'int', 'float', 'double', 'void']
TOKEN_RE = re.compile(r'\s+|[A-Za-z_]\w*|\.?[0-9](?:[eEpP][+-]|[A-Za-z0-9_.])*|\.\.\.|->|<<|>>|'
                      r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|.')
IDENT = re.compile(r'[A-Za-z_]\w*$')


# ---------------------------------------------------------------- types
# ('s', 'unsigned char', quals)   plain C type
# ('h', name, quals)               shared-header type: a typedef name or `struct Tag`
# ('x', description, quals)        unit-private or unknown type
# ('p', target, quals)             pointer
# ('a', dim, element)              array; dim '' (unknown), a decimal string, or other text
# ('f', result, params)            function; params None for `()`, else a tuple ('...' for varargs)

def qualify(t, quals):
    if not quals:
        return t
    if t[0] in ('s', 'h', 'x', 'p'):
        return t[:2] + (tuple(sorted(set(t[2]) | set(quals))),)
    if t[0] == 'a':                     # a qualified array type qualifies its elements
        return ('a', t[1], qualify(t[2], quals))
    return t


def walk(t):
    yield t
    if t[0] == 'p':
        yield from walk(t[1])
    elif t[0] == 'a':
        yield from walk(t[2])
    elif t[0] == 'f':
        yield from walk(t[1])
        for p in t[2] or ():
            if p != '...':
                yield from walk(p)


def render(t, inner=''):
    """C spelling of type t around the declarator text inner."""
    kind = t[0]
    if kind in ('s', 'h', 'x'):
        base = ' '.join(list(t[2]) + [t[1]])
        return base + (' ' + inner if inner else '')
    if kind == 'p':
        q = ''.join(' ' + x for x in t[2])
        return render(t[1], '*' + q.strip() + (' ' if q and inner else '') + inner)
    if inner.startswith('*'):
        inner = '(' + inner + ')'
    if kind == 'a':
        return render(t[2], inner + '[' + t[1] + ']')
    params = t[2]
    text = '' if params is None else 'void' if not params else \
        ', '.join('...' if p == '...' else render(p) for p in params)
    return render(t[1], inner + '(' + text + ')')


def describe(t):
    return render(t, '@').replace(' @', '').replace('@', '')


def compatible(a, b):
    """C composite-type compatibility, as far as linking one global goes."""
    if a == b:
        return True
    if a[0] == b[0] == 'a':
        return (a[1] == '' or b[1] == '' or a[1] == b[1]) and compatible(a[2], b[2])
    return False


def composite(a, b):
    if a[0] == 'a' and b[0] == 'a':
        return ('a', a[1] or b[1], composite(a[2], b[2]))
    return a


# ---------------------------------------------------------------- preprocessing
def strip_comments(text):
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if c == '/' and text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(' ' + '\n' * text.count('\n', i, j))
            i = j
        elif c == '/' and text.startswith('//', i):
            j = text.find('\n', i)
            i = n if j < 0 else j
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c and text[j] != '\n':
                j += 2 if text[j] == '\\' else 1
            out.append(text[i:j + 1])
            i = j + 1
        else:
            out.append(c)
            i += 1
    return ''.join(out)


class Source:
    """A file's tokens, after the preprocessor subset, each tagged with the file it came from."""

    def __init__(self, root, skip_includes=(OUTPUT,)):
        self.root = Path(root)
        self.skip = {(self.root / s).resolve() for s in skip_includes}
        self.macros = {}            # name -> replacement tokens (object-like)
        self.function_macros = set()
        self.macro_origin = {}      # name -> file of its last #define
        self.toks = []              # (token, file)
        self.seen = set()

    def find_include(self, name, here):
        for d in (here.parent, self.root / 'include', self.root / 'src'):
            p = (d / name).resolve()
            if p.is_file():
                return p
        return None

    def rel(self, path):
        try:
            return Path(path).resolve().relative_to(self.root.resolve()).as_posix()
        except ValueError:
            return str(path)

    def expand(self, t, origin, depth=0):
        if depth > 20 or t not in self.macros:
            return [(t, origin)]
        out = []
        for u in self.macros[t]:
            out.extend([(u, origin)] if u == t else self.expand(u, origin, depth + 1))
        return out

    def read(self, path):
        path = Path(path).resolve()
        if path in self.seen or path in self.skip:
            return
        self.seen.add(path)
        origin = self.rel(path)
        text = strip_comments(path.read_text(encoding='latin-1').replace('\\\r\n', '').replace('\\\n', ''))
        skip = []                   # one entry per open conditional: True = skipping this branch
        for line in text.split('\n'):
            s = line.strip()
            if s.startswith('#'):
                m = re.match(r'(\w+)\s*(.*)$', s[1:].strip())
                if not m:
                    continue
                kw, rest = m[1], m[2].strip()
                if kw in ('if', 'ifdef', 'ifndef'):
                    if any(skip):
                        skip.append(True)
                    elif kw == 'ifdef':
                        skip.append(not rest or rest.split()[0] not in self.macros
                                    and rest.split()[0] not in self.function_macros)
                    elif kw == 'ifndef':
                        skip.append(bool(rest) and (rest.split()[0] in self.macros
                                                    or rest.split()[0] in self.function_macros))
                    else:
                        r = rest.replace('(', ' ').replace(')', ' ').split()
                        if r == ['0']:
                            skip.append(True)
                        elif r[:1] == ['defined'] and len(r) == 2:
                            skip.append(r[1] not in self.macros)
                        elif r[:2] == ['!', 'defined'] and len(r) == 3:
                            skip.append(r[2] in self.macros)
                        elif r[:1] == ['!defined'] and len(r) == 2:
                            skip.append(r[1] in self.macros)
                        else:
                            skip.append(False)
                elif kw == 'else' and skip:
                    skip[-1] = True if any(skip[:-1]) else not skip[-1]
                elif kw == 'elif' and skip:
                    skip[-1] = True
                elif kw == 'endif' and skip:
                    skip.pop()
                elif any(skip):
                    continue
                elif kw == 'define':
                    mm = re.match(r'([A-Za-z_]\w*)(\(?)\s*(.*)$', rest)
                    if mm:
                        self.macro_origin[mm[1]] = origin
                        if mm[2]:
                            self.macros.pop(mm[1], None)
                            self.function_macros.add(mm[1])
                        else:
                            self.function_macros.discard(mm[1])
                            self.macros[mm[1]] = [t for t in TOKEN_RE.findall(mm[3]) if not t.isspace()]
                elif kw == 'undef':
                    name = rest.split()[0] if rest else ''
                    self.macros.pop(name, None)
                    self.function_macros.discard(name)
                elif kw == 'include':
                    mm = re.match(r'"([^"]+)"', rest)
                    if mm:
                        p = self.find_include(mm[1], path)
                        if p:
                            self.read(p)
                continue
            if any(skip):
                continue
            for t in TOKEN_RE.findall(line):
                if not t.isspace():
                    self.toks.extend(self.expand(t, origin) if t in self.macros else [(t, origin)])


# ---------------------------------------------------------------- declarations
def match_close(toks, i):
    o = toks[i]
    c = {'(': ')', '[': ']', '{': '}'}[o]
    d = 0
    for j in range(i, len(toks)):
        if toks[j] == o:
            d += 1
        elif toks[j] == c:
            d -= 1
            if d == 0:
                return j
    return len(toks) - 1


def split_top(toks, sep=','):
    parts, cur, d = [], [], 0
    for t in toks:
        if t in '({[':
            d += 1
        elif t in ')}]':
            d -= 1
        if t == sep and d == 0:
            parts.append(cur)
            cur = []
        else:
            cur.append(t)
    parts.append(cur)
    return parts


def eval_dim(toks):
    s = ' '.join(toks)
    if not toks:
        return ''
    bare = re.sub(r'0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*', '', s)
    if re.fullmatch(r'[\w\s+\-*/()<>]*', s) and not re.search(r'[A-Za-z_]', bare):
        try:
            return str(int(eval(re.sub(r'(0[xX][0-9a-fA-F]+|\d+)[uUlL]+', r'\1', s),
                                {'__builtins__': {}}, {})))
        except Exception:      # noqa: BLE001  (any non-constant expression stays text)
            pass
    return s


class Scope:
    """Typedefs, tags and the declarations of one translation unit, in order."""

    def __init__(self, shared):
        self.shared = shared        # file -> bool: a shared header (include/ps2_*.h)
        self.typedefs = {}          # name -> type
        self.tags = {}              # 'struct X' -> type
        self.aliases = {}           # header aggregate id -> its typedef name
        self.homes = {}             # header type name -> file that defines it
        self.ordinary = []          # (name, kind, origin): file-scope names other than extern objects
        self.anonymous = defaultdict(int)   # header file -> untagged aggregates seen so far

    def is_shared(self, origin):
        return self.shared(origin)

    def specifier(self, toks, origin):
        quals, words, base, i = set(), [], None, 0
        while i < len(toks):
            t = toks[i]
            if t in QUALS:
                quals.add(t)
            elif t in STORAGE:
                pass
            elif t in TYPE_WORDS and base is None:
                words.append(t)
            elif t in ('struct', 'union', 'enum') and base is None and not words:
                kind, tag = t, None
                i += 1
                if i < len(toks) and IDENT.match(toks[i]):
                    tag = toks[i]
                    i += 1
                if i < len(toks) and toks[i] == '{':
                    j = match_close(toks, i)
                    base = self.aggregate(kind, tag, toks[i + 1:j], origin)
                    i = j + 1
                else:
                    key = '%s %s' % (kind, tag)
                    base = self.tags.get(key) or ('x', '%s %s?' % (kind, tag), ())
                continue
            elif IDENT.match(t) and base is None and not words and t in self.typedefs:
                base = self.typedefs[t]
            elif IDENT.match(t) and base is None and not words and \
                    i + 1 < len(toks) and re.match(r'[A-Za-z_*(]', toks[i + 1]):
                base = ('x', '?' + t, ())   # a typedef name this scan does not know
            else:
                break
            i += 1
        if base is None:
            ws = tuple(sorted(words, key=WORD_ORDER.index)) if words else ('int',)
            base = ('s', SCALAR.get(ws, ' '.join(ws)), ())
        return qualify(base, sorted(quals)), i

    def aggregate(self, kind, tag, body, origin):
        if kind == 'enum':
            for part in split_top(body):
                if part and IDENT.match(part[0]):
                    self.ordinary.append((part[0], 'enumerator', origin))
            members = 'enum'
        else:
            out = []
            for decl in split_top(body, ';'):
                if not decl:
                    continue
                base, k = self.specifier(decl, origin)
                for d in split_top(decl[k:]):
                    if ':' in d:
                        c = d.index(':')
                        nm, ty = self.declarator(d[:c], base)
                        out.append('%s:%s' % (render(ty, nm or ''), ' '.join(d[c + 1:])))
                    elif d:
                        nm, ty = self.declarator(d, base)
                        out.append(render(ty, nm or ''))
                    else:
                        out.append(describe(base))
            members = '%s{%s}' % (kind, ';'.join(out))
        if self.is_shared(origin):
            if not tag:
                self.anonymous[origin] += 1
            name = '%s %s' % (kind, tag) if tag else '%s#%s@%d' % (kind, origin, self.anonymous[origin])
            t = ('h', name, ())
            self.homes.setdefault(name, origin)
        else:
            t = ('x', members, ())
        if tag:
            self.tags['%s %s' % (kind, tag)] = t
        return t

    def declarator(self, toks, base):
        """(name or None, type) of one declarator applied to base."""
        i, ty = 0, base
        while i < len(toks) and (toks[i] == '*' or toks[i] in QUALS):
            if toks[i] == '*':
                ty = ('p', ty, ())
            else:
                ty = qualify(ty, [toks[i]]) if ty[0] == 'p' else ty
            i += 1
        rest = toks[i:]
        name, inner = None, None
        if rest and rest[0] == '(':
            j = match_close(rest, 0)
            body = rest[1:j]
            if body and (body[0] == '*' or (IDENT.match(body[0]) and body[0] not in TYPE_WORDS
                                             and body[0] not in self.typedefs and body[0] not in QUALS
                                             and body[0] not in ('struct', 'union', 'enum'))):
                inner = body
                rest = rest[j + 1:]
        elif rest and IDENT.match(rest[0]):
            name, rest = rest[0], rest[1:]
        suffixes, k = [], 0
        while k < len(rest):
            if rest[k] == '[':
                j = match_close(rest, k)
                suffixes.append(('a', eval_dim(rest[k + 1:j])))
                k = j + 1
            elif rest[k] == '(':
                j = match_close(rest, k)
                suffixes.append(('f', self.parameters(rest[k + 1:j])))
                k = j + 1
            elif rest[k] == '=':
                break
            else:
                k += 1
        for kind, value in reversed(suffixes):
            ty = ('a', value, ty) if kind == 'a' else ('f', ty, value)
        if inner is not None:
            return self.declarator(inner, ty)
        return name, ty

    def parameters(self, toks):
        if not toks:
            return None
        if toks == ['void']:
            return ()
        out = []
        for part in split_top(toks):
            if part == ['...']:
                out.append('...')
                continue
            base, k = self.specifier(part, '')
            _, ty = self.declarator(part[k:], base)
            if ty[0] == 'a':                    # parameter adjustments
                ty = ('p', ty[2], ())
            elif ty[0] == 'f':
                ty = ('p', ty, ())
            out.append(ty)
        return tuple(out)

    def declare(self, stmt, origin, file_scope):
        """[(name, type)] of the extern object declarations in one statement; records the rest."""
        if not stmt:
            return []
        is_typedef = 'typedef' in stmt[:1]
        is_extern = 'extern' in stmt[:3]
        base, k = self.specifier(stmt, origin)
        out = []
        for d in split_top(stmt[k:]):
            if not d:
                continue
            nm, ty = self.declarator(d, base)
            if not nm:
                continue
            if is_typedef:
                self.typedefs[nm] = ty
                if ty[0] == 'h' and not ty[2] and ty[1].startswith(('struct', 'union', 'enum')):
                    self.aliases.setdefault(ty[1], nm)   # `typedef struct [Tag] {...} Name;`
                if self.is_shared(origin):
                    self.homes.setdefault(nm, origin)
                if file_scope:
                    self.ordinary.append((nm, 'typedef', origin))
            elif is_extern and ty[0] != 'f':
                out.append((nm, ty))
            elif file_scope:
                self.ordinary.append((nm, 'function' if ty[0] == 'f' else 'definition', origin))
        return out

    def canon(self, t):
        """Header aggregates by their typedef name; typedefs already resolved."""
        if t[0] == 'h':
            return ('h', self.aliases.get(t[1], t[1]), t[2])
        if t[0] == 'p':
            return ('p', self.canon(t[1]), t[2])
        if t[0] == 'a':
            return ('a', t[1], self.canon(t[2]))
        if t[0] == 'f':
            return ('f', self.canon(t[1]), None if t[2] is None else
                    tuple(p if p == '...' else self.canon(p) for p in t[2]))
        return t


def statements(toks):
    """Yield (statement tokens, origin, file scope?) for file-scope declarations and function-body
    `extern`/`typedef` statements. A function definition yields its declarator as a statement."""
    i, n = 0, len(toks)
    while i < n:
        stmt, origin, depth = [], toks[i][1], 0
        while i < n:
            t = toks[i][0]
            if t in '([':
                depth += 1
            elif t in ')]':
                depth -= 1
            elif t == '{' and depth == 0:
                prev = [x[0] for x in stmt]
                aggregate = prev and (prev[-1] in ('struct', 'union', 'enum') or
                                      len(prev) > 1 and prev[-2] in ('struct', 'union', 'enum'))
                j = i + match_close([x[0] for x in toks[i:]], 0)
                if aggregate or '=' in prev:
                    stmt.extend(toks[i:j + 1])
                    i = j + 1
                    continue
                if stmt:
                    yield [x[0] for x in stmt] + [';'], origin, True
                yield from body_statements(toks[i + 1:j])
                stmt, i = [], j + 1
                break
            elif t == ';' and depth == 0:
                i += 1
                break
            stmt.append(toks[i])
            i += 1
        if stmt:
            yield [x[0] for x in stmt], origin, True


def body_statements(toks):
    """`extern` and `typedef` statements inside a function body (block scope)."""
    i, n, start = 0, len(toks), True
    while i < n:
        t = toks[i][0]
        if start and t in ('extern', 'typedef'):
            j, d = i, 0
            while j < n:
                u = toks[j][0]
                if u in '({[':
                    d += 1
                elif u in ')}]':
                    d -= 1
                elif u == ';' and d == 0:
                    break
                j += 1
            yield [x[0] for x in toks[i:j]], toks[i][1], False
            i, start = j + 1, True
            continue
        start = t in (';', '{', '}')
        i += 1


# ---------------------------------------------------------------- the scan
def shared_headers(root):
    return sorted(p for p in (Path(root) / 'include').glob('ps2_*.h') if p.name != Path(OUTPUT).name)


def header_guard(path):
    text = strip_comments(Path(path).read_text(encoding='latin-1'))
    m = re.search(r'^\s*#\s*ifndef\s+(\w+)\s*\n\s*#\s*define\s+\1\b', text, re.M)
    return m[1] if m else None


def load_symbols(root):
    names = set()
    for line in (Path(root) / 'symbols.txt').read_text(encoding='latin-1').splitlines():
        f = line.split()
        if len(f) == 2 and not line.startswith('#'):
            names.add(f[1])
    return names


def unit_files(root):
    base = Path(root) / 'src' / 'game'
    return sorted(p for p in base.rglob('*.c') if p.is_file())


def parse(root, path=None, prelude=(), skip=(OUTPUT,)):
    """(Scope, Source) of one file read after the prelude files."""
    root = Path(root)
    shared_files = {p.resolve().relative_to(root.resolve()).as_posix() for p in shared_headers(root)}
    src = Source(root, skip)
    for p in prelude:
        src.read(p)
    if path is not None:
        src.read(path)
    scope = Scope(lambda origin: origin in shared_files)
    decls = []
    for stmt, origin, file_scope in statements(src.toks):
        for nm, ty in scope.declare(stmt, origin, file_scope):
            decls.append((nm, ty, origin))
    return scope, src, decls


def scan(root=ROOT):
    """The per-global result: {name: dict(status, type, reason, files)} and the header table."""
    root = Path(root)
    symbols = load_symbols(root)
    decls = defaultdict(list)           # name -> [(file, canonical type)]
    homes, collisions, used = {}, defaultdict(set), set()
    for path in unit_files(root):
        rel = path.relative_to(root).as_posix()
        scope, src, found = parse(root, path)
        homes.update(scope.homes)
        for nm, ty, origin in found:
            if nm in symbols and origin == rel:
                decls[nm].append((rel, scope.canon(ty)))
        for nm, kind, origin in scope.ordinary:
            if nm in symbols:
                collisions[nm].add('%s %s' % (origin, kind))
        for nm in set(src.macros) | src.function_macros:
            if nm in symbols:
                collisions[nm].add('%s macro' % src.macro_origin.get(nm, rel))
        used.update(t for t, origin in src.toks if origin == rel and t in symbols)
    # The current header counts as one more declaring file for globals the units still name.
    current = root / OUTPUT
    if current.is_file():
        scope, _, found = parse(root, current, prelude=shared_headers(root), skip=())
        homes.update(scope.homes)
        for nm, ty, origin in found:
            if nm in used and origin == OUTPUT:
                decls[nm].append((OUTPUT, scope.canon(ty)))
    result = {}
    for nm in sorted(decls):
        files = sorted({f for f, _ in decls[nm]})
        types = sorted({t for _, t in decls[nm]}, key=repr)
        agreed = types[0]
        for t in types[1:]:
            if not compatible(agreed, t):
                agreed = None
                break
            agreed = composite(agreed, t)
        entry = dict(files=files)
        if agreed is None:
            spelled = defaultdict(list)
            for f, t in decls[nm]:
                spelled[describe(t)].append(f)
            entry.update(status='conflict', reason='%d types in %d files' % (len(spelled), len(files)),
                         types={k: sorted(set(v)) for k, v in sorted(spelled.items())})
        elif collisions.get(nm):
            entry.update(status='collision', type=describe(agreed), reason='; '.join(sorted(collisions[nm])))
        else:
            private = [t for t in walk(agreed) if t[0] == 'x']
            dims = [t[1] for t in walk(agreed) if t[0] == 'a' and t[1] and not t[1].isdigit()]
            if private:
                entry.update(status='private', type=describe(agreed), reason=describe(private[0]))
            elif dims:
                entry.update(status='unwritable', type=describe(agreed), reason='array size %s' % dims[0])
            else:
                needs = sorted({homes.get(t[1], '?') for t in walk(agreed) if t[0] == 'h'})
                entry.update(status='ok', type=describe(agreed), decl=render(agreed, nm), headers=needs)
        result[nm] = entry
    return result


def guards_needed(headers, root):
    """Include guards to test for a declaration needing these headers (those implied by
    another's own includes dropped), sorted."""
    root = Path(root)
    includes = {}
    for h in headers:
        text = strip_comments((root / h).read_text(encoding='latin-1'))
        includes[h] = {'include/' + m for m in re.findall(r'^\s*#\s*include\s*"([^"]+)"', text, re.M)}

    def closure(h, seen=None):
        seen = set() if seen is None else seen
        for i in includes.get(h, ()):
            if i not in seen:
                seen.add(i)
                if i not in includes and (root / i).is_file():
                    t = strip_comments((root / i).read_text(encoding='latin-1'))
                    includes[i] = {'include/' + m for m in re.findall(r'^\s*#\s*include\s*"([^"]+)"', t, re.M)}
                closure(i, seen)
        return seen
    keep = [h for h in headers if not any(h in closure(o) for o in headers if o != h)]
    return sorted(header_guard(root / h) for h in keep)


def generate(root=ROOT):
    root = Path(root)
    result = scan(root)
    blocks = defaultdict(list)
    for nm, e in result.items():
        if e['status'] == 'ok':
            blocks[tuple(guards_needed(e['headers'], root))].append((nm, 'extern %s;' % e['decl']))
    left = defaultdict(list)
    for nm, e in result.items():
        if e['status'] != 'ok':
            left[e['status']].append((nm, e))
    ok = sum(len(v) for v in blocks.values())
    lines = [
        '/*',
        ' * ps2_globals.h - one extern declaration per game global (symbols.txt names that the',
        ' * src/game units declare), with the type every declaring unit agrees on.',
        ' *',
        ' * GENERATED by tools/gen_globals_header.py: do not edit; re-run it after changing an extern',
        ' * in src/game or a type in include/ps2_*.h.',
        ' *',
        ' * C89 / SHC 5.x. A declaration whose type comes from a ps2_*.h header is inside that',
        " * header's include guard: include this header after the ps2_*.h headers a unit uses.",
        ' * build.sh does not count these externs as uses (tools/linkdefs.py): a global still gets',
        ' * its linker define from the units that name it.',
        ' *',
        ' * %d globals declared here, %d left out (listed at the end).' % (ok, sum(len(v) for v in left.values())),
        ' */',
        '#ifndef %s' % GUARD,
        '#define %s' % GUARD,
        '',
    ]
    for guards in sorted(blocks, key=lambda g: (len(g), g)):
        if guards:
            lines.append('#if ' + ' && '.join('defined(%s)' % g for g in guards) if len(guards) > 1
                         else '#ifdef ' + guards[0])
        lines.extend(d for _, d in sorted(blocks[guards]))
        if guards:
            lines.append('#endif /* %s */' % ' && '.join(guards))
        lines.append('')
    reasons = {
        'conflict': 'declared with different types (p4-fix-conflicting-globals Task 4)',
        'private': 'type is unit-private (local struct/union/enum or a non-shared header type)',
        'unwritable': 'type has a non-constant array size',
        'collision': 'name is also a macro, typedef, enumerator, function or definition',
    }
    if left:
        lines.append('/*')
        lines.append(' * Not declared here (keep their local externs):')
        for status in ('conflict', 'private', 'unwritable', 'collision'):
            if not left.get(status):
                continue
            lines.append(' *')
            lines.append(' * %s: %s, %d' % (status, reasons[status], len(left[status])))
            for nm, e in sorted(left[status]):
                lines.append(' *   %s' % nm)
        lines.append(' */')
        lines.append('')
    lines.append('#endif /* %s */' % GUARD)
    return '\n'.join(lines) + '\n', result


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split('\n\n', 1)[0])
    parser.add_argument('--root', type=Path, default=ROOT)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--check', action='store_true', help='exit 1 if the header is missing or out of date')
    mode.add_argument('--stdout', action='store_true', help='print the header instead of writing it')
    parser.add_argument('--json', type=Path, help='write the per-global result as JSON')
    args = parser.parse_args(argv)
    text, result = generate(args.root)
    if args.json:
        args.json.write_text(json.dumps(result, indent=1, sort_keys=True) + '\n')
    out = Path(args.root) / OUTPUT
    counts = defaultdict(int)
    for e in result.values():
        counts[e['status']] += 1
    summary = 'ps2_globals.h: %d globals declared; left out: %s' % (
        counts['ok'], ', '.join('%s %d' % (k, counts[k]) for k in ('conflict', 'private', 'unwritable', 'collision')))
    if args.stdout:
        sys.stdout.write(text)
        return 0
    if args.check:
        current = out.read_text(encoding='latin-1') if out.is_file() else None
        if current != text:
            print('[ERROR] %s is %s: run python3 tools/gen_globals_header.py' %
                  (OUTPUT, 'missing' if current is None else 'out of date'), file=sys.stderr)
            return 1
        print(summary)
        return 0
    if not out.is_file() or out.read_text(encoding='latin-1') != text:
        out.write_text(text)
    print(summary)
    return 0


if __name__ == '__main__':
    sys.exit(main())
