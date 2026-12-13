/* @unit 0c17d8b0-0c17dcb0 @fill 00 -align16 */

typedef void *IntHandler;
typedef int (*IntSetter)(int, void *);

typedef struct {
    short source;
    short level;
} IntPriority;

typedef struct {
    char offset;
    char shift;
    short mask;
} IprField;

extern IntHandler sys_interrupt_handlers[13];
extern IntHandler sys_interrupt_vblank_handler[];
extern IntHandler sys_interrupt_hblank_handler[];
extern IntHandler sys_interrupt_gdrom_dma_handler[];
extern IntHandler sys_interrupt_gdrom_ext_handler[];
extern IntHandler sys_interrupt_tex_overflow_handler[];
extern int sys_interrupt_chain_ids[13];
extern int sys_interrupt_status;
extern short sys_interrupt_event_codes[];
extern IntPriority sys_interrupt_priority_table[12];
extern IntSetter sys_interrupt_handler_setters[13];
extern void (*sys_interrupt_ack_handlers[6])(int);
extern IprField sys_interrupt_priority_fields[13];
extern unsigned long sygIntMode;
extern void *sygIntStack;

int sys_interrupt_on_end_of_render(void);
int sys_interrupt_on_vblank(void);
int sys_interrupt_on_hblank(void);
int sys_interrupt_on_gdrom_dma_end(void);
int sys_interrupt_on_gdrom_external(void);
int sys_interrupt_on_texture_overflow(void);
int kamui_set_eor_callback(IntHandler, int);
int kamui_set_tex_overflow_callback(IntHandler, int);
int kamui_set_wait_vsync_callback(int, int);
int syChainAddHandler(int, IntHandler, int, void *);
int kmSetHSyncLine(int);
int system_dispatch_default_zero();
int sys_interrupt_set_handler(int, void *);
int sys_interrupt_set_priority(int, int);
int sys_interrupt_set_mask_level(int);
void sys_interrupt_set_hsync_line(int);

void sys_interrupt_init_internal(int full)
{
    int sr;
    int i;
    IntPriority *p;

    _builtin_set_cr((sr = _builtin_get_cr()) | 0x10000000);
    for (i = 0; i < 13; i++) {
        sys_interrupt_handlers[i] = 0;
        sys_interrupt_chain_ids[i] = -1;
    }
    for (i = 0, p = sys_interrupt_priority_table; i < 12; i++, p++) {
        sys_interrupt_set_priority(p->source, p->level);
    }
    for (i = 0; i < 13; i++) {
        sys_interrupt_set_handler(i, 0);
    }
    sys_interrupt_set_mask_level(0);
    kamui_set_eor_callback(sys_interrupt_on_end_of_render, 0);
    sys_interrupt_chain_ids[1] = syChainAddHandler(0x900, sys_interrupt_on_vblank, 88, 0);
    sys_interrupt_chain_ids[2] = syChainAddHandler(0x920, sys_interrupt_on_hblank, 0, 0);
    if (full) {
        sys_interrupt_chain_ids[3] = syChainAddHandler(0xa40, sys_interrupt_on_gdrom_dma_end, 0, 0);
        sys_interrupt_chain_ids[4] =
            syChainAddHandler(0xb00, sys_interrupt_on_gdrom_external, 0, 0);
    }
    kamui_set_tex_overflow_callback(sys_interrupt_on_texture_overflow, 0);
    sys_interrupt_set_hsync_line(0);
    _builtin_set_cr(sr);
}

void sys_interrupt_init(void)
{
    sys_interrupt_init_internal(1);
}

void sys_interrupt_init_minimal(void)
{
    sys_interrupt_init_internal(0);
}

int sys_interrupt_set_handler_slot0(int source, void *handler)
{
    sys_interrupt_handlers[0] = handler;
    return 1;
}

int sys_interrupt_set_handler_slot1(int source, void *handler)
{
    sys_interrupt_vblank_handler[0] = handler;
    return 1;
}

int sys_interrupt_set_handler_slot2(int source, void *handler)
{
    sys_interrupt_hblank_handler[0] = handler;
    return 1;
}

int sys_interrupt_set_handler_slot3(int source, void *handler)
{
    sys_interrupt_gdrom_dma_handler[0] = handler;
    return 1;
}

int sys_interrupt_set_handler_slot4(int source, void *handler)
{
    sys_interrupt_gdrom_ext_handler[0] = handler;
    return 1;
}

typedef struct {
    char pad[0x1c0];
    char base[1];
} VbrTable;

int sys_interrupt_set_vbr_handler(int source, void *handler)
{
    int evt = sys_interrupt_event_codes[source - 5];
    *(IntHandler *)&((VbrTable *)_builtin_get_vbr())->base[(unsigned long)evt >> 3] = handler;
    return 1;
}

int sys_interrupt_set_handler_slot12(int source, void *handler)
{
    sys_interrupt_tex_overflow_handler[0] = handler;
    return 1;
}

int system_dispatch_default_zero()
{
    return 0;
}

int sys_interrupt_set_handler(int source, void *handler)
{
    int mask;
    int result;

    mask = _builtin_get_imask();
    _builtin_set_imask(14);
    if (source < 13) {
        result = sys_interrupt_handler_setters[source](source, handler);
    } else {
        result = system_dispatch_default_zero(source, handler);
    }
    _builtin_set_imask(mask);
    return result;
}

int sys_interrupt_get_handler(int source, void **handler)
{
    int result;

    if (source < 13) {
        *handler = sys_interrupt_handlers[source];
        result = 1;
    } else {
        *handler = 0;
        result = 0;
    }
    return result;
}

int sys_interrupt_get_status(void)
{
    return sys_interrupt_status;
}

void sys_interrupt_noop(void)
{
}

void sys_interrupt_ack_holly_ext(void)
{
    *(volatile int *)0xa05f6900 = 0x4000;
}

void sys_interrupt_ack_gdrom(void)
{
    *(volatile int *)0xa05f705c = 3;
}

void sys_interrupt_dispatch_ack(int source)
{
    if (source < 6) {
        sys_interrupt_ack_handlers[source](source);
    }
}

int sys_interrupt_set_priority(int source, int level)
{
    int sr;
    IprField *field;
    volatile unsigned short *reg;
    int mask;

    if (source > 12) {
        return 0;
    }
    if (level < 0 || level > 15) {
        return 0;
    }
    sr = _builtin_get_cr();
    _builtin_set_cr(sr | 0x10000000);
    field = &sys_interrupt_priority_fields[source];
    reg = (volatile unsigned short *)0xffd00004;
    reg = (volatile unsigned short *)((char *)reg + field->offset);
    mask = field->mask;
    *reg = (*reg & ~mask) | (level << field->shift);
    *reg;
    _builtin_set_cr(sr);
    return 1;
}

int sys_interrupt_get_priority(int source, int *level)
{
    IprField *field;
    volatile unsigned short *reg;

    if (source > 12) {
        return 0;
    }
    field = &sys_interrupt_priority_fields[source];
    reg = (volatile unsigned short *)0xffd00004;
    reg = (volatile unsigned short *)((char *)reg + field->offset);
    *level = (*reg >> field->shift) & 15;
    return 1;
}

int sys_interrupt_set_mask_level(int arg)
{
    int sr;

    _builtin_set_cr((sr = _builtin_get_cr()) | 0x10000000);
    kamui_set_wait_vsync_callback(arg, 0);
    _builtin_set_cr(sr);
    return 0;
}

void sys_interrupt_halt_loop(void)
{
    for (;;) {
    }
}

void sys_interrupt_set_hsync_line(int line)
{
    kmSetHSyncLine(line);
}

void sys_interrupt_set_stack(void *stack)
{
    sygIntMode = 0x80000000;
    sygIntStack = stack;
}
