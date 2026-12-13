/* @unit 0c2e19a0-0c2e1a48 @fill 00 @shc 5.1r13 -extra=a=800 -speed */
typedef struct {
    int pad[4];
    unsigned int upper_limit;
    unsigned int write_limit;
    unsigned int end;
    int pad2[3];
    unsigned int lower_limit;
} Buffer;

typedef struct {
    unsigned int pad[6];
    Buffer buffer;
} RenderContext;

extern int kamui_is_native_buffer_desc(RenderContext *);

int kamui_adjust_render_buffer_end(RenderContext *context, int grow, int size)
{
    unsigned int end;
    unsigned int trial;
    int amount;
    int delta;
    int zero = 0;
    int result;
    Buffer *buffer;

    result = zero;
    if (!kamui_is_native_buffer_desc(context))
        return 0xeeee;
    buffer = &context->buffer;
    end = buffer->end;
    trial = end + size - 256;
    amount = size & -32;
    if (grow != 0) {
        if (trial < buffer->upper_limit) {
            delta = amount;
        } else {
            result = 0xeeee;
            delta = zero;
        }
    } else {
        if (trial > buffer->lower_limit) {
            delta = -amount;
        } else {
            result = 0xeeee;
            delta = zero;
        }
    }
    end += delta;
    buffer->end = end;
    buffer->write_limit = buffer->end - 256;
    return result;
}
