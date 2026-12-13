/* @unit 0c2e1f20-0c2e1f90 @fill EE @poolalign 16 */
typedef struct {
    int reserved0[3];
    unsigned int count;
    int reserved1[14];
    unsigned int passes[1][2];
} RenderPacket;

extern int kamui_is_native_buffer_desc(RenderPacket *);

int kmySetPassInfo(RenderPacket *packet, unsigned int index, unsigned int info)
{
    if (kamui_is_native_buffer_desc(packet)) {
        RenderPacket *p = packet;
        if (index < p->count) {
            unsigned int v = info;
            if (index + 1 != p->count) {
                v |= 0x10000000U;
            } else {
                v &= ~0x10000000U;
            }
            p->passes[index][0] = v;
        } else {
            return 0xeeee;
        }
    } else {
        return 0xeeee;
    }
    return 0;
}
