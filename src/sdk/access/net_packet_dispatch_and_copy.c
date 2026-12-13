/* @unit 0c18d60c-0c18d914 @fill 00 */

extern void *memcpy(void *, const void *, unsigned int);

typedef struct {
    short length;
    unsigned int address;
} SourceFragment;

typedef struct {
    short command;
    signed char count;
    SourceFragment fragments[1];
} FragmentRequest;

typedef struct {
    short length;
    unsigned int descriptor[2];
} PacketFragment;

typedef struct {
    int count;
    int length;
    PacketFragment fragments[1];
} Packet;

typedef struct {
    int first;
    int second;
    short length;
} LookupRequest;

typedef struct {
    short channel;
    unsigned int value;
} ChannelRequest;

typedef struct {
    unsigned int value;
    unsigned char mode;
} ChannelOption;

typedef struct {
    int handle;
    unsigned char address[6];
    short port;
} AddressRequest;

typedef union {
    unsigned int words[2];
    unsigned char bytes[6];
} Address;

typedef struct {
    unsigned int pointer;
    signed char mode;
} Entry;

extern Packet *access_os_alloc_buffs(void);
extern void access_os_set_vptr_external(void *, unsigned int);
extern int net_ipv4_listener_send(Packet *, short, short, short, short, short, short, short);
extern void access_os_free_buffs(Packet *);
extern int access_ip_set_netmask_route(int, int, int);
extern int access_ip_route_add(int, int, int, short, int, int);
extern int access_ip_route_del(int, int, int, int);
extern int access_ip_route_list(short, const ChannelOption *, int);
extern int net_arp_table_add(int, const Address *, short);
extern int net_arp_table_delete(int, const Address *);
extern int net_arp_list(short, const ChannelOption *);
extern void access_os_vmemcpy(void *, const unsigned int *, int);
extern void access_os_inc_vptr(void *, int);
extern void net_packet_copy_to_callback(int, short, Packet *, int, int, short);

extern int access_ip_addr;
extern int access_ip_netmask;
extern int access_ip_broadcast;

int net_packet_send_fragments(FragmentRequest *request)
{
    Packet *packet = access_os_alloc_buffs();
    unsigned int i, j;
    int result;

    packet->count = i = request->count;
    packet->length = 0;
    j = 0;
    while (i > 0) {
        i--;
        access_os_set_vptr_external(packet->fragments[j].descriptor, request->fragments[i].address);
        packet->fragments[j].length = request->fragments[i].length;
        packet->length += packet->fragments[j].length;
        j++;
    }
    result = net_ipv4_listener_send(packet, request->command & 63, 0, 30, 0, 0, 0, 0);
    access_os_free_buffs(packet);
    if (result < 0)
        return result;
    return 0;
}

int net_channel_lookup_and_send(LookupRequest *request)
{
    int first = request->first;
    int result;

    if (!access_ip_addr && !access_ip_netmask && !access_ip_broadcast)
        result = access_ip_set_netmask_route(request->second, access_ip_netmask, access_ip_addr);
    else
        result = access_ip_set_netmask_route(first, access_ip_netmask, access_ip_addr);
    return access_ip_route_add(first, result, request->second, request->length, 0, 0);
}

int net_channel_lookup_and_recv(LookupRequest *request)
{
    int first = request->first;
    int result = access_ip_set_netmask_route(first, access_ip_netmask, access_ip_addr);

    return access_ip_route_del(first, result, request->second, 0);
}

int net_channel_set_option_sync(ChannelRequest *request)
{
    ChannelOption option;

    option.value = request->value;
    option.mode = 3;
    return (unsigned short)access_ip_route_list(request->channel, &option, 0);
}

int net_address_bind_port(AddressRequest *request)
{
    Address address;

    memcpy(address.bytes, request->address, 6);
    return net_arp_table_add(request->handle, &address, request->port);
}

int net_address_connect(AddressRequest *request)
{
    Address address;

    memcpy(address.bytes, request->address, 6);
    return net_arp_table_delete(request->handle, &address);
}

int net_channel_set_option_async(ChannelRequest *request)
{
    ChannelOption option;

    option.value = request->value;
    option.mode = 3;
    return (unsigned short)net_arp_list(request->channel, &option);
}

int net_packet_copy_to_buffer(unsigned int destination, Packet *packet, int length)
{
    Entry cursor;
    int i;

    access_os_set_vptr_external(&cursor, destination);
    for (i = 0; length; i++) {
        int part;

        if (length - packet->fragments[i].length >= 0)
            part = packet->fragments[i].length;
        else
            part = length;
        access_os_vmemcpy(&cursor, packet->fragments[i].descriptor, part);
        access_os_inc_vptr(&cursor, part);
        length -= part;
    }
    return 0;
}

int net_packet_deliver_counted(Packet *packet, int buffer, short count, int enabled, short flags)
{
    if (enabled)
        net_packet_copy_to_callback(enabled, flags | 128, packet, packet->length, buffer, count);
    return 0;
}

int net_packet_deliver_callback(Packet *packet, int buffer, int callback, int flags)
{
    if (callback)
        net_packet_copy_to_callback(callback, (short)flags | 192, packet, packet->length, buffer, 0);
    return 0;
}
