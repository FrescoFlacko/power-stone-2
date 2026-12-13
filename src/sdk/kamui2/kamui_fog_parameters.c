/* @unit 0c2cb620-0c2cb780 @fill 00 -extra=a=800 -speed */

typedef union {
    unsigned int entry[132];
    unsigned char byte[528];
} KamuiFogTable;

extern volatile KamuiFogTable kamui_fog_table;
extern volatile unsigned int km_fog_flags;
extern int kmiWriteRegister(int reg, unsigned int value);
extern void *memset(void *dest, int value, unsigned int size);

int kmyInitializeFogTable(void)
{
    register int i = 128;
    do {
        --i;
        kamui_fog_table.entry[i] = 0;
        kmiWriteRegister(0x200 + (i * 4), 0);
    } while (i != 0);
    return 0;
}

int kmyInitializeFog(void)
{
    memset((void *)&kamui_fog_table, 0, sizeof(kamui_fog_table));
    kmyInitializeFogTable();
    return 120;
}

int kmyWriteFogTable(void)
{
    if (km_fog_flags & 4) {
        km_fog_flags &= ~4u;
        {
            register unsigned int offset = 0;
            unsigned int reg = 0x200;
            do {
                kmiWriteRegister(reg, *(volatile unsigned int *)&kamui_fog_table.byte[offset]);
                offset += 4;
                reg += 4;
            } while (offset < 0x200);
        }
    }
    return 120;
}

extern unsigned int kamui_fog_color;
extern unsigned int kamui_fog_density;
extern void kmiSetFogDMA(void *dma, unsigned int offset, unsigned int source, unsigned int size);

void kmyUpdateFogParameter(void)
{
    int (*write)(int, unsigned int);

    if (km_fog_flags & 4)
        kmyWriteFogTable();
    write = kmiWriteRegister;
    km_fog_flags;
    if (km_fog_flags & 1) {
        km_fog_flags &= ~1u;
        write(0xb0, kamui_fog_color);
    }
    if (km_fog_flags & 2) {
        km_fog_flags &= ~2u;
        write(0xb8, kamui_fog_density);
    }
}

int kmyWriteFogDMA(void *dma)
{
    if (((unsigned int)&kamui_fog_table & 31) == 0) {
        kmiSetFogDMA(dma, 0, (unsigned int)&kamui_fog_table, 0x200);
        return 0;
    }
    /* Unaligned table. Two zero-code statements:
       - the dead while (SHCGEN 0x431f80 still picks its condition register, R3) makes
         the table address below take R2, as in the ROM;
       - the discarded volatile member evaluates the table address as its own tree
         (mov.l &table,r2), which the call reuses from the register cache (mov r2,r6).
       kamui2_d.lib's kmyWriteFogDMA is byte-identical to the ROM, so no stripped
       KMASSERT exists here. */
    while (0)
        ;
    (void)kamui_fog_table.byte;
    kmiSetFogDMA(dma, 0, (unsigned int)&kamui_fog_table, 0x200);
}
