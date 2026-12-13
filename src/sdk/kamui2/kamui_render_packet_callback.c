/* @unit 0c2e1fe0-0c2e2028 @fill EE @poolalign 32 */
typedef struct {
    unsigned int reserved[5];
    void (*callback)(unsigned int *);
} RenderPacket;

int kamui_is_native_buffer_desc(RenderPacket *packet);

int kamui_set_render_packet_callback(RenderPacket *packet, void (*callback)(unsigned int *))
{
    RenderPacket *destination;

    if (!kamui_is_native_buffer_desc(packet) || callback == 0)
        return 0xEEEE;
    destination = packet;
    destination->callback = callback;
    return 0;
}
