#ifndef PS2_FIXED_ADDR_H
#define PS2_FIXED_ADDR_H

/* Fixed Dreamcast RAM addresses that a few matching units must keep as
   constants: SHC gives a constant address and a symbol different SHCMDL
   nodes (colouring weights, CSE, R0 hints), so the symbol form does not
   rebuild the original bytes.

   The Dreamcast build expands to the constant; a TARGET_PC build uses the
   named object (the symbol at that address in symbols.txt).

   PS2_FIXED_ADDR(type, sym, addr)   sym is a scalar or struct object.
   PS2_FIXED_ARRAY(type, sym, addr)  sym is an array (decays to its address). */

#ifdef TARGET_PC
#define PS2_FIXED_ADDR(type, sym, addr) ((type)(&(sym)))
#define PS2_FIXED_ARRAY(type, sym, addr) ((type)(sym))
#else
#define PS2_FIXED_ADDR(type, sym, addr) ((type)(addr))
#define PS2_FIXED_ARRAY(type, sym, addr) ((type)(addr))
#endif

#endif /* PS2_FIXED_ADDR_H */
