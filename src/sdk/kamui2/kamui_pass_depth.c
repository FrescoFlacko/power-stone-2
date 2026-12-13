/* @unit 0c2ca680-0c2ca764 @fill 00 @poolalign 32 */
typedef struct {
    unsigned int pad;
    unsigned int stride;
    unsigned int pad2[2];
    unsigned int format;
    unsigned int x_clip;
    unsigned int y_clip;
} RenderRegisters;

typedef struct {
    unsigned int base;
    unsigned int size;
    unsigned int start;
    unsigned int end;
    unsigned int dimensions;
    unsigned int pad[4];
    unsigned int limit;
} RenderBuffer;

typedef struct {
    unsigned int pad;
    unsigned int width;
    unsigned int height;
    unsigned int depth;
    unsigned int pad2[2];
    RenderBuffer buffer;
    unsigned int pad3[18];
    RenderRegisters *registers;
} RenderContext;

typedef struct {
    RenderContext *pass;
} KamuiNativeBuffer;

extern int kamui_is_native_buffer_desc(RenderContext *);
extern KamuiNativeBuffer kamui_native_buffer;
extern unsigned int kmy_sysbus_feature_mask;
extern volatile unsigned int km_display_x_clip;
extern volatile unsigned int km_display_y_clip;
extern volatile unsigned int km_display_format;
extern volatile unsigned int km_display_stride;

int kmySetPassDepth(RenderContext *context, unsigned int width, unsigned int height,
                    unsigned int depth)
{
    RenderBuffer *buffer;
    RenderContext *pass;
    RenderRegisters *registers;

    if (!kamui_is_native_buffer_desc(context))
        return 0xeeee;
    pass = kamui_native_buffer.pass;
    if (0U)
        pass->pad = 0;
    pass = context;
    buffer = &pass->buffer;
    registers = pass->registers;
    pass->depth = depth;
    pass->width = width;
    pass->height = height;
    *(unsigned int *)((char *)pass + 56) = ((height - 1) << 16) | (width - 1);
    buffer->start = buffer->base;
    buffer->end = (buffer->base + buffer->size) -
                  (pass->width * pass->height * pass->depth * 24);
    if (kmy_sysbus_feature_mask & 128)
        buffer->end -= 24;
    buffer->limit = buffer->end - 256;
    registers->x_clip = km_display_x_clip;
    registers->y_clip = km_display_y_clip;
    registers->format = km_display_format;
    registers->stride = km_display_stride;
    return 0;
}
