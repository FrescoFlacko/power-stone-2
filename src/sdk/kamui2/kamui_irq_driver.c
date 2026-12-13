/* @unit 0c2c8d40-0c2c9140 @fill 0009:00 -extra=a=800 -noloop -speed */

typedef struct {
    void (*handler)(void *, unsigned int);
    unsigned int field4;
    unsigned int field8;
    unsigned int param;
} KmIrqEntry;

typedef struct {
    int max_handlers;
    unsigned int active_irq;
    unsigned int interrupt_mask;
    unsigned int saved_mask0, saved_mask2;
    unsigned int reserved20;
    unsigned int active_mask0, active_mask2;
    unsigned int reserved32;
    int (*default_handler)(void);
    unsigned int old_vector, new_vector;
    KmIrqEntry entries[32];
    unsigned int field_230;
    unsigned int field_234;
} KmIrqState;

typedef struct {
    unsigned int pad0[2];
    KmIrqState *state;
    unsigned int pad12[2];
    int (*close)(void);
} KmDriver;

extern KmIrqState km_irq_state;
extern unsigned int kamui_irq_current_id;
extern unsigned int kamui_irq_pending2_ids[];
extern unsigned int kamui_irq_pending0_ids[];
extern unsigned int kmy_init_flags;
extern char km_irq_driver[];
extern int (*km_irq_driver_init)(KmDriver *);
extern int (* volatile driver_add)(void *, void *, void *);
extern int driver_object[];

extern void kamui_ex_callback_func(void *, void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);

#define MASK0 (*(volatile unsigned int *)0xa05f6930)
#define MASK2 (*(volatile unsigned int *)0xa05f6938)
#define CLEAR0 (*(volatile unsigned int *)0xa05f6900)
#define CLEAR2 (*(volatile unsigned int *)0xa05f6908)
#define DMA_CR (*(volatile unsigned int *)0xffa0002c)
#define VECTOR (*(unsigned int *)((char *)_builtin_get_vbr() + 0x224))

void kamui_irq_install_vector(unsigned int handler);
void kamui_irq_restore_vector(void);

int kamui_irq_dispatch_direct(void)
{
    KmIrqState *state = &km_irq_state;
    unsigned int old;
    volatile unsigned int pending2;
    volatile unsigned int pending0;
    unsigned int mask;
    unsigned int id;
    int i;
    KmIrqEntry *entry;

    old = state->active_irq;
    state->active_irq = 15;
    pending2 = CLEAR2 & state->active_mask2;
    if (pending2 != 0) {
        for (i = 0; i < 4; i++) {
            mask = 1 << i;
            if ((pending2 & mask) != 0) {
                id = kamui_irq_pending2_ids[i];
                state->active_irq = id;
                CLEAR2 = mask;
                kamui_irq_current_id = id;
                entry = &state->entries[id];
                entry->handler(&kamui_irq_current_id, entry->param);
                break;
            }
        }
    } else {
        pending0 = CLEAR0 & state->active_mask0;
        if (pending0 != 0) {
            for (i = 0; i < 22; i++) {
                mask = 1 << i;
                if ((pending0 & mask) != 0) {
                    id = kamui_irq_pending0_ids[i];
                    state->active_irq = id;
                    if (id == 18) {
                        unsigned int dma_cr = DMA_CR;
                        DMA_CR = dma_cr & ~3U;
                    } else if (id == 20) {
                        mask |= 3;
                    }
                    CLEAR0 = mask;
                    kamui_irq_current_id = id;
                    entry = &state->entries[id];
                    entry->handler(&kamui_irq_current_id, entry->param);
                    break;
                }
            }
        }
    }
    state->active_irq = old;
    return 0;
}

int kamui_irq_dispatch_trampoline(void)
{
    KmIrqState *state = &km_irq_state;
    unsigned int old;
    volatile unsigned int pending2;
    volatile unsigned int pending0;
    unsigned int mask;
    unsigned int id;
    int i;
    KmIrqEntry *entry;

    old = state->active_irq;
    state->active_irq = 15;
    pending2 = CLEAR2 & state->active_mask2;
    if (pending2 != 0) {
        for (i = 0; i < 4; i++) {
            mask = 1 << i;
            if ((pending2 & mask) != 0) {
                id = kamui_irq_pending2_ids[i];
                state->active_irq = id;
                CLEAR2 = mask;
                kamui_irq_current_id = id;
                entry = &state->entries[id];
                kamui_ex_callback_func((void *)entry->handler, &kamui_irq_current_id, entry->param);
                break;
            }
        }
    } else {
        pending0 = CLEAR0 & state->active_mask0;
        if (pending0 != 0) {
            for (i = 0; i < 22; i++) {
                mask = 1 << i;
                if ((pending0 & mask) != 0) {
                    id = kamui_irq_pending0_ids[i];
                    state->active_irq = id;
                    if (id == 18) {
                        unsigned int dma_cr = DMA_CR;
                        DMA_CR = dma_cr & ~3U;
                    } else if (id == 20) {
                        mask |= 3;
                    }
                    CLEAR0 = mask;
                    kamui_irq_current_id = id;
                    entry = &state->entries[id];
                    kamui_ex_callback_func((void *)entry->handler, &kamui_irq_current_id, entry->param);
                    break;
                }
            }
        }
    }
    state->active_irq = old;
    return 0;
}

int kamui_irq_default_handler(void)
{
    return 1;
}

int kmiLogFileOpen(void)
{
    kamui_irq_restore_vector();
    return 0;
}

int kamui_irq_driver_init(KmDriver *drv)
{
    KmIrqState *state;
    int i;

    drv->close = kmiLogFileOpen;
    state = drv->state;
    memset(state, 0, sizeof(KmIrqState));
    state->default_handler = kamui_irq_default_handler;
    state->max_handlers = 32;
    for (i = 0; i < state->max_handlers; i++) {
        state->entries[i].handler = (void (*)(void *, unsigned int))kamui_irq_default_handler;
        state->entries[i].field4 = 0;
        state->entries[i].field8 = 0;
        state->entries[i].param = 0;
    }
    if (kmy_init_flags == 0x10000) {
        kamui_irq_install_vector((unsigned int)kamui_irq_dispatch_trampoline);
    } else {
        kamui_irq_install_vector((unsigned int)kamui_irq_dispatch_direct);
    }
    state->field_230 = 14;
    state->field_234 = 0;
    return 0;
}

int kamui_irq_driver_register(void)
{
    km_irq_driver_init = kamui_irq_driver_init;
    return driver_add(driver_object, km_irq_driver, &km_irq_state);
}

void kamui_irq_install_vector(unsigned int handler)
{
    unsigned int previous;
    KmIrqState *state = &km_irq_state;

    state->interrupt_mask = _builtin_get_imask();
    state->saved_mask0 = MASK0;
    state->saved_mask2 = MASK2;
    _builtin_set_imask(15);
    previous = VECTOR;
    if (handler != previous) {
        state->old_vector = previous;
        state->new_vector = handler;
        VECTOR = handler;
    }
    MASK0 = 0;
    MASK2 = 0;
    CLEAR0 = ~0U;
    CLEAR2 = ~0U;
    state->active_mask0 = 0x280fec;
    state->active_mask2 = 14;
    MASK0 = state->active_mask0;
    MASK2 = state->active_mask2;
    _builtin_set_imask(state->interrupt_mask & 15);
}

void kamui_irq_restore_vector(void)
{
    unsigned int previous;
    KmIrqState *state = &km_irq_state;

    state->interrupt_mask = _builtin_get_imask();
    state->saved_mask0 = MASK0;
    state->saved_mask2 = MASK2;
    _builtin_set_imask(15);
    previous = VECTOR;
    if (state->new_vector != previous)
        VECTOR = state->old_vector;
    MASK0 = 0;
    MASK2 = 0;
    CLEAR0 = ~0U;
    CLEAR2 = ~0U;
    state->active_mask0 = 0;
    state->active_mask2 = 0;
    MASK0 = state->active_mask0;
    MASK2 = state->active_mask2;
    _builtin_set_imask(state->interrupt_mask & 15);
}
