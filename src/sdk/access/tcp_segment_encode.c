/* @unit 0c1a11d0-0c1a1354 @fill 00 */
/* TCP header encode: size the header (options or the MSS option), build the wire header in network order and
   copy it into a new packet, then fill the checksum from the pseudo-header when one is given. */
typedef struct Chain {
    void *head;
} Chain;
typedef struct Packet {
    void *data;
} Packet;
typedef struct Pseudo {
    char pad0[10];
    short length;
} Pseudo;
typedef struct TcpWire {
    unsigned short sport, dport;
    unsigned int seq, ack;
    unsigned char offset, flags;
    unsigned short window, sum, urgent;
    unsigned char options[40];
} TcpWire;
typedef struct Tcp {
    unsigned short sport, dport;
    unsigned int seq, ack;
    unsigned short window, sum, urgent, mss;
    unsigned char pad20;
    unsigned char urg, ackf, psh, rst, syn, fin;
    unsigned char optlen;
    unsigned char options[40];
} Tcp;
Packet *net_buffer_prepend_space(Chain *, int);
int net_swap_u16(short);
unsigned int net_swap_u32(unsigned int);
unsigned short net_ipv4_checksum(Pseudo *, Packet *, int);
void *memcpy(void *, const void *, unsigned int);

Packet *tcp_header_encode(Tcp *tcp, Chain *chain, Pseudo *pseudo) {
    TcpWire buf;
    int length = 0;
    TcpWire *wire;
    unsigned char flags;
    Packet *packet;
    void *dest;
    if ((tcp->optlen > 0) && (tcp->optlen <= 40))
        length = tcp->optlen;
    else
        if (tcp->mss)
        length = 4;
    length += 20;
    packet = net_buffer_prepend_space(chain, length);
    if (!packet)
        return 0;
    wire = &buf;
    dest = packet->data;
    wire->sport = net_swap_u16(tcp->sport);
    wire->dport = net_swap_u16(tcp->dport);
    wire->seq = net_swap_u32(tcp->seq);
    wire->ack = net_swap_u32(tcp->ack);
    wire->offset = ((unsigned short) length) << 2;
    flags = 0;
    if (tcp->urg)
        flags = 32;
    if (tcp->ackf)
        flags |= 16;
    if (tcp->psh)
        flags |= 8;
    if (tcp->rst)
        flags |= 4;
    if (tcp->syn)
        flags |= 2;
    if (tcp->fin)
        flags = flags | 1;
    wire->flags = flags;
    wire->window = net_swap_u16(tcp->window);
    wire->sum = (!pseudo) ? (net_swap_u16(tcp->sum)) : (0);
    wire->urgent = net_swap_u16(tcp->urgent);
    if (((unsigned short) length) > 20) {
        if (tcp->mss) {
            wire->options[0] = 2;
            wire->options[1] = 4;
            wire->options[2] = tcp->mss >> 8;
            wire->options[3] = tcp->mss;
        }
        else
            memcpy(&wire->options[2], tcp->options, tcp->optlen);
    }
    memcpy(dest, wire, (unsigned short) length);
    if (pseudo)
        wire->sum = net_swap_u16(net_ipv4_checksum(pseudo, packet, pseudo->length));
    memcpy(dest, wire, (unsigned short) length);
    return packet;
}
