/* @unit 0c18e148-0c18e8bc @fill 00 */
/* Access arp.c (older PPP-only revision of SA2's sdk/access/arp.c): ARP_Init,
 * arp_find, ARP_PktSend, ARP_Recv, arp_set_entry, ARP_UpdateTable,
 * ARP_TableAddApi, ARP_TableDelApi, arp_free_entry, ARP_ArpList, arp_flush,
 * arp_send_reply, arp_get_hold, arp_free_hold and arp_drop_pending. */
typedef unsigned char U8;

typedef struct {
    U8 flags;
    U8 hlen;
    unsigned short htype;
    int ifno;
    void *head;
    void *tail;
    U8 timer;
    char pad11[3];
    unsigned int ip;
    U8 haddr[8];
} ArpEntry;

typedef struct {
    unsigned short htype;
    unsigned short ptype;
    U8 hlen;
    U8 plen;
    unsigned short op;
    U8 addrs[32];
} ArpPacket;

typedef struct {
    unsigned int ip;
    U8 haddr[6];
    U8 timer;
    U8 flags;
} ArpRecord;

typedef struct {
    int word0, word1;
} AT_Vptr;

typedef struct {
    char reserved[8];
    int protocol_address;
    char reserved_12[12];
    short link_type;
    unsigned char address_length;
    char reserved_27;
    U8 link_address[1];
} Interface;

typedef struct {
    short link_type, protocol_type;
    unsigned char address_length, protocol_length;
    short operation;
    U8 addresses[1];
} LinkRequest;

typedef struct {
    int in_use, size;
    short header_size, reserved;
    U8 payload[1];
} Packet;

typedef struct {
    short length;
    short reserved;
    void *buffer;
} LinkScratch;

typedef struct {
    int reserved;
    int peer;
    LinkScratch *scratch;
    int scratch_state;
    char reserved_16[8];
    char address[1];
} LinkInterface;

extern ArpEntry net_arp_table[19];
extern int net_arp_hold_allocated;

extern Interface *network_channel_get_open_slot(int);
extern int net_iface_match_address_mask(int, int);
extern int access_dl_send(void *, const void *, int, int);
extern void *memset(void *, int, unsigned int);
extern Packet *access_os_alloc_buffs(void);
extern unsigned short access_os_htons(unsigned short);
extern void *memcpy(void *, const void *, unsigned int);
extern void access_os_set_vptr_local(void *, const void *);
extern void access_os_vmemcpy(AT_Vptr *, AT_Vptr *, unsigned short);
extern void access_os_inc_vptr(AT_Vptr *, int);
extern void access_os_free_buffs(Packet *);
extern int access_mp_alloc(void *, int, int);

extern char access_ip_route_table[];
extern LinkRequest network_arp_reply_header;
#define SCRATCH_INIT (*(int *)0x0c8a8ea8)
#define SCRATCH_BLOCK ((void *)(access_ip_route_table - 0x130))
#define SCRATCH_POINTER (*(void **)0x0c8a8eb8)
#define SCRATCH_LENGTH (*(int *)0x0c8a8ebc)

extern int access_mp_free(void *);
int network_interface_clear_scratch(LinkInterface *iface);
int network_interface_flush_scratch(LinkInterface *iface);
int network_arp_send_reply(const void *address, int value, int peer);
ArpEntry *net_arp_set_entry(unsigned int ip, short htype, unsigned char hlen, unsigned char *haddr, unsigned char flags, int ifno);
int net_arp_free_entry(int index);

int net_iface_table_reset(void)
{
    int i;
    net_arp_hold_allocated = 0;


    for (i = 0; i < 19; i++) {
        ArpEntry *entry = &net_arp_table[i];

        entry->flags = 0;
        entry->tail = 0;
        entry->head = 0;
    }
    return 0;
}

void *net_iface_find_by_selector(int selector, unsigned char mask)
{
    int i;
    for (i = 0; i < 19; i++) {
        ArpEntry *entry = &net_arp_table[i];
        if ((entry->flags & mask) && entry->ip == selector) {
            if (entry->flags & 2)
                entry->timer = 20;
            else if (entry->flags & 1)
                entry->timer = 3;
            return entry;
        }
    }
    return 0;
}

int net_arp_send_peer_packet(void *packet, int address, int peer)
{
    U8 anonymous[6];
    U8 *entry;
    if ((entry = (U8 *)network_channel_get_open_slot(peer)) == 0)
        return -1;
    if (net_iface_match_address_mask(address, peer)) {
        if (access_dl_send(packet, entry + 34, 0, peer) != 0)
            return -1;
    } else {
        memset(anonymous, 0, 6);
        if (access_dl_send(packet, anonymous, 0, peer) != 0)
            return -1;
    }
    return 0;
}

int net_arp_receive(unsigned char *data, int size, unsigned short offset, int ifno)
{
    unsigned int sender_ip;
    unsigned int target_ip;
    Interface *interface;
    ArpPacket *packet;
    U8 *p;
    U8 *sender_haddr;
    ArpEntry *entry;

    if ((interface = network_channel_get_open_slot(ifno)) == 0) {
        return -1;
    }
    data += offset;
    packet = (ArpPacket *)data;
    if (access_os_htons(packet->ptype) != 0x800) {
        return -1;
    }
    if (packet->plen != 4) {
        return -1;
    }
    p = packet->addrs;
    sender_haddr = p;
    p += packet->hlen;
    memcpy(&sender_ip, p, sizeof(sender_ip));
    p += packet->plen;
    p += packet->hlen;
    memcpy(&target_ip, p, sizeof(target_ip));
    if (target_ip != interface->protocol_address) {
        return -1;
    }
    if (access_os_htons(packet->op) == 1) {
        if ((entry = net_iface_find_by_selector(sender_ip, 3)) != 0) {
            if (entry->flags & 1) {
                memcpy(entry->haddr, sender_haddr, entry->hlen);
                entry->flags &= ~1;
                entry->flags |= 2;
                if (network_interface_flush_scratch((LinkInterface *)entry) != 0) {
                    return -1;
                }
            }
        } else if (net_arp_set_entry(sender_ip, packet->htype, packet->hlen,
                                sender_haddr, 0, ifno) == 0) {
            return -1;
        }
        if (network_arp_send_reply(sender_haddr, sender_ip, ifno) == 0) {
            return 0;
        }
        return -1;
    } else if (access_os_htons(packet->op) == 2) {
        if ((entry = net_iface_find_by_selector(sender_ip, 1)) == 0) {
            return 0;
        }
        memcpy(entry->haddr, sender_haddr, entry->hlen);
        entry->flags &= ~1;
        entry->flags |= 2;
        if (network_interface_flush_scratch((LinkInterface *)entry) == 0) {
            return 0;
        }
    }
    return -1;
}

ArpEntry *net_arp_set_entry(unsigned int ip, short htype, unsigned char hlen, unsigned char *haddr, unsigned char flags, int ifno)
{
    ArpEntry *entry;
    ArpEntry *p;
    int index;
    int selected;
    int oldest;
    U8 age;
    int found;
    int pending;

    found = 0;
    age = 0xff;
    pending = 0;
    oldest = -1;
    for (index = 0; index < 19; index++) {
        p = &net_arp_table[index];
        if (p->flags == 0) {
            selected = index;
            entry = &net_arp_table[selected];
            found = 1;
            continue;
        }
        if (p->ip == ip) {
            if (!(p->flags & 1) || (p->flags & 2)) {
                return 0;
            }
            selected = index;
            entry = &net_arp_table[selected];
            found = pending = 1;
            break;
        } else if ((p->flags & 3) && !(p->flags & 4) && p->timer < age) {

            age = p->timer;
            oldest = index;
        }
    }
    if (found != 1 && oldest != -1) {
        selected = oldest;
        entry = &net_arp_table[selected];
        net_arp_free_entry(selected);
        found = 1;
    }
    if (found == 1) {
        entry->flags = flags | 2;
        entry->ifno = ifno;
        entry->htype = htype;
        entry->hlen = hlen;
        entry->timer = 20;
        memcpy(entry->haddr, haddr, hlen);
        entry->ip = ip;
        if (pending == 1) {
            entry->flags &= ~1;
            network_interface_flush_scratch((LinkInterface *)entry);
        }
        return entry;
    }
    return 0;
}

void net_arp_update_table(void)
{
    int index;
    ArpEntry *entry;

    for (index = 0; index < 19; index++) {
        entry = &net_arp_table[index];
        if ((entry->flags & 3) && !(entry->flags & 4)) {
            if (!entry->timer) {
                net_arp_free_entry(index);
                continue;
            }
            if (entry->timer != 0) {
                entry->timer--;
            }
        }
    }
}

int net_arp_table_add(unsigned int ip, unsigned char *hardware, short flags)
{
    int ifno = 0;

    if (net_arp_set_entry(ip, 1, 6, hardware, flags, ifno) == 0) {
        return -1;
    }
    return 0;
}

int net_arp_table_delete(unsigned int ip)
{
    int index;
    ArpEntry *entry;

    for (index = 0; index < 19; index++) {
        entry = &net_arp_table[index];
        if (entry->ip == ip && entry->flags != 0) {
            net_arp_free_entry(index);
            return 0;
        }
    }
    return -1;
}

int net_arp_free_entry(int index)
{
    network_interface_clear_scratch((LinkInterface *)&net_arp_table[index]);
    net_arp_table[index].flags = 0;
    return 0;
}

unsigned short net_arp_list(unsigned short size, AT_Vptr *destination)
{
    ArpRecord row;
    AT_Vptr local;
    ArpEntry *entry;
    int index;
    int count;

    count = 0;
    index = 0;
    while (size != 0 && size >= sizeof(ArpRecord)) {
        entry = &net_arp_table[index];
        while (index < 19 && entry->flags == 0) {
            index++;
            entry = &net_arp_table[index];
        }
        if (index >= 19) {
            break;
        }
        entry = &net_arp_table[index];
        row.ip = entry->ip;
        row.haddr[0] = entry->haddr[0];
        row.haddr[1] = entry->haddr[1];
        row.haddr[2] = entry->haddr[2];
        row.haddr[3] = entry->haddr[3];
        row.haddr[4] = entry->haddr[4];
        row.haddr[5] = entry->haddr[5];
        row.timer = entry->timer;
        row.flags = entry->flags | 1;
        access_os_set_vptr_local(&local, &row);
        access_os_vmemcpy(destination, &local, sizeof(ArpRecord));
        access_os_inc_vptr(destination, sizeof(ArpRecord));
        count++;
        index++;
        size -= sizeof(ArpRecord);
    }
    return count;
}
int network_interface_flush_scratch(LinkInterface *iface)
{
    Packet *packet;
    LinkScratch *scratch;
    if (iface->scratch == 0)
        return 0;
    if ((packet = access_os_alloc_buffs()) == 0)
        return -1;
    while ((scratch = iface->scratch) != 0) {
        packet->in_use = 1;
        packet->header_size = scratch->length;
        memcpy(packet->payload, scratch->buffer, 8);
        if (access_dl_send(packet, iface->address, 0, iface->peer)) {
            access_os_free_buffs(packet);
            return -1;
        }
        if (network_interface_clear_scratch(iface) != 0)
            return -1;
    }
    access_os_free_buffs(packet);
    return 0;
}

int network_arp_send_reply(const void *address, int value, int peer)
{
    Interface *iface;
    Packet *packet;
    U8 *to;
    LinkRequest *header;
    if ((iface = network_channel_get_open_slot(peer)) == 0)
        return -1;
    if ((packet = access_os_alloc_buffs()) == 0)
        return -1;
    header = &network_arp_reply_header;
    header->link_type = access_os_htons(iface->link_type);
    header->protocol_type = access_os_htons(2048);
    header->address_length = iface->address_length;
    header->protocol_length = 4;
    header->operation = access_os_htons(2);
    to = (U8 *)header;
    to += 8;
    memcpy(to, iface->link_address, iface->address_length);
    to += iface->address_length;
    memcpy(to, &iface->protocol_address, 4);
    to += 4;
    memcpy(to, address, iface->address_length);
    to += iface->address_length;
    memcpy(to, &value, 4);
    packet->in_use = 1;
    packet->header_size = (iface->address_length + 4) * 2 + 9;
    access_os_set_vptr_local(packet->payload, &network_arp_reply_header);
    if (access_dl_send(packet, address, 4, peer)) {
        access_os_free_buffs(packet);
        return -1;
    }
    access_os_free_buffs(packet);
    return 0;
}

void *network_link_scratch_acquire(void)
{
    if (!SCRATCH_INIT) {
        if (access_mp_alloc(SCRATCH_BLOCK, 1500, 3) == 0) {
            SCRATCH_INIT = 1;
        } else {
            return 0;
        }
    }
    SCRATCH_POINTER = SCRATCH_BLOCK;
    SCRATCH_LENGTH = 0;
    return (char *)&SCRATCH_LENGTH - 8;
}

int network_link_scratch_release(LinkScratch *scratch)
{
    if (scratch) {
        if (scratch->buffer) {
            access_mp_free(scratch->buffer);
            *(int *)0x0c8a8ea8 = 0;
        }
        return 0;
    }
    return -1;
}

int network_interface_clear_scratch(LinkInterface *iface)
{
    if (network_link_scratch_release(iface->scratch) != 0)
        return -1;
    iface->scratch_state = 0;
    return (int)(iface->scratch = (LinkScratch *)iface->scratch_state);
}
