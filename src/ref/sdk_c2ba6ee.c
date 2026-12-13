/* Katana R9 sg_xpt.h, sg_Chain.h and sg_syg2.h types. */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef signed short Sint16;
typedef unsigned long Uint32;
typedef signed long Sint32;
typedef void Void;
typedef Sint16 SY_CHAIN_EVENT;
typedef Uint32 SYCHAIN;
typedef struct SYS_CHAIN_ISR_ {
    Void (*usrIsr)(Void *);
    struct SYS_CHAIN_ISR_ *next;
    Void *arg;
    Uint32 priority;
} SYS_CHAIN_ISR;
typedef enum { SYE_G2_ERR_NOTHING = 0 } SYE_G2_ERR;
typedef enum {
    SYE_G2_DATA_WIDTH_8BIT = 1, SYE_G2_DATA_WIDTH_16BIT = 2,
    SYE_G2_DATA_WIDTH_32BIT = 4
} SYE_G2_DATA_WIDTH;
typedef enum {
    SYE_G2_ADR_MODE_FIX, SYE_G2_ADR_MODE_ADD, SYE_G2_ADR_MODE_SUB
} SYE_G2_ADR_MODE;

extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
extern void kamui_set_vsync_callback(void (*handler)(void), void *arg);
extern void kamui_set_hsync_callback(void (*handler)(void), void *arg);
extern void syChainMasterHandler(int);
extern void syChainMasterHandlerPVR_V(void *);
extern void syChainMasterHandlerPVR_H(void *);
extern void syChainClx1Handler(int);
extern void shinobi_int_break_rte_rte(void);
extern void shinobi_int_master_isr(void);
extern void shinobi_int_master_isr_2(void);
extern SYE_G2_ERR syG2DmaSuspendAll(void);
extern SYE_G2_ERR syG2DmaResumeAll(void);
extern SYE_G2_ERR shinobi_g2_fifo_wait_empty(void);
extern void gdFsMemcpy(const void *src, void *dst, Sint32 count);
extern Sint32 gdFsReadWG(Sint32 sector, Sint32 count, void *buffer);
extern Sint32 gdFsGetLE4(const void *p);
extern Sint32 gdfs_name_equal_nocase(const char *a, const char *b, Sint32 count);
extern Sint32 gdfs_component_length(const char *s, const char *reject);

/* manual: stream the ISO path table and follow parent indices through path components. */
extern Sint32 gdFsSearchPath_dds(Uint8 *buffer, Sint32 sector, Sint32 table_size,
                        const char *path, const char *root_name);

/* SHC supplies SR/VBR intrinsics, but no cache-block instruction intrinsic. */
#pragma inline_asm(cachePurge)
static void cachePurge(void *p)
{
    .DATA.W H'04A3
}

/* manual: priority insertion in the SDK interrupt chain, including first-handler setup. */
extern SYCHAIN syChainAddHandler(SY_CHAIN_EVENT event, Void (*usrIsr)(Void *),
                         Uint32 priority, Void *arg);

/* manual: unlink a chain slot, removing its hardware handler only when its chain empties. */
extern void syChainDeleteHandler(SYCHAIN chain);

/* manual: install exception vectors and dispatch tables, then enable exception delivery. */
void shinobi_int_init(Uint32 mode, void *arg)
{
    Uint32 *src, *dst, *end;
    Uint32 address, length;
    Sint32 event;
    int mask = _builtin_get_imask();
    _builtin_set_imask(15);
    *(volatile Uint32 *)0xff00001c |= 0x800;
    if (mode == 0x80000000) {
        *(void (**)(void))0x0c2d8ee8 = shinobi_int_master_isr_2;
        *(void (**)(void))0x0c2d8f44 = shinobi_int_master_isr_2;
        *(Uint32 *)0x0c2d9288 = 0;
        *(void **)0x0c2d9280 = arg;
    } else {
        *(void (**)(void))0x0c2d8ee8 = shinobi_int_master_isr;
        *(void (**)(void))0x0c2d8f44 = shinobi_int_master_isr;
        *(Uint32 *)0x0c2d9288 = 0;
        *(void **)0x0c2d9280 = 0;
    }
    dst = (Uint32 *)_builtin_get_vbr();
    for (src = (Uint32 *)0x0c2d8f48; src <= (Uint32 *)0x0c2d8f78; )
        *dst++ = *src++;
    length = (Uint32)dst - (Uint32)_builtin_get_vbr();
    address = (Uint32)_builtin_get_vbr();
    for (end = (Uint32 *)(address + ((length >> 5) + 1) * 32);
         (Uint32 *)address != end; address += 32) cachePurge((void *)address);
    dst = (Uint32 *)((char *)_builtin_get_vbr() + 0x100);
    for (src = (Uint32 *)0x0c2d8eb4; src <= (Uint32 *)0x0c2d8eec; )
        *dst++ = *src++;
    length = (Uint32)dst - (Uint32)_builtin_get_vbr() - 0x100;
    address = (Uint32)_builtin_get_vbr() + 0x400;
    for (end = (Uint32 *)(address + ((length >> 5) + 1) * 32);
         (Uint32 *)address != end; address += 32) cachePurge((void *)address);
    dst = (Uint32 *)((char *)_builtin_get_vbr() + 0x400);
    for (src = (Uint32 *)0x0c2d8eb4; src <= (Uint32 *)0x0c2d8eec; )
        *dst++ = *src++;
    length = (Uint32)dst - (Uint32)_builtin_get_vbr() - 0x400;
    address = (Uint32)_builtin_get_vbr() + 0x1000;
    for (end = (Uint32 *)(address + ((length >> 5) + 1) * 32);
         (Uint32 *)address != end; address += 32) cachePurge((void *)address);
    dst = (Uint32 *)((char *)_builtin_get_vbr() + 0x600);
    for (src = (Uint32 *)0x0c2d8eec; src <= (Uint32 *)0x0c2d8f48; )
        *dst++ = *src++;
    length = (Uint32)dst - (Uint32)_builtin_get_vbr() - 0x600;
    address = (Uint32)_builtin_get_vbr() + 0x1800;
    for (end = (Uint32 *)(address + ((length >> 5) + 1) * 32);
         (Uint32 *)address != end; address += 32) cachePurge((void *)address);
    _builtin_set_imask(mask);
    for (event = -448; event < 1568; event += 32)
        *(void (**)(void))((char *)_builtin_get_vbr() + 0x200 + (event >> 3)) = shinobi_int_break_rte_rte;
    _builtin_set_cr(_builtin_get_cr() & 0xefffffff);
}

/* manual: suspend G2 DMA around a width-specific copy with independent address modes. */
extern SYE_G2_ERR syG2Read(Void *g2_adr, Void *buf_ptr, SYE_G2_DATA_WIDTH data_width,
                   Sint32 data_num, SYE_G2_ADR_MODE src_mode, SYE_G2_ADR_MODE dst_mode);
