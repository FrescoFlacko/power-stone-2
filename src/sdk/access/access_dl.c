/* @unit 0c18e8bc-0c18ecb4 @fill 00 */
extern unsigned int access_dl_ip_address;
typedef struct ethernet_header *sa2_ethernet_header_ptr;
typedef struct net_iface *sa2_net_iface_ptr;
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef struct _AT_Vptr {
    Uint32 buff;
    Uint8 type;
} AT_Vptr;
typedef struct {
    Sint16 len;
    AT_Vptr vptr;
} AT_VptrArray;
typedef struct _AT_MaxBuffs {
    Sint32 bufnum;
    Sint32 total_len;
    AT_VptrArray buffers[12];
} AT_MaxBuffs;
struct net_iface {
    Uint8 kind;
    Uint8 state;
    Uint8 pad2[2];
    Sint32 mtu;
    Uint32 addr;
    Uint32 broadcast;
    Uint32 network;
    Uint32 mask;
    Uint16 htype;
    Uint8 hlen;
    Uint8 pad_1b;
    Uint8 haddr[6];
    Sint8 bcast[6];
    Uint8 pad_28[4];
    void *statistics;
};
extern Sint32 net_arp_receive(Uint8 *data, Sint32 size, Uint16 offset, Sint32 ifno);
extern Sint32 net_ipv4_receive_datagram(Uint8 *data, Sint32 size, Uint16 offset, Sint32 ifno);
extern Uint32 ip_addr, netmask, broadcast;
extern Sint32 net_iface_get_count(void);
extern Sint32 net_iface_init_slot(Sint32 interface_number);
extern Sint32 net_iface_open_slot(Sint32 interface_number);
extern Sint32 net_iface_close_slot(Sint32 interface_number);
extern Sint32 net_packet_serialize_and_send(AT_MaxBuffs *buffs, Sint32 interface_number);
extern Uint16 access_os_htons(Uint16 value);
extern void access_os_set_vptr_local(AT_Vptr *pointer, void *address);
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
struct ethernet_header {
    Uint8 dest[6];
    Uint8 source[6];
    Uint16 type;
    Uint16 reserve;
};
struct ethernet_header_pool {
    struct ethernet_header header[4];
    Sint32 used;
};
extern struct ethernet_header_pool access_dl_headers;
extern struct net_iface access_net_ifaces[4];
extern Sint32 access_dl_interface_count;
extern struct ethernet_header access_dl_ether_header;
int network_channel_table_initialize(void);
int network_channel_table_close_all(void);
int network_channel_open_configured(unsigned int address, unsigned int mask, unsigned int broadcast_address,
               int interface_number);
int network_channel_set_open_value(unsigned int mask, int interface_number);
int network_channel_close_slot(int interface_number);
int network_channel_read_state(int interface_number);
int network_channel_find_by_id(unsigned int ip);
sa2_net_iface_ptr network_channel_get_open_slot(int index);
sa2_net_iface_ptr network_channel_get_slot(int index);
sa2_ethernet_header_ptr network_channel_get_header(void);
int network_header_zero_result(struct ethernet_header *header);
int access_dl_send(AT_MaxBuffs *buffers, unsigned char *hardware, unsigned short type, int ifno);
int access_dl_recv(unsigned char *packet, int length, int interface_number);
void *access_dl_get_card_statistics(void);
int runtime_zero_query(void);
unsigned int access_dl_get_ip_address(void);

int network_channel_table_initialize(void)
{
    int ifnum;
    if ((access_dl_interface_count = net_iface_get_count()) == -1) {
        return -1;
    }
    for (ifnum = 0; access_dl_interface_count > ifnum; ifnum++) {
        if (net_iface_init_slot(ifnum) != 0) {
            return -1;
        }
    }
    return 0;
}

int network_channel_table_close_all(void)
{
    int count;
    int ifnum;
    if ((count = net_iface_get_count()) == -1) {
        return -1;
    }
    for (ifnum = 0; count > ifnum; ifnum++) {
        if (net_iface_close_slot(ifnum) != 0) {
            return -1;
        }
    }
    return 0;
}

int network_channel_open_configured(unsigned int address, unsigned int mask, unsigned int broadcast_address,
               int interface_number)
{
    if (access_net_ifaces[interface_number].state == 2) {
        return -1;
    }
    access_net_ifaces[interface_number].addr = address;
    access_net_ifaces[interface_number].network = address & mask;
    access_net_ifaces[interface_number].broadcast = broadcast_address;
    access_net_ifaces[interface_number].mask = mask;
    if (net_iface_open_slot(interface_number) != 0) {
        return -1;
    }
    return 0;
}

int network_channel_set_open_value(unsigned int mask, int interface_number)
{
    if (access_net_ifaces[interface_number].state == 2) {
        access_net_ifaces[interface_number].mask = mask;
    } else {
        return -1;
    }
    return 0;
}

int network_channel_close_slot(int interface_number)
{
    if (net_iface_close_slot(interface_number) != 0) {
        return -1;
    }
    return 0;
}

int network_channel_read_state(int interface_number)
{
    return access_net_ifaces[interface_number].state;
}

int network_channel_find_by_id(unsigned int ip)
{
    int count;
    int ifnum;
    if ((count = net_iface_get_count()) == -1) {
        return -1;
    }
    for (ifnum = 0; count > ifnum; ifnum++) {
        if (access_net_ifaces[ifnum].addr == ip) {
            return ifnum;
        }
    }
    return -1;
}

sa2_net_iface_ptr network_channel_get_open_slot(int index)
{
    if (access_dl_interface_count > index) {
        if (access_net_ifaces[index].state == 2) {
            return &access_net_ifaces[index];
        }
    }
    return ((void *)0);
}

sa2_net_iface_ptr network_channel_get_slot(int index)
{
    if (access_dl_interface_count > index) {
        return &access_net_ifaces[index];
    }
    return ((void *)0);
}

sa2_ethernet_header_ptr network_channel_get_header(void)
{
    return access_dl_headers.header;
}

int network_header_zero_result(struct ethernet_header *header)
{
    if (header == ((void *)0)) {
        return 0;
    }
    return 0;
}

int access_dl_send(AT_MaxBuffs *buffers, unsigned char *hardware, unsigned short type, int ifno)
{
    Sint32 count;
    struct ethernet_header *header;
    struct net_iface *entry;
    if ((header = network_channel_get_header()) == ((void *)0)) {
        return -1;
    }
    entry = &access_net_ifaces[ifno];
    switch (entry->htype) {
    case 1:
        memcpy(header->source, entry->haddr, entry->hlen);
        memcpy(header->dest, hardware, entry->hlen);
        if (type == 4) {
            header->type = access_os_htons(0x0806);
        } else if (type == 0) {
            header->type = access_os_htons(0x0800);
        } else {
            network_header_zero_result(header);
            return -1;
        }
        break;
    default:
        network_header_zero_result(header);
        return -1;
    }
    count = buffers->bufnum;
    memcpy(access_dl_ether_header.dest, header->dest, 6);
    memcpy(access_dl_ether_header.source, header->source, 6);
    memcpy(&access_dl_ether_header.type, &header->type, 2);
    access_os_set_vptr_local(&buffers->buffers[count].vptr, &access_dl_ether_header);
    buffers->buffers[count].len = ((6 * 2) + 2);
    buffers->bufnum++;
    if (net_packet_serialize_and_send(buffers, ifno) != 0) {
        network_header_zero_result(header);
        return -1;
    }
    network_header_zero_result(header);
    return 0;
}

int access_dl_recv(unsigned char *packet, int length, int interface_number)
{
    Uint8 *data = packet;
    Sint32 size = length;
    struct ethernet_header header;
    struct ethernet_header *hp;
    Uint16 proto;
    switch (access_net_ifaces[interface_number].htype) {
    case 1:
        memcpy(header.dest, packet, 6);
        memcpy(header.source, packet + 6,
               6);
        memcpy(&header.type, packet + (6 * 2),
               2);
        hp = &header;
        if (hp->type == access_os_htons(0x0806)) {
            proto = 4;
        } else if (hp->type == access_os_htons(0x0800)) {
            proto = 0;
        } else {
            return -1;
        }
        break;
    default:
        return -1;
    }
    switch (proto) {
    case 0:
        if (net_ipv4_receive_datagram(data, size, ((6 * 2) + 2), interface_number) != 0) {
            return -1;
        }
        return 0;
    case 4:
        if (net_arp_receive(data, size, ((6 * 2) + 2), interface_number) !=
            0) {
            return -1;
        }
        return 0;
    }
    return -1;
}

void *access_dl_get_card_statistics(void)
{
    struct net_iface *entry;
    entry = network_channel_get_open_slot(0);
    return entry->statistics;
}

int runtime_zero_query(void)
{
    return 0;
}

unsigned int access_dl_get_ip_address(void)
{

    memcpy(&access_dl_ip_address, &access_net_ifaces[0].addr, sizeof(access_dl_ip_address));
    return access_dl_ip_address;
}
