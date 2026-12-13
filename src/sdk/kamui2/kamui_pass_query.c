/* @unit 0c2c8920-0c2c89a0 @fill 00 @poolalign 32 */
typedef struct {
    int reserved0[3];
    unsigned int count;
    int reserved1[14];
    unsigned int passes[1][2];
} RenderPacket;

extern int kamui_is_native_buffer_desc(RenderPacket *);

/* manual: Query a valid pass and clear its continuation flag in the published word. */
int kmyGetPassInfo(RenderPacket *packet, unsigned int index, unsigned int *info)
{
    if (kamui_is_native_buffer_desc(packet)) {
        RenderPacket *p = packet;
        if (index < p->count) {
            *info = p->passes[index][0];
            *info &= ~0x10000000U;
        } else {
            return 0xeeee;
        }
    } else {
        return 0xeeee;
    }
    return 0;
}
