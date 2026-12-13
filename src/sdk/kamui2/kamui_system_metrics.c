/* @unit 0c2b7f40-0c2b8094 @fill 00 @poolalign 32 */
typedef unsigned int U32;
typedef struct { U32 start; U32 reserved; U32 a; U32 b; U32 c; U32 d; } KamuiMemory;
typedef struct {
    char reserved0[0x730];
    char block_a[160];
    char reserved1[0x82c - 0x7d0];
    U32 vertex_count, strip_count, polygon_count, frame_count;
    KamuiMemory memory;
    char block_b[160];
    U32 counters[8];
    U32 load_ring[8];
    U32 reserved2;
    U32 load_index;
} KamuiState;
typedef struct {
    U32 flags;
    U32 load[8];
    U32 counters[8];
    U32 polygon_count, zero, frame_count, vertex_count, strip_count;
    U32 memory_c, memory_d, memory_b, memory_a;
    char block_a[160];
    char block_b[160];
    U32 free_a, free_b;
} KamuiMetrics;
extern KamuiState gd_callback_state;
extern void kamui_mem_copy(void *, void *, U32);
#define KM_COUNTER(type, address) (*(const volatile type *)(address))
#define KM_FREE_A KM_COUNTER(U32, 0x0c8bffa8)
#define KM_FREE_B KM_COUNTER(int, 0x0c8bffb0)

/* Kamui: fill the requested groups of the system metrics record (flags bit per group). */
int kmGetSystemMetrics(KamuiMetrics *metrics)
{
    U32 i, index;

    if (metrics->flags & 1) {
        kamui_mem_copy(metrics->block_a, gd_callback_state.block_a, 160);
        kamui_mem_copy(metrics->block_b, gd_callback_state.block_b, 160);
    }
    if (metrics->flags & 2) {
        index = gd_callback_state.load_index - 1;
        for (i = 0; i < 8; i++) {
            index &= 7;
            metrics->load[i] = gd_callback_state.load_ring[index--] * 128 / 100;
        }
        for (i = 0; i < 8; i++)
            metrics->counters[i] = gd_callback_state.counters[i];
    }
    if (metrics->flags & 4) {
        metrics->vertex_count = gd_callback_state.polygon_count;
        metrics->strip_count = gd_callback_state.frame_count;
        metrics->polygon_count = gd_callback_state.vertex_count;
        metrics->zero = 0;
        metrics->frame_count = gd_callback_state.strip_count;
    }
    if (metrics->flags & 16) {
        KamuiMemory *m = &gd_callback_state.memory;
        metrics->memory_c = m->c - m->start;
        metrics->memory_d = ((m->d - m->start) & 0xfffff) << 2;
        metrics->memory_a = m->a - m->start;
        metrics->memory_b = m->b - m->start;
    }
    if (metrics->flags & 8) {
        metrics->free_a = KM_FREE_A;
        metrics->free_b = KM_FREE_B;
    }
    return 0;
}
