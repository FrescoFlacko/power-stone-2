/* @unit 0c2e2840-0c2e2982 @fill 00 @shc 5.1r13 -extra=a=800 */
typedef struct { unsigned int unused, control; } RenderState;
typedef struct { char unused[136]; RenderState *render; } KamuiContext;
extern int kamui_is_native_buffer_desc(KamuiContext *);

int kmySetRenderBpp(KamuiContext *context, int format)
{
    RenderState *state;
    int bits, fallback;
    if (!kamui_is_native_buffer_desc(context))
        return 0xEEEE;
    {
        KamuiContext *render_context = context;
        state = render_context->render;
    }
    fallback = 1;
    switch (format) {
    case 3: bits = 3; break;
    case 0: goto use_default;
    case 1: bits = 0; break;
    case 2: bits = 2; break;
    case 4: bits = 4; break;
    case 5: bits = 6; break;
    default:
use_default:
        bits = fallback; break;
    }
    state->control = (state->control & ~7) | (bits & 7);
    return 0;
}

unsigned int kmySetDitherMode(KamuiContext *context, unsigned int enabled)
{
    RenderState *state;
    if (!kamui_is_native_buffer_desc(context))
        return 0xEEEE;
    state = context->render;
    if (enabled)
        state->control |= 8;
    else
        state->control &= ~8u;
    return 0;
}
