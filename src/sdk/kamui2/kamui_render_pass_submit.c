/* @unit 0c2e21a0-0c2e2284 @fill 00 @poolalign 32 */
typedef struct {
    unsigned int pad;
    unsigned int stride;
    unsigned int scale;
    unsigned int configuration;
    unsigned int reserved;
    unsigned int x_clip;
    unsigned int y_clip;
    unsigned int pad2[2];
    unsigned int format;
} RenderRegisters;

typedef struct {
    unsigned int pad[2];
    unsigned int start;
    unsigned int end;
} RenderBuffer;

typedef struct {
    unsigned int pad[6];
    RenderBuffer buffer;
    unsigned int pad2[24];
    RenderRegisters *registers;
} RenderContext;

typedef struct {
    unsigned char pad[0x3b4];
    unsigned int format;
} RenderCache;

#define render_busy (*(int *)0x0c8d0684)
#define render_cache (*(RenderCache *)0x0c8d5f90)
extern int kamui_is_native_buffer_desc(RenderContext *);
extern void kmyResetRenderer(void);
extern void kmiWriteRegister(int, unsigned int);

int kamui_submit_render_pass(RenderContext *context, unsigned int tile_base, unsigned int region)
{
    struct {
        union { RenderContext *context; unsigned int region_word; } saved;
        unsigned int tile_base;
        unsigned int region;
    } args;
    RenderRegisters *registers;
    RenderBuffer *buffer;
    unsigned int old_format;

    (void)&args;
    args.saved.context = context;
    args.tile_base = tile_base;
    args.region = region;

    if (!kamui_is_native_buffer_desc(args.saved.context) || render_busy)
        return 0xeeee;
    buffer = &args.saved.context->buffer;
    registers = args.saved.context->registers;
    old_format = render_cache.format;
    render_cache.format = (unsigned short)registers->format;
    if (old_format != render_cache.format)
        kmyResetRenderer();

    args.saved.region_word = (args.region << 4) >> 6;
    kmiWriteRegister(0x2c, buffer->end);
    kmiWriteRegister(0x20, buffer->start);
    kmiWriteRegister(0xf4, registers->format);
    kmiWriteRegister(0x48, registers->stride);
    kmiWriteRegister(0x8c, registers->scale);
    kmiWriteRegister(0x88, registers->configuration & -16);
    kmiWriteRegister(0x68, registers->x_clip);
    kmiWriteRegister(0x6c, registers->y_clip);
    kmiWriteRegister(0x4c, args.saved.region_word);
    kmiWriteRegister(0x60, args.tile_base + 0x1000000);
    kmiWriteRegister(0x14, 1);
    return 0;
}
