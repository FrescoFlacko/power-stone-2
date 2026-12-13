/* @unit 0c1a0e90-0c1a11d0 @fill 00 */
typedef struct {
    unsigned char *bytes;
    unsigned short length;
} PacketBuffer;

typedef struct {
    PacketBuffer *head;
} PacketChain;

typedef struct {
    unsigned char version_length, service;
    unsigned short total_length, id, fragment;
    unsigned char ttl, protocol;
    unsigned short checksum;
    unsigned int source, destination;
} WireHeader;

typedef struct {
    unsigned int source, destination;
    unsigned short total_length, id, fragment, checksum;
    unsigned char reserved16, dont_fragment, more_fragments, version;
    unsigned char service, ttl, protocol, options_length;
    unsigned char options[44];
} PacketHeader;

typedef struct {
    WireHeader header;
    unsigned char options[44];
} WirePacket;

extern void *net_buffer_prepend_space(PacketChain *chain, unsigned short size);
extern void *memcpy(void *dest, const void *source, unsigned int size);
extern short net_buffer_read_bytes(PacketChain *chain, void *buffer, unsigned short size);
unsigned short net_ipv4_checksum(const unsigned char *pseudo, PacketBuffer *packet, unsigned short size);

int net_swap_u16(unsigned short half)
{
    return ((half & 0xff) << 8) | ((half & 0xff00) >> 8);
}

unsigned int net_swap_u32(unsigned int a4)
{
    return ((a4 & 0xff) << 24) | ((a4 & 0xff00) << 8) | ((a4 & 0xff0000) >> 8) | ((a4 & 0xff000000) >> 24);
}

void *net_ipv4_encode_header(PacketHeader *ip, PacketChain *chain, unsigned short checksum_present)
{
    WirePacket wire;
    WirePacket *p = &wire;
    unsigned short length;
    PacketBuffer *packet;
    unsigned char *dest;
    unsigned short flags;

    length = ip->options_length + 20;
    if (length > 64)
        length = 64;
    packet = net_buffer_prepend_space(chain, length);
    dest = packet->bytes;
    p->header.version_length = (ip->version << 4) | (length >> 2);
    p->header.service = ip->service;
    p->header.total_length = net_swap_u16(ip->total_length);
    p->header.id = net_swap_u16(ip->id);
    flags = ip->fragment >> 3;
    if (ip->dont_fragment)
        flags |= 0x4000;
    if (ip->more_fragments)
        flags |= 0x2000;
    p->header.fragment = net_swap_u16(flags);
    p->header.ttl = ip->ttl;
    p->header.protocol = ip->protocol;
    if (checksum_present)
        p->header.checksum = net_swap_u16(ip->checksum);
    else
        p->header.checksum = 0;
    p->header.source = net_swap_u32(ip->source);
    p->header.destination = net_swap_u32(ip->destination);
    if (ip->options_length) {
        memcpy(p->options, ip->options, ip->options_length < 44 ? ip->options_length : 44);
    }
    memcpy(dest, p, length);
    if (!checksum_present)
        p->header.checksum = net_swap_u16(net_ipv4_checksum(0, packet, length));
    memcpy(dest, p, length);
    return packet;
}

unsigned short net_ipv4_decode_header(PacketHeader *ip, PacketChain *chain)
{
    WireHeader wire;
    WireHeader *h;
    PacketBuffer *head;
    unsigned short length;
    unsigned short bits;

    head = chain->head;
    h = &wire;

    if (net_buffer_read_bytes(chain, &wire, 20) != 20)
        return 0xffff;
    ip->version = (h->version_length >> 4) & 15;
    ip->service = h->service;
    { unsigned short x = h->total_length; ip->total_length = net_swap_u16(x); }
    ip->id = net_swap_u16(h->id);
    bits = net_swap_u16(h->fragment);
    ip->fragment = (bits & 0x1fff) << 3;
    if (bits & 0x2000)
        ip->more_fragments = 1;
    else
        ip->more_fragments = 0;
    if (bits & 0x4000)
        ip->dont_fragment = 1;
    else
        ip->dont_fragment = 0;
    ip->ttl = h->ttl;
    ip->protocol = h->protocol;
    ip->checksum = net_swap_u16(h->checksum);
    ip->source = net_swap_u32(h->source);
    ip->destination = net_swap_u32(h->destination);
    if (ip->total_length - 20 < head->length)
        head->length = ip->total_length - 20;
    length = (h->version_length & 15) << 2;
    if (length < 20) {
        ip->options_length = 0;
        return 0xffff;
    }
    ip->options_length = length - 20;
    if (ip->options_length) {
        if (net_buffer_read_bytes(chain, ip->options, ip->options_length) < ip->options_length)
            return 0xffff;
    }
    return length;
}

unsigned int net_checksum_accumulate(unsigned int total, PacketBuffer *buffer, unsigned short size)
{
    unsigned char *data = buffer->bytes;
    short length;
    int odd;
    unsigned short last;
    short words;

    length = buffer->length < size ? buffer->length : size;
    if (length & 1) {
        last = data[length - 1];
        odd = 1;
        --length;
    } else {
        odd = 0;
        last = 0;
    }
    words = length >> 1;
    if (words > 0) {
        do {
            total += *data++ << 8;
            total += *data++;
        } while (--words > 0);
    }
    if (odd)
        total += last << 8;
    return total;
}

unsigned short net_ipv4_checksum(const unsigned char *pseudo, PacketBuffer *packet, unsigned short size)
{
    unsigned int sum = 0;
    int words;
    if (pseudo) {
        const unsigned char *p = pseudo;
        for (words = 0; words < 6; words++) {
            sum += *p++ << 8;
            sum += *p++;
        }
    }
    sum = net_checksum_accumulate(sum, packet, size);
    sum = (sum >> 16) + (unsigned short)sum;
    sum += sum >> 16;
    return ~sum;
}
