/* @unit 0c2e22a0-0c2e2380 @fill 00 @poolalign 32 */
typedef struct {
    unsigned int reserved0, control, pitch, base;
    unsigned int reserved16, clip_x, clip_y, reserved28[2], mode;
} RenderState;
typedef struct { unsigned int reserved[2], tile_base, object_base; } RenderList;
typedef struct { char reserved0[24]; RenderList list; char reserved40[96]; RenderState *render; } KamuiContext;
typedef struct { unsigned int reserved[7], object_limit, reserved32[3], tile_limit; } RenderPacket;
typedef struct { char reserved[948]; unsigned int mode; } RenderGlobals;

extern int kamui_is_native_buffer_desc(KamuiContext *);
extern void kmyResetRenderer(void);
extern void kmiWriteRegister(unsigned int, unsigned int);
#define RENDER (*(RenderGlobals *)0x0c8d5f90)
#define SKIP_OBJECT_LIMIT (*(int *)0x0c8d0684)

int kmyStartRender(KamuiContext *context, RenderPacket *packet)
{
    struct { RenderPacket *packet; KamuiContext *context; } args;
    RenderPacket *active;
    RenderState *state;
    RenderList *list;
    KamuiContext *checked;
    unsigned int old_mode;

    (void)&args;
    args.context = context;
    args.packet = packet;
    if (!kamui_is_native_buffer_desc(args.context) || !args.packet)
        return 0xEEEE;
    checked = args.context;
    list = &checked->list;
    state = checked->render;
    active = args.packet;
    old_mode = RENDER.mode;
    RENDER.mode = (unsigned short)state->mode;
    if (old_mode != RENDER.mode)
        kmyResetRenderer();
    kmiWriteRegister(0x2c, list->object_base);
    kmiWriteRegister(0x20, list->tile_base);
    kmiWriteRegister(0xf4, state->mode);
    kmiWriteRegister(0x48, state->control);
    kmiWriteRegister(0x8c, state->pitch);
    kmiWriteRegister(0x88, state->base & ~15);
    kmiWriteRegister(0x68, state->clip_x);
    kmiWriteRegister(0x6c, state->clip_y);
    kmiWriteRegister(0x4c, active->tile_limit);
    if (!SKIP_OBJECT_LIMIT)
        kmiWriteRegister(0x60, active->object_limit);
    kmiWriteRegister(0x14, 1);
    return 0;
}
