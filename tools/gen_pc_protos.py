#!/usr/bin/env python3
"""Generate include/ps2_protos.h: a prototype for every non-static function defined in src/game/ and src/sdk/.

    python3 tools/gen_pc_protos.py              write include/ps2_protos.h
    python3 tools/gen_pc_protos.py --check      exit 1 if the committed header is out of date
    python3 tools/gen_pc_protos.py --json F     also write the extracted signatures (and skips) as JSON

The header is for a PC (TARGET_PC) build only: everything in it sits inside `#ifdef TARGET_PC`, so SHC reads an
empty file. A PC build force-includes it (`gcc -include include/ps2_protos.h -DPS2_UNIT_<stem>`), so every call is checked against the definition's real signature.

Each definition is read the way a PC build reads it (TARGET_PC defined): comments stripped, `#if` evaluated,
object- and function-like macros expanded, the unit's `#include "..."` headers parsed for their typedefs. The
signature is then re-rendered with only C base types and struct tags, so the header needs no other header:

  * typedef names are replaced by what they stand for (u8 -> unsigned char, Vec3 -> struct Vec3, function
    pointer typedefs written out);
  * a tagged struct/union is named by its tag and forward-declared once at file scope (`struct Tag;`): a pointer
    to an incomplete type has the same ABI everywhere, whichever unit completes it;
  * a pointer whose target is an untagged (unit-private) struct/union, an enum, or a tag used as both struct
    and union in different files becomes `void *` (`const void *`); a function-pointer parameter whose own
    parameters can't be named becomes `ret (*)()` when none of them is promotable, else `void *`;
  * an untagged struct/union or enum passed or returned by value is written as `int` for an enum and gets no
    prototype for a struct (listed as skipped);
  * a K&R (old-style) definition gets its promoted parameter types (char/short -> int, float -> double),
    the only prototype compatible with such a definition;
  * ISO C library names (strcpy, memset, rand, ...) get none: the SDK runtime's versions have matching-only
    signatures, and a PC build links the host C library instead;
  * a few definitions whose signature only serves the match (PC_OVERRIDES) get the PC signature, or none.

A prototype that had to change a type (`void *`, enum -> int) is not compatible with the defining unit's own
definition, and a name the unit itself uses for a static function, object or typedef can't be redeclared: such a
prototype is hidden from those units with `#if !defined(PS2_UNIT_<stem>)`, where <stem> is the unit's file stem
(stems are unique under src/, build.sh enforces it).
"""
import argparse
import json
import os
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
HEADER = 'include/ps2_protos.h'
SOURCE_DIRS = ('src/game', 'src/sdk', 'pc')
INCLUDE_DIRS = ('include', 'src')

KEYWORDS = {
    'auto', 'break', 'case', 'char', 'const', 'continue', 'default', 'do', 'double', 'else', 'enum', 'extern',
    'float', 'for', 'goto', 'if', 'int', 'long', 'register', 'return', 'short', 'signed', 'sizeof', 'static',
    'struct', 'switch', 'typedef', 'union', 'unsigned', 'void', 'volatile', 'while',
}
STORAGE = {'typedef', 'extern', 'static', 'auto', 'register'}
QUALIFIERS = {'const', 'volatile'}
BASIC = {'void', 'char', 'short', 'int', 'long', 'float', 'double', 'signed', 'unsigned'}
# SHC spellings that carry no type information for a PC prototype.
IGNORED = {'__inline', 'inline', '__interrupt', '__entry', '__global_register', '__abs16', '__abs20', '__abs28',
           '__abs32'}
# The ISO C (C89) library. The SDK's runtime defines some of these with matching-only signatures
# (`void strcpy(int, int)`); a PC build takes them from the host C library, so no prototype is generated.
C_LIBRARY = set("""
    assert isalnum isalpha iscntrl isdigit isgraph islower isprint ispunct isspace isupper isxdigit tolower toupper
    localeconv setlocale acos asin atan atan2 cos sin tan cosh sinh tanh exp frexp ldexp log log10 modf pow sqrt
    ceil fabs floor fmod longjmp setjmp raise signal remove rename tmpfile tmpnam fclose fflush fopen freopen setbuf
    setvbuf fprintf fscanf printf scanf sprintf sscanf vfprintf vprintf vsprintf fgetc fgets fputc fputs getc
    getchar gets putc putchar puts ungetc fread fwrite fgetpos fseek fsetpos ftell rewind clearerr feof ferror
    perror atof atoi atol strtod strtol strtoul rand srand calloc free malloc realloc abort atexit exit getenv
    system bsearch qsort abs div labs ldiv mblen mbtowc wctomb mbstowcs wcstombs memcpy memmove strcpy strncpy
    strcat strncat memcmp strcmp strcoll strncmp strxfrm memchr strchr strcspn strpbrk strrchr strspn strstr
    strtok memset strerror strlen clock difftime mktime time asctime ctime gmtime localtime strftime
""".split())


class ParseError(Exception):
    pass


# ----------------------------------------------------------------------------------------------------------------
# Lexer

# Definitions whose written signature only serves the match, overridden for the PC build (None: no prototype).
# The defining unit never sees the override (it is hidden there like a stand-in).
PC_OVERRIDES = {
    # `void` in C, but it returns math_sin_radians' FR0: callers use the result as a float.
    'math_cos_radians': 'float math_cos_radians(float x);',
    # Takes a 4-byte struct by value whose tag callers never complete; callers pass (handle, status).
    'serial_line_apply_config': None,
}

PUNCT = sorted(['...', '<<=', '>>=', '->', '++', '--', '<<', '>>', '<=', '>=', '==', '!=', '&&', '||', '+=', '-=',
                '*=', '/=', '%=', '&=', '^=', '|=', '##'], key=len, reverse=True)
TOKEN_RE = re.compile(r'''
    (?P<ws>[ \t\f\v\r]+)
  | (?P<ident>[A-Za-z_$][A-Za-z0-9_$]*)
  | (?P<num>\.?[0-9](?:[eEpP][+-]|[A-Za-z0-9_.])*)
  | (?P<str>"(?:[^"\\\n]|\\.)*"?)
  | (?P<chr>'(?:[^'\\\n]|\\.)*'?)
  | (?P<punct>''' + '|'.join(re.escape(p) for p in PUNCT) + r'''|.)
''', re.X | re.S)


class Tok:
    __slots__ = ('kind', 'text', 'line', 'hide')

    def __init__(self, kind, text, line, hide=frozenset()):
        self.kind, self.text, self.line, self.hide = kind, text, line, hide

    def __repr__(self):
        return f'{self.text}@{self.line}'


def tokenize(text, line):
    out = []
    for m in TOKEN_RE.finditer(text):
        kind = m.lastgroup
        if kind != 'ws':
            out.append(Tok(kind, m.group(), line))
    return out


def strip_comments(text):
    """Comments become a space (newlines kept); strings and character constants are left alone."""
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
            out.append(' ')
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


def logical_lines(text):
    """(line number, text) per logical line: backslash-newline joined, comments removed."""
    text = strip_comments(text.replace('\r\n', '\n'))
    lines, buf, start = [], [], None
    for no, raw in enumerate(text.split('\n'), 1):
        if start is None:
            start = no
        if raw.endswith('\\'):
            buf.append(raw[:-1])
            continue
        buf.append(raw)
        lines.append((start, ''.join(buf)))
        buf, start = [], None
    if buf:
        lines.append((start, ''.join(buf)))
    return lines


# ----------------------------------------------------------------------------------------------------------------
# Preprocessor (the PC view: TARGET_PC defined)

def c_int(text):
    """Value of a C integer constant (decimal, octal or hex, any suffix)."""
    text = text.rstrip('uUlL')
    if re.fullmatch(r'0[0-7]+', text):
        return int(text, 8)
    return int(text, 0)


class Macro:
    __slots__ = ('params', 'body', 'variadic')

    def __init__(self, params, body, variadic=False):
        self.params, self.body, self.variadic = params, body, variadic


class Preprocessor:
    def __init__(self, root, defines=None):
        self.root = Path(root)
        self.macros = {}
        for name, value in (defines or {}).items():
            self.macros[name] = Macro(None, tokenize(str(value), 0))
        self.include_cache = {}
        self.files = []

    # -- includes
    def resolve(self, name, current):
        for base in [current.parent] + [self.root/d for d in INCLUDE_DIRS]:
            p = (base/name)
            if p.is_file():
                return p.resolve()
        return None

    def lines_of(self, path):
        if path not in self.include_cache:
            self.include_cache[path] = logical_lines(path.read_text(encoding='latin-1'))
        return self.include_cache[path]

    # -- conditionals
    def eval_if(self, toks):
        out, i = [], 0
        while i < len(toks):
            t = toks[i]
            if t.text == 'defined':
                j = i + 1
                paren = j < len(toks) and toks[j].text == '('
                if paren:
                    j += 1
                name = toks[j].text if j < len(toks) else ''
                j += 2 if paren else 1
                out.append(Tok('num', '1' if name in self.macros else '0', t.line))
                i = j
                continue
            out.append(t)
            i += 1
        out = self.expand(out)
        expr = []
        for t in out:
            if t.kind == 'ident':
                expr.append('0')
            elif t.kind == 'num':
                expr.append(str(c_int(t.text)))
            elif t.kind == 'chr':
                expr.append(str(ord(t.text[1])) if len(t.text) >= 3 else '0')
            else:
                expr.append({'&&': ' and ', '||': ' or ', '!': ' not ', '/': '//'}.get(t.text, t.text))
        try:
            return bool(eval(''.join(expr) or '0', {'__builtins__': {}}, {}))  # noqa: S307 (integers only)
        except Exception as exc:
            raise ParseError(f'#if {"".join(x.text for x in toks)}: {exc}')

    # -- macro expansion (C89 rules, enough for declarations: no # and ## edge cases beyond the common ones)
    def expand(self, toks):
        out, i = [], 0
        toks = list(toks)
        while i < len(toks):
            t = toks[i]
            m = self.macros.get(t.text) if t.kind == 'ident' and t.text not in t.hide else None
            if m is None:
                out.append(t)
                i += 1
                continue
            if m.params is None:
                hide = t.hide | {t.text}
                body = [Tok(b.kind, b.text, t.line, hide | b.hide) for b in m.body]
                toks[i:i + 1] = body
                continue
            j = i + 1
            if j >= len(toks) or toks[j].text != '(':
                out.append(t)
                i += 1
                continue
            args, depth, cur, j = [], 0, [], j + 1
            while j < len(toks):
                x = toks[j]
                if x.text == '(':
                    depth += 1
                elif x.text == ')':
                    if depth == 0:
                        break
                    depth -= 1
                elif x.text == ',' and depth == 0 and not (m.variadic and len(args) >= len(m.params) - 1):
                    args.append(cur)
                    cur = []
                    j += 1
                    continue
                cur.append(x)
                j += 1
            if j >= len(toks):
                out.append(t)
                i += 1
                continue
            args.append(cur)
            if len(m.params) == 0 and args == [[]]:
                args = []
            hide = t.hide | {t.text}
            body = self.substitute(m, args, t.line, hide)
            toks[i:j + 1] = body
        return out

    def substitute(self, m, args, line, hide):
        amap = dict(zip(m.params, args))
        res, k, body = [], 0, m.body
        while k < len(body):
            b = body[k]
            if b.text == '#' and k + 1 < len(body) and body[k + 1].text in amap:
                text = ' '.join(a.text for a in amap[body[k + 1].text])
                res.append(Tok('str', '"' + text.replace('\\', '\\\\').replace('"', '\\"') + '"', line, hide))
                k += 2
                continue
            if k + 1 < len(body) and body[k + 1].text == '##':
                left = amap.get(b.text, [b]) if b.kind == 'ident' else [b]
                right_t = body[k + 2] if k + 2 < len(body) else None
                right = amap.get(right_t.text, [right_t]) if right_t is not None else []
                left, right = list(left), list(right)
                if left and right:
                    pasted = tokenize(left[-1].text + right[0].text, line)
                    res.extend(Tok(x.kind, x.text, line, hide) for x in left[:-1] + pasted + right[1:])
                else:
                    res.extend(Tok(x.kind, x.text, line, hide) for x in left + right)
                k += 3
                continue
            if b.kind == 'ident' and b.text in amap:
                res.extend(Tok(x.kind, x.text, line, hide | x.hide) for x in self.expand(amap[b.text]))
            else:
                res.append(Tok(b.kind, b.text, line, hide | b.hide))
            k += 1
        return res

    # -- one translation unit
    def run(self, path):
        """Tokens of `path` after preprocessing. Each token carries the line in the main file (0 in headers)."""
        out = []
        self._file(Path(path).resolve(), out, main=True, depth=0)
        return out

    def _file(self, path, out, main, depth):
        """Appends the expanded tokens of `path` to `out`. Text is expanded with the macros defined at that point:
        pending tokens are flushed before every #define, #undef and #include."""
        if depth > 20:
            return
        self.files.append(path)
        stack = []  # [taking, any branch taken, parent taking]
        taking = True
        pending = []

        def flush():
            out.extend(self.expand(pending))
            pending[:] = []

        for line, text in self.lines_of(path):
            s = text.lstrip()
            if not s.startswith('#'):
                if taking:
                    pending.extend(tokenize(text, line if main else 0))
                continue
            toks = tokenize(s[1:], line if main else 0)
            if not toks:
                continue
            d, rest = toks[0].text, toks[1:]
            if d in ('if', 'ifdef', 'ifndef'):
                if taking:
                    v = self.eval_if(rest) if d == 'if' else (rest[0].text in self.macros) == (d == 'ifdef')
                else:
                    v = False
                stack.append([v, v, taking])
                taking = taking and v
            elif d == 'elif':
                top = stack[-1]
                v = (not top[1]) and top[2] and self.eval_if(rest)
                top[0], top[1] = v, top[1] or v
                taking = top[2] and v
            elif d == 'else':
                top = stack[-1]
                v = not top[1]
                top[0], top[1] = v, True
                taking = top[2] and v
            elif d == 'endif':
                taking = stack.pop()[2]
            elif not taking:
                continue
            elif d == 'define':
                flush()
                self.define(s)
            elif d == 'undef':
                flush()
                self.macros.pop(rest[0].text, None)
            elif d == 'include':
                m = re.match(r'#\s*include\s*"([^"]+)"', s)
                p = self.resolve(m.group(1), path) if m else None
                if p is not None:
                    flush()
                    self._file(p, out, main=False, depth=depth + 1)
            # pragma, error, line: nothing for a prototype
        flush()

    def define(self, s):
        m = re.match(r'#\s*define\s+([A-Za-z_$][A-Za-z0-9_$]*)(\()?', s)
        if not m:
            return
        name = m.group(1)
        if m.group(2):
            close = s.index(')', m.end())
            params = [p.strip() for p in s[m.end():close].split(',') if p.strip()]
            variadic = bool(params) and params[-1] == '...'
            if variadic:
                params[-1] = '__VA_ARGS__'
            self.macros[name] = Macro(params, tokenize(s[close + 1:], 0), variadic)
        else:
            self.macros[name] = Macro(None, tokenize(s[m.end():], 0))


# ----------------------------------------------------------------------------------------------------------------
# Types

class Base:
    """A base type: kind is 'basic' (name like 'unsigned int'), 'struct', 'union' or 'enum' (tag or None)."""
    __slots__ = ('kind', 'name', 'quals')

    def __init__(self, kind, name, quals=frozenset()):
        self.kind, self.name, self.quals = kind, name, frozenset(quals)

    def with_quals(self, quals):
        return Base(self.kind, self.name, self.quals | set(quals))


class Ptr:
    __slots__ = ('to', 'quals')

    def __init__(self, to, quals=frozenset()):
        self.to, self.quals = to, frozenset(quals)

    def with_quals(self, quals):
        return Ptr(self.to, self.quals | set(quals))


class Arr:
    __slots__ = ('of', 'size')

    def __init__(self, of, size):
        self.of, self.size = of, size

    def with_quals(self, quals):
        return Arr(self.of.with_quals(quals), self.size)


class Func:
    """params: list of (name, type) or None for `()` without a prototype."""
    __slots__ = ('ret', 'params', 'variadic')

    def __init__(self, ret, params, variadic=False):
        self.ret, self.params, self.variadic = ret, params, variadic

    def with_quals(self, quals):
        return self


def canonical_basic(words):
    """Canonical spelling of a list of basic type keywords."""
    ws = [w for w in words if w in BASIC]
    signed = 'signed' in ws
    unsigned = 'unsigned' in ws
    if 'void' in ws:
        return 'void'
    if 'char' in ws:
        return 'unsigned char' if unsigned else 'signed char' if signed else 'char'
    if 'float' in ws:
        return 'float'
    if 'double' in ws:
        return 'long double' if 'long' in ws else 'double'
    if 'short' in ws:
        return 'unsigned short' if unsigned else 'short'
    if ws.count('long') >= 2:
        return 'unsigned long long' if unsigned else 'long long'
    if 'long' in ws:
        return 'unsigned long' if unsigned else 'long'
    return 'unsigned int' if unsigned else 'int'


def promote(t):
    """Default argument promotion (what a K&R definition's parameter really receives)."""
    if isinstance(t, Base) and t.kind == 'basic':
        if t.name in ('char', 'signed char', 'unsigned char', 'short', 'unsigned short'):
            return Base('basic', 'int')
        if t.name == 'float':
            return Base('basic', 'double')
    if isinstance(t, Arr):
        return Ptr(t.of)
    if isinstance(t, Func):
        return Ptr(t)
    return t


def promotable(t):
    return isinstance(t, Base) and ((t.kind == 'basic' and t.name in (
        'char', 'signed char', 'unsigned char', 'short', 'unsigned short', 'float')) or t.kind == 'enum')


# ----------------------------------------------------------------------------------------------------------------
# Parser (file scope only: function bodies and initializers are skipped)

class Scope:
    def __init__(self):
        self.typedefs = {}
        self.tags = {}  # tag -> set of kinds seen


class Definition:
    def __init__(self, name, ftype, line, knr, static):
        self.name, self.ftype, self.line, self.knr, self.static = name, ftype, line, knr, static


class Parser:
    def __init__(self, toks, scope=None):
        self.t = toks
        self.i = 0
        self.scope = scope or Scope()
        self.defs = []
        self.file_names = {}    # name -> 'object' | 'typedef' | 'enumerator' | 'static function' | 'function'
        self.errors = []
        self.anon = 0

    # -- helpers
    def peek(self, k=0):
        j = self.i + k
        return self.t[j].text if j < len(self.t) else ''

    def tok(self, k=0):
        j = self.i + k
        return self.t[j] if j < len(self.t) else None

    def next(self):
        tok = self.t[self.i]
        self.i += 1
        return tok

    def expect(self, text):
        if self.peek() != text:
            raise ParseError(f'expected {text!r}, got {self.peek()!r} at line {self.line()}')
        return self.next()

    def line(self):
        tok = self.tok()
        return tok.line if tok else 0

    def skip_balanced(self):
        """Skip from an opening bracket to its partner, inclusive."""
        pairs = {'{': '}', '(': ')', '[': ']'}
        stack = [pairs[self.next().text]]
        while stack and self.i < len(self.t):
            x = self.next().text
            if x in pairs:
                stack.append(pairs[x])
            elif x == stack[-1]:
                stack.pop()

    def is_typedef_name(self, k=0):
        tok = self.tok(k)
        return tok is not None and tok.kind == 'ident' and tok.text in self.scope.typedefs

    def starts_type(self, k=0):
        x = self.peek(k)
        return x in BASIC or x in QUALIFIERS or x in STORAGE or x in ('struct', 'union', 'enum') \
            or x in IGNORED or self.is_typedef_name(k)

    # -- file scope
    def parse(self):
        while self.i < len(self.t):
            start = self.i
            try:
                self.external()
            except (ParseError, IndexError) as exc:
                self.errors.append(str(exc))
                self.i = start
                self.resync()

    def resync(self):
        while self.i < len(self.t):
            x = self.peek()
            if x == ';':
                self.i += 1
                return
            if x in '{([':
                self.skip_balanced()
                if x == '{' and self.peek() != ';':
                    return
                continue
            self.i += 1

    def external(self):
        if self.peek() == ';':
            self.i += 1
            return
        line = self.line()
        storage, base = self.specifiers()
        if self.peek() == ';':
            self.i += 1
            return
        first = True
        while True:
            name, typ, knr_names = self.declarator(base)
            if first and isinstance(typ, Func) and (self.peek() == '{' or (
                    knr_names is not None and self.peek() != ';' and self.peek() != ',' and self.peek() != '=')):
                self.function(name, typ, knr_names, storage, line)
                return
            first = False
            if name:
                if 'typedef' in storage:
                    self.scope.typedefs[name] = typ
                    self.file_names[name] = 'typedef'
                elif isinstance(typ, Func):
                    self.file_names.setdefault(name, 'static function' if 'static' in storage else 'declared')
                    if 'static' in storage:
                        self.file_names[name] = 'static function'
                else:
                    self.file_names[name] = 'object'
            if self.peek() == '=':
                self.i += 1
                self.initializer()
            if self.peek() == ',':
                self.i += 1
                continue
            self.expect(';')
            return

    def initializer(self):
        while self.i < len(self.t) and self.peek() not in (',', ';'):
            if self.peek() in '{([':
                self.skip_balanced()
            else:
                self.i += 1

    def function(self, name, typ, knr_names, storage, line):
        knr = knr_names is not None
        if knr:
            declared = {}
            while self.peek() != '{':
                _, pbase = self.specifiers()
                while True:
                    pname, ptyp, _ = self.declarator(pbase)
                    declared[pname] = ptyp
                    if self.peek() == ',':
                        self.i += 1
                        continue
                    self.expect(';')
                    break
            params = [(p, declared.get(p, Base('basic', 'int'))) for p in knr_names]
            typ = Func(typ.ret, params, False)
        if self.peek() != '{':
            raise ParseError(f'function {name}: no body at line {self.line()}')
        self.skip_balanced()
        static = 'static' in storage
        self.file_names[name] = 'static function' if static else 'function'
        self.defs.append(Definition(name, typ, line, knr, static))

    # -- declaration specifiers
    def specifiers(self):
        storage, quals, words, base = set(), set(), [], None
        while self.i < len(self.t):
            x = self.peek()
            if x in STORAGE:
                storage.add(x)
            elif x in QUALIFIERS:
                quals.add(x)
            elif x in IGNORED:
                pass
            elif x in BASIC:
                words.append(x)
            elif x in ('struct', 'union', 'enum') and base is None and not words:
                self.i += 1
                base = self.aggregate(x)
                continue
            elif self.is_typedef_name() and base is None and not words:
                base = self.scope.typedefs[x]
            else:
                break
            self.i += 1
        if base is None:
            base = Base('basic', canonical_basic(words))  # also C89 implicit int
        return storage, base.with_quals(quals) if quals else base

    def aggregate(self, kind):
        tag = None
        if self.tok() is not None and self.tok().kind == 'ident':
            tag = self.next().text
            self.scope.tags.setdefault(tag, set()).add(kind)
        if self.peek() == '{':
            if kind == 'enum':
                self.enum_body()
            else:
                self.skip_balanced()
            if tag is None:
                self.anon += 1
        return Base(kind, tag)

    def enum_body(self):
        self.expect('{')
        while self.peek() != '}':
            tok = self.next()
            if tok.kind == 'ident':
                self.file_names[tok.text] = 'enumerator'
            if self.peek() == '=':
                self.i += 1
                depth = 0
                while not (depth == 0 and self.peek() in (',', '}')):
                    if self.peek() in '([':
                        depth += 1
                    elif self.peek() in ')]':
                        depth -= 1
                    self.i += 1
            if self.peek() == ',':
                self.i += 1
        self.expect('}')

    # -- declarators
    def declarator(self, base, abstract=False):
        """Returns (name, type, knr_names); knr_names is the identifier list of an old-style function."""
        ops = []  # applied innermost-last: list of ('ptr', quals) / ('arr', size) / ('func', params, variadic)
        name, knr_names = self._declarator(ops, abstract)
        typ = base
        for op in ops:
            if op[0] == 'ptr':
                typ = Ptr(typ, op[1])
            elif op[0] == 'arr':
                typ = Arr(typ, op[1])
            else:
                typ = Func(typ, op[1], op[2])
        return name, typ, knr_names

    def _declarator(self, ops, abstract):
        ptrs = []
        while self.peek() == '*':
            self.i += 1
            q = set()
            while self.peek() in QUALIFIERS or self.peek() in IGNORED:
                if self.peek() in QUALIFIERS:
                    q.add(self.peek())
                self.i += 1
            ptrs.append(('ptr', q))
        name, knr_names, inner = None, None, None
        if self.peek() == '(' and self.grouping():
            self.i += 1
            inner = []
            name, knr_names = self._declarator(inner, abstract)
            self.expect(')')
        elif self.tok() is not None and self.tok().kind == 'ident' and self.peek() not in KEYWORDS:
            name = self.next().text
        suffixes = []
        while self.peek() in ('[', '('):
            if self.peek() == '[':
                self.i += 1
                size = []
                while self.peek() != ']':
                    size.append(self.next().text)
                self.i += 1
                suffixes.append(('arr', ' '.join(size)))
            else:
                params, variadic, names = self.params()
                if names is not None and inner is None and knr_names is None:
                    knr_names = names
                suffixes.append(('func', params, variadic))
        # Type construction order: base, then pointers, then suffixes right-to-left, then the inner declarator.
        ops[:0] = []
        built = list(ptrs) + list(reversed(suffixes)) + (inner or [])
        ops.extend(built)
        return name, knr_names

    def grouping(self):
        """At '(': a parenthesised declarator (not a parameter list)?"""
        x = self.peek(1)
        if x in ('*', '(', '['):
            return True
        tok = self.tok(1)
        return tok is not None and tok.kind == 'ident' and x not in KEYWORDS and x not in IGNORED \
            and not self.is_typedef_name(1)

    def params(self):
        """At '('. Returns (params or None, variadic, knr identifier list or None)."""
        self.expect('(')
        if self.peek() == ')':
            self.i += 1
            return None, False, []
        if self.peek() == 'void' and self.peek(1) == ')':
            self.i += 2
            return [], False, None
        if not self.starts_type():
            names = []
            while True:
                names.append(self.next().text)
                if self.peek() == ',':
                    self.i += 1
                    continue
                self.expect(')')
                return None, False, names
        params, variadic = [], False
        while True:
            if self.peek() == '...':
                self.i += 1
                variadic = True
            else:
                _, pbase = self.specifiers()
                pname, ptyp, _ = self.declarator(pbase, abstract=True)
                params.append((pname, ptyp))
            if self.peek() == ',':
                self.i += 1
                continue
            self.expect(')')
            return params, variadic, None


# ----------------------------------------------------------------------------------------------------------------
# Rendering

class Renderer:
    """Renders types with base types and struct tags only. `bad_tags` are tags never usable (struct and union)."""

    def __init__(self, bad_tags):
        self.bad_tags = bad_tags
        self.tags = set()      # (kind, tag) forward declarations the rendered text needs
        self.degraded = []     # what had to change, for the report

    def nameable(self, t):
        """Can this (non-pointer-target) type be named exactly in the header?"""
        if isinstance(t, Base):
            if t.kind == 'basic':
                return True
            if t.kind == 'enum':
                return False
            return t.name is not None and t.name not in self.bad_tags
        if isinstance(t, Ptr):
            return self.nameable(t.to)
        if isinstance(t, Arr):
            return self.nameable(t.of) and re.fullmatch(r'[0-9]*[uUlL]*|0[xX][0-9a-fA-F]+[uUlL]*', t.size)
        if isinstance(t, Func):
            return self.nameable(t.ret) and (t.params is None or all(self.nameable(p) for _, p in t.params))
        return False

    def quals(self, q):
        return ' '.join(x for x in ('const', 'volatile') if x in q)

    def adjust(self, t, where):
        """The type actually written for a parameter or return value; None if it can't be written."""
        if isinstance(t, Arr):
            t = Ptr(t.of)
        if isinstance(t, Func):
            t = Ptr(t)
        if self.nameable(t):
            return t
        if isinstance(t, Base):
            if t.kind == 'enum':
                self.degraded.append(f'{where}: enum -> int')
                return Base('basic', 'int', t.quals)
            return None
        if isinstance(t, Ptr):
            to = t.to
            if isinstance(to, Func):
                if to.params is not None and not any(promotable(p) for _, p in to.params) \
                        and self.nameable(to.ret):
                    self.degraded.append(f'{where}: function pointer -> unprototyped')
                    return Ptr(Func(to.ret, None), t.quals)
                self.degraded.append(f'{where}: function pointer -> void *')
                return Ptr(Base('basic', 'void'), t.quals)
            q = to.quals if isinstance(to, (Base, Ptr)) else frozenset()
            self.degraded.append(f'{where}: pointer to unit-private type -> void *')
            return Ptr(Base('basic', 'void', q & {'const', 'volatile'}), t.quals)
        return None

    def base_text(self, b):
        q = self.quals(b.quals)
        if b.kind == 'basic':
            s = b.name
        else:
            self.tags.add((b.kind, b.name))
            s = f'{b.kind} {b.name}'
        return f'{q} {s}' if q else s

    def render(self, t, name=''):
        decl = name
        prev_ptr = False
        while True:
            if isinstance(t, Ptr):
                q = self.quals(t.quals)
                decl = '*' + (q + (' ' if decl else '') if q else '') + decl
                t, prev_ptr = t.to, True
            elif isinstance(t, Arr):
                if prev_ptr:
                    decl = f'({decl})'
                decl = f'{decl}[{t.size}]'
                t, prev_ptr = t.of, False
            elif isinstance(t, Func):
                if prev_ptr:
                    decl = f'({decl})'
                decl = f'{decl}({self.param_list(t)})'
                t, prev_ptr = t.ret, False
            else:
                base = self.base_text(t)
                if not decl:
                    return base
                return base + ' ' + decl

    def param_list(self, f):
        if f.params is None:
            return ''
        if not f.params:
            return 'void' if not f.variadic else '...'
        parts = [self.render(p, n or '') for n, p in f.params]
        if f.variadic:
            parts.append('...')
        return ', '.join(parts)


def tidy(text):
    return re.sub(r'\s+', ' ', text).replace('* ', '*').replace(' ,', ',').strip()


# ----------------------------------------------------------------------------------------------------------------
# Whole tree

def stem_macro(stem):
    return 'PS2_UNIT_' + re.sub(r'[^A-Za-z0-9_]', '_', stem)


def source_files(root):
    """The game's definitions: src/game/, src/sdk/, and the game functions pc/ re-implements (pc/*.c at the top
    level only, without the PC runtime pc/pc_*.c; pc/platform/ and pc/io/ are host code with their own types)."""
    files = []
    for d in SOURCE_DIRS:
        if d == 'pc':
            files.extend(sorted(f for f in (Path(root)/d).glob('*.c') if not f.name.startswith('pc_')))
        else:
            files.extend(sorted((Path(root)/d).rglob('*.c')))
    return files


def parse_unit(path, root):
    pp = Preprocessor(root, {'TARGET_PC': 1})
    toks = pp.run(path)
    parser = Parser(toks)
    parser.parse()
    return parser


def extract(root=ROOT, files=None):
    """Parse every source. Returns a dict with per-unit definitions, file-scope names, tag kinds and errors."""
    root = Path(root)
    units = []
    for path in (files if files is not None else source_files(root)):
        rel = Path(path).resolve().relative_to(root.resolve()).as_posix() if Path(path).is_absolute() \
            else Path(path).as_posix()
        parser = parse_unit(root/rel, root)
        units.append({'path': rel, 'stem': Path(rel).stem, 'parser': parser})
    return units


def build(units):
    """Turn parsed units into header entries. Returns (entries, skipped, tag_kinds, duplicates)."""
    tag_kinds = {}
    for u in units:
        for tag, kinds in u['parser'].scope.tags.items():
            tag_kinds.setdefault(tag, set()).update(kinds - {'enum'})
    bad_tags = {t for t, k in tag_kinds.items() if len(k) > 1}
    # Tags matching a symbols.txt global would trip tools/linkdefs.py's header guard.
    sym_file = ROOT / 'symbols.txt'
    if sym_file.is_file():
        bad_tags |= {line.split('#')[0].split()[1] for line in sym_file.read_text().splitlines()
                     if len(line.split('#')[0].split()) >= 2}
    # Names each unit uses at file scope for something other than a global function (they hide the prototype).
    other_use = {}
    for u in units:
        for name, what in u['parser'].file_names.items():
            if what in ('object', 'typedef', 'enumerator', 'static function'):
                other_use.setdefault(name, set()).add(u['stem'])
    entries, skipped, seen = [], [], {}
    duplicates = []
    for u in units:
        for d in u['parser'].defs:
            if d.static:
                continue
            if d.name in C_LIBRARY:
                skipped.append({'name': d.name, 'path': u['path'], 'line': d.line,
                                'reason': 'C library name: a PC build uses the host C library'})
                continue
            if d.name in PC_OVERRIDES and PC_OVERRIDES[d.name] is None:
                skipped.append({'name': d.name, 'path': u['path'], 'line': d.line,
                                'reason': 'PC_OVERRIDES: no prototype (signature serves the match only)'})
                continue
            if d.name in seen:
                duplicates.append({'name': d.name, 'path': u['path'], 'line': d.line, 'first': seen[d.name]})
                continue
            seen[d.name] = f"{u['path']}:{d.line}"
            r = Renderer(bad_tags)
            f = d.ftype
            if d.knr:
                f = Func(f.ret, [(n, promote(p)) for n, p in f.params], False)
            ret = r.adjust(f.ret, 'return')
            params = None
            ok = ret is not None
            if ok and f.params is not None:
                params = []
                for k, (n, p) in enumerate(f.params, 1):
                    a = r.adjust(p, f'param {k}')
                    if a is None:
                        ok = False
                        break
                    params.append((n, a))
            if not ok:
                skipped.append({'name': d.name, 'path': u['path'], 'line': d.line,
                                'reason': 'by-value struct/union that has no tag'})
                continue
            if f.params is None:
                params = []  # `f()` definition: no parameters
            text = tidy(r.render(Func(ret, params, f.variadic), d.name)) + ';'
            hide = set(other_use.get(d.name, ()))
            if d.name in PC_OVERRIDES:
                text = PC_OVERRIDES[d.name]
                hide.add(u['stem'])
            if r.degraded:
                hide.add(u['stem'])
            entries.append({
                'name': d.name, 'path': u['path'], 'stem': u['stem'], 'line': d.line, 'knr': d.knr,
                'proto': text, 'degraded': r.degraded, 'hide_in': sorted(hide), 'tags': sorted(r.tags),
            })
    return entries, skipped, {t: sorted(k) for t, k in sorted(tag_kinds.items())}, duplicates


PREAMBLE = '''\
/*
 * ps2_protos.h - prototypes of every non-static function defined in src/game/ and src/sdk/, for a PC build.
 *
 * GENERATED by tools/gen_pc_protos.py from the definitions; do not edit (run the tool again).
 * Empty unless TARGET_PC is defined: SHC never reads a line of it.
 *
 * Only C base types and struct tags appear: typedefs are written out, tagged structs are forward-declared,
 * pointers to untagged unit-private structs are void *, K&R definitions get their promoted parameter types.
 * ISO C library names are left to the host C library.
 * A prototype under #if !defined(PS2_UNIT_<stem>) is hidden from the listed units (they define the function
 * with a unit-private type, or use the name for something static of their own); a PC build defines
 * PS2_UNIT_<stem> for each translation unit.
 */
'''


def render_header(entries):
    lines = [PREAMBLE, '#ifdef TARGET_PC', '#ifndef PS2_PROTOS_H', '#define PS2_PROTOS_H', '']
    tags = sorted({tuple(t) for e in entries for t in e['tags']}, key=lambda t: (t[1], t[0]))
    for kind, tag in tags:
        lines.append(f'{kind} {tag};')
    lines.append('')
    current = None
    for e in entries:
        if e['path'] != current:
            if current is not None:
                lines.append('')
            # The file stem only appears inside the PS2_UNIT_ name: build.sh's identifier scan reads every header,
            # and a stem that is also a symbols.txt name (km_fog_density) would become a linker define.
            lines.append(f"/* {stem_macro(e['stem'])}: {Path(e['path']).parent.as_posix()}/ */")
            current = e['path']
        if e['hide_in']:
            cond = ' && '.join(f'!defined({stem_macro(s)})' for s in e['hide_in'])
            lines.append(f'#if {cond}')
            lines.append(e['proto'])
            lines.append('#endif')
        else:
            lines.append(e['proto'])
    lines += ['', '#endif /* PS2_PROTOS_H */', '#endif /* TARGET_PC */', '']
    return '\n'.join(lines)


def generate(root=ROOT):
    units = extract(root)
    entries, skipped, tag_kinds, duplicates = build(units)
    errors = [{'path': u['path'], 'error': e} for u in units for e in u['parser'].errors]
    return {
        'units': len(units),
        'definitions': sum(len(u['parser'].defs) for u in units),
        'static': sum(1 for u in units for d in u['parser'].defs if d.static),
        'entries': entries, 'skipped': skipped, 'duplicates': duplicates, 'errors': errors,
        'bad_tags': sorted(t for t, k in tag_kinds.items() if len(k) > 1),
        'header': render_header(entries),
    }


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--root', default=str(ROOT))
    ap.add_argument('--out', default=HEADER, help='header path relative to --root')
    ap.add_argument('--check', action='store_true', help='exit 1 if the header on disk differs')
    ap.add_argument('--json', help='write the extracted signatures and skips here')
    args = ap.parse_args(argv)
    root = Path(args.root)
    res = generate(root)
    out = root/args.out
    if args.json:
        data = {k: v for k, v in res.items() if k != 'header'}
        Path(args.json).write_text(json.dumps(data, indent=1, sort_keys=True) + '\n')
    hidden = sum(1 for e in res['entries'] if e['hide_in'])
    print(f"{res['units']} units, {res['definitions']} definitions ({res['static']} static), "
          f"{len(res['entries'])} prototypes ({sum(1 for e in res['entries'] if e['knr'])} K&R, "
          f"{sum(1 for e in res['entries'] if e['degraded'])} with void */int stand-ins, {hidden} hidden somewhere), "
          f"{len(res['skipped'])} skipped, {len(res['duplicates'])} duplicate definitions, "
          f"{len(res['errors'])} parse errors")
    for e in res['errors']:
        print(f"  parse error: {e['path']}: {e['error']}", file=sys.stderr)
    if args.check:
        same = out.is_file() and out.read_text() == res['header']
        print(f"{args.out}: {'up to date' if same else 'OUT OF DATE'}")
        return 0 if same else 1
    out.write_text(res['header'])
    print(f'wrote {args.out}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
