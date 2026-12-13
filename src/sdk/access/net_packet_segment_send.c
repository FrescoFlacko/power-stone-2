/* @unit 0c197d7c-0c197e54 @fill 00 */
typedef struct Buffer {
    void *data;
    signed char kind;
} Buffer;
typedef struct Segment {
    short length;
    Buffer payload;
} Segment;
typedef struct Packet {
    int count;
    int total_length;
    Segment segments[1];
} Packet;
typedef struct Device {
    unsigned char kind;
} Device;
extern Device *network_channel_get_open_slot(int);
extern void access_os_set_vptr_local(Buffer *, void *);
extern void access_os_vmemcpy(Buffer *, const Buffer *, unsigned short);
extern int net_socket_send_checked(const void *, int);
extern void request_ring_push(void *, const void *, int);
#define SEND_BUFFER ((char *)0x0c8b57a8)
#define SEND_QUEUE ((void *)0x0c8a73e0)

int net_packet_serialize_and_send(Packet *packet, int device_index)
{
    Device *device;
    Buffer output;
    int i;
    int length = 0;
    char *cursor;

    if ((device = network_channel_get_open_slot(device_index)) == 0)
        return -1;

    cursor = SEND_BUFFER;
    for (i = packet->count; i > 0; i--) {
        access_os_set_vptr_local(&output, cursor);
        access_os_vmemcpy(&output, &packet->segments[i - 1].payload, packet->segments[i - 1].length);
        cursor += packet->segments[i - 1].length;
        length += packet->segments[i - 1].length;
    }

    if (device->kind != 1)
        return -1;
    if (!net_socket_send_checked(SEND_BUFFER, length))
        return 0;
    return -1;
}

int net_packet_enqueue_outbound(const void *packet, int length)
{
    request_ring_push(SEND_QUEUE, packet, length);
    return 0;
}
