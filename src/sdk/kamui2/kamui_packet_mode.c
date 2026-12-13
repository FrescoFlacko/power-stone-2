/* @unit 0c2e1e40-0c2e1ec0 @fill 00 @poolalign 32 */
typedef struct {
    int reserved[9];
    unsigned int flags;
} RenderState;

typedef struct {
    int reserved[34];
    RenderState *state;
} RenderPacket;

extern int kamui_is_native_buffer_desc(RenderPacket *);

/* manual: Validate the packet, select its mode and optionally enable the extra flag. */
int kamui_select_interlace_field(RenderPacket *packet, int enable)
{
    RenderState *state;
    if (!kamui_is_native_buffer_desc(packet))
        return 0xeeee;
    state = packet->state;
    state->flags &= ~0x60000U;
    state->flags |= 0x20000;
    if (enable)
        state->flags |= 0x40000;
    return 0;
}
