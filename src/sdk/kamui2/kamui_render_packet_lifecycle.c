/* @unit 0c2e1b40-0c2e1c80 @fill 00 @shc 5.1r13 -extra=a=800 */

#define RENDER_STATE (&kamui_native_buffer)

typedef struct {
    int index;
    char reserved[40];
} Packet;

typedef struct {
    char reserved[0x248];
    unsigned mask;
    unsigned count;
    unsigned reserved_word;
    Packet packets[8];
} RenderState;

extern RenderState kamui_native_buffer;
typedef volatile struct { Packet packets[8]; } PacketTable;
extern PacketTable kmy_render_packet_table;

int kamui_render_packet_is_valid(Packet *candidate);
int kmyGetRenderPacket(RenderState *state, Packet **out);
int kmyInitializeAllRenderPackets(void);
int kmyInitializeRenderPacket(void);
int kmyReleaseRenderPacket(Packet *packet);
int utility_return_zero(void);

int kamui_render_packet_is_valid(Packet *candidate)
{
    register RenderState *rs = RENDER_STATE;
    int found = 0;
    int present = 1;
    register unsigned int span = sizeof(rs->packets);
    register Packet *packet = rs->packets;
    do {
        if (packet == candidate)
            found = present;
        ++packet;
    } while ((char *)packet < (char *)rs->packets + span);
    return found;
}

int kmyGetRenderPacket(RenderState *state, Packet **out)
{
    if (state != 0) {
        RenderState *context = state;
        int i;
        for (i = 0; i < 8; ++i) {
            if (!(context->mask & (1 << i))) {
                context->mask |= 1 << i;
                context->packets[i].index = i;
                ++context->count;
                *out = &context->packets[i];
                break;
            }
        }
        return 0;
    }
    return 0xeeee;
}

int kmyInitializeAllRenderPackets(void)
{
    int i;
    for (i = 0; i < 8; i++)
        kmy_render_packet_table.packets[i].index = i;
    return 0;
}

int kmyInitializeRenderPacket(void)
{
    return 0x0;
}

int kmyReleaseRenderPacket(Packet *packet)
{
    if (!kamui_render_packet_is_valid(packet))
        return 0xeeee;
    {
        register RenderState *rs = RENDER_STATE;
        register Packet *p = packet;
        rs->mask &= ~(1 << p->index);
        rs->count--;
    }
    return 0;
}

static int kmy_render_packet_nop(void);
int utility_return_zero(void)
{
    if (0U) return kmy_render_packet_nop();
    return 0x0;
}

static int kmy_render_packet_nop(void)
{
    return 0;
}
