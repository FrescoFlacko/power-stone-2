/* @unit 0c2b6f60-0c2b7178 @fill 00 @poolalign 32 -extra=a=800 -noloop -speed */
typedef volatile unsigned int VU32;
typedef struct {
    unsigned int size;
    unsigned int flags;
    struct { unsigned int pad[5]; unsigned int size; unsigned int pad2; unsigned int addr; } **surfaces;
    unsigned int buffers;
    unsigned int vsync;
    unsigned int pad14;
    int entries;
    unsigned int heap_size;
    unsigned int heap;
    unsigned int pad24;
    unsigned int work_flags;
} SystemConfig;
typedef struct {
    char pad000[40];
    unsigned int interlace;
    unsigned int sync_enabled;
    char pad030[24];
    unsigned int display_mode;
    char pad04c[1932];
    unsigned int native[2];
    unsigned int frame[4];
    char pad7f0[4];
    unsigned int allocated;
    unsigned int allocator;
    char pad7fc[48];
    unsigned int frame_rate;
    unsigned int counts[3];
    char pad83c[24];
    unsigned int list_state[8][5];
    char pad8f4[72];
    unsigned int configured;
    char pad940[32];
    unsigned int texture_bank;
} KamuiState;
extern KamuiState gd_callback_state;
extern VU32 kmi_work;
extern VU32 kmi_nbuf_count;
extern VU32 kmi_frame_buffer_count;
extern VU32 kmi_native_buffers;
extern VU32 kmi_frame_buffer_0;
extern VU32 kmi_frame_buffer_1[];
extern VU32 kmi_pass_count;
extern int kmiCheckSysConfigSetting(SystemConfig *);
extern int kmyInitAllocator(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int *);
extern void kmyEnableASyncCopy(int);
extern void kamui_set_display_sync(int, unsigned int);
extern void kmiFLWCTRLInitFLWControl(void);
extern int kmiCalculateWorkSize(SystemConfig *);
extern int kmiSetNativeBufferInfo(SystemConfig *);
extern int kmiAllocateFB(SystemConfig *);
extern int kmiSetVertexBufferBase(SystemConfig *);
extern int kmiInitVertexBufferDesc(SystemConfig *);
extern int kmiSetFBSurfaceDesc(SystemConfig *);
extern int kmiSetDisplayClipSize(void);
extern void kamui_zero_memory(unsigned int, unsigned int);
extern int kmySetDisplayFrameBuffer(unsigned int, unsigned int);

#pragma inline(kmi_calc_work_size, kmi_set_native_buf_info, kmi_alloc_fb, kmi_set_vbuf_base, kmi_init_vbuf_desc, kmi_set_fb_surf_desc)
static int kmi_calc_work_size(SystemConfig *c) { return kmiCalculateWorkSize(c); }
static int kmi_set_native_buf_info(SystemConfig *c) { return kmiSetNativeBufferInfo(c); }
static int kmi_alloc_fb(SystemConfig *c) { return kmiAllocateFB(c); }
static int kmi_set_vbuf_base(SystemConfig *c) { return kmiSetVertexBufferBase(c); }
static int kmi_init_vbuf_desc(SystemConfig *c) { return kmiInitVertexBufferDesc(c); }
static int kmi_set_fb_surf_desc(SystemConfig *c) { return kmiSetFBSurfaceDesc(c); }

int kmSetSystemConfiguration(unsigned int *raw)
{
    SystemConfig *config = (SystemConfig *)raw;
    unsigned int i, j;
    kmiCheckSysConfigSetting(config);
    if (config->flags & 0x100)
        gd_callback_state.texture_bank = 1;
    else
        gd_callback_state.texture_bank = 0;
    kmyInitAllocator(gd_callback_state.allocator, config->entries, config->heap, config->heap_size,
                     (unsigned int *)config->heap + config->entries * 24U / 4);
    if (config->flags & 0x100000U) kmyEnableASyncCopy(1); else kmyEnableASyncCopy(0);
    if (config->flags & 2) {
        gd_callback_state.sync_enabled = 1;
        kamui_set_display_sync(1, config->vsync);
    } else {
        gd_callback_state.sync_enabled = 0;
        kamui_set_display_sync(0, 0);
    }
    kmiFLWCTRLInitFLWControl();
    kmi_calc_work_size(config);
    kmi_set_native_buf_info(config);
    kmi_alloc_fb(config);
    kmi_set_vbuf_base(config);
    kmi_init_vbuf_desc(config);
    kmi_set_fb_surf_desc(config);
    kmiSetDisplayClipSize();
    i = 0;
    do {
        (&kmi_native_buffers)[i] = gd_callback_state.native[i];
        i++;
    } while (i < 2);
    for (i = 0; i < config->buffers; i++) {
        (&kmi_frame_buffer_0)[i] = gd_callback_state.frame[i];
        if (config->flags & 1)
            { unsigned int sz = config->surfaces[i]->size; kamui_zero_memory(config->surfaces[i]->addr + 0xa5000000U, sz); }
    }
    gd_callback_state.frame_rate = 30;
    gd_callback_state.allocated = 0;
    kmi_work = config->work_flags;
    kmi_nbuf_count = 2;
    kmi_frame_buffer_count = config->buffers;
    kmi_pass_count = gd_callback_state.display_mode;
    gd_callback_state.counts[0] = 0;
    gd_callback_state.counts[1] = 0;
    gd_callback_state.counts[2] = 0;
    {
        unsigned int lim = 20;
        i = 0;
        do {
            j = 0;
            do {
                *(unsigned int *)(j + (char *)gd_callback_state.list_state[i]) = 0;
                j = j + 4;
            } while (j < lim);
            i++;
        } while (i < 8);
    }
    if (gd_callback_state.sync_enabled || gd_callback_state.interlace)
        kmySetDisplayFrameBuffer(((unsigned int *)&kmi_frame_buffer_0)[0], kmi_frame_buffer_1[0]);
    gd_callback_state.configured = 1;
    return 0;
}
