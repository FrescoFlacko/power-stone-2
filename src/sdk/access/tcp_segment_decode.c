/* @unit 0c1a1354-0c1a14be @fill 00 */
/* TCP header decode: read the 20-byte wire header into host order, split the flag bits, then read the options and
   keep the maximum segment size. */
typedef struct Chain {
    void *head;
} Chain;
typedef struct TcpWire {
    unsigned short sport, dport;
    unsigned int seq, ack;
    unsigned char offset, flags;
    unsigned short window, sum, urgent;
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
unsigned short net_buffer_read_bytes(Chain *, void *, unsigned short);
short net_buffer_get_length(void *);
unsigned short net_swap_u16(unsigned short);
unsigned int net_swap_u32(unsigned int);

int tcp_decode_wire_header(Tcp *tcp, Chain *chain) {
    unsigned short got;
    unsigned char buf[20];
    TcpWire *wire = (TcpWire *)buf;
    long length;
    long flags;
    unsigned char *opt;
    short left;
    unsigned short type;
    unsigned short size;
    got = net_buffer_read_bytes(chain, buf, 20);
    tcp->sport = net_swap_u16(wire->sport);
    tcp->dport = net_swap_u16(wire->dport);
    tcp->seq = net_swap_u32(wire->seq);
    tcp->ack = net_swap_u32(wire->ack);
    length = (wire->offset & 0xf0) >> 2;
    flags = wire->flags;
    tcp->urg = flags & 0x20;
    tcp->ackf = flags & 0x10;
    tcp->psh = flags & 8;
    tcp->rst = flags & 4;
    tcp->syn = flags & 2;
    tcp->fin = flags & 1;
    tcp->window = net_swap_u16(wire->window);
    tcp->sum = net_swap_u16(wire->sum);
    tcp->urgent = net_swap_u16(wire->urgent);
    tcp->mss = 0;
    tcp->optlen = length - 20;
    if ((got < 20) || (((unsigned short) length) < 20))
        return 0xffff;
    if (tcp->optlen == 0)
        return length;
    if (tcp->optlen > net_buffer_get_length(chain->head))
        return 0xffff;
    net_buffer_read_bytes(chain, tcp->options, tcp->optlen);
    left = tcp->optlen;
    opt = tcp->options;
    while ((unsigned short)left > 0) {
        type = *opt;
        if (type == 0)
            break;
        if (type == 1)
            size = 1;
        else
        {
            if ((size = opt[1]) <= 0)
                break;
        }
        switch (type) {
        case 2:
            if (size == 4)
                tcp->mss = (opt[2] << 8) | opt[3];
            break;
        }
        left -= size, opt += (unsigned int)size;
    }
    return length;
}
