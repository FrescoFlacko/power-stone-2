# tools/1-2-baseline: the split and the unit layout

| tool | what it does |
|---|---|
| [fill.py](fill.py) | Shc's asm output laid out exactly like the game. |
| [split_asm.py](split_asm.py) | Split a Dreamcast executable into one Hitachi asmsh source per function. |
| [units.py](units.py) | The link order with C units in place of the asm files they replace. |

Matching units use `/* @unit <start>-<end> [@data <start>-<end>] [@fill <pattern>[:<tail-pattern>]] [@poolalign <n>] [shc options] */`
on the first line. A fill pattern is one hex byte or one 16-bit word; words repeat in
little-endian order. `@fill` selects the pattern for reserved code gaps and trailing padding;
the default is `EE`. An optional colon selects a separate trailing pattern. For example,
`@fill 00:0009` gives zeroed reservations and trailing SH-4 NOP words. Constant data keeps
its existing fill rules, and instruction alignment still uses NOPs.
The case-insensitive `nop` alias selects `0009` words and requires each filled gap
to start on a word boundary and contain whole words. It also works as a tail pattern,
for example `@fill 00:nop`.

`@poolalign` independently aligns the final literal pool with `nop`s; some Kamui
objects align their pools to 32 bytes without aligning individual functions. It requires a
final data-only pool and a power of two of at least 2. An initial reserved gap keeps
its size and becomes `nop` alignment padding, with alignment applying to the first
datum after it. Long literals retain four-byte alignment within mixed word/long pools;
references are rebased when this requires adding or removing a reserved word.
Literal values and instruction bodies stay unchanged. The default leaves SHC's
pool layout unchanged. `units.py --units`
prints the fill specification and pool alignment (`-` when absent) after the two data-range columns
and before the compiler options.

Both features can be combined, for example `@fill 00:0009 @poolalign 32 -align16`.
The fill patterns do not replace the NOPs inserted for pool alignment.
