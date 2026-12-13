/* @unit 0c19f98c-0c1a027c @fill 00 */
typedef struct ppp_compression *sa2_ppp_compression_ptr;
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
extern int runtime_memory_compare(const void *s1, const void *s2, size_t n);
struct ppp_buffer;
struct ppp_compression;
enum { VJ_PLAIN_IP = 0x40, VJ_FULL_HEADER = 0x70, VJ_DELTA_HEADER = 0x80 };
enum { VJ_SLOTS = 16 };
struct ppp_ip {
    Uint32 source, destination;
    Uint16 length, identification, fragment_offset, checksum;
    Uint8 congested, dont_fragment, more_fragments;
    Uint8 version, service, ttl, protocol, option_length;
    Uint8 options[40];
};
struct ppp_pseudo_header {
    Uint32 source, destination;
    Uint8 protocol;
    Uint16 length;
};
struct ppp_tcp {
    Uint16 source, destination;
    Uint32 sequence, acknowledgement;
    Uint16 window, checksum, urgent_pointer, maximum_segment;
    struct {
        Uint8 congested, urgent, ack, push, reset, syn, fin;
    } flags;
    Uint8 option_length;
    Uint8 options[40];
};
extern struct ppp_buffer *net_ipv4_encode_header(const struct ppp_ip *ip, struct ppp_buffer *buffer,
                             Sint16 checksum_valid);
extern Uint16 net_ipv4_decode_header(struct ppp_ip *ip, struct ppp_buffer **buffer);
extern struct ppp_buffer *tcp_header_encode(const struct ppp_tcp *tcp,
                              struct ppp_buffer *buffer,
                              const struct ppp_pseudo_header *pseudo);
extern Uint16 tcp_decode_wire_header(struct ppp_tcp *tcp, struct ppp_buffer **buffer);
struct ppp_buffer {
    Uint8 *data;
    Uint16 length;
    Uint16 reserved;
};
extern short net_buffer_get_length(const struct ppp_buffer *packet);
extern short net_buffer_read_bytes(struct ppp_buffer **cursor, Uint8 *destination, Uint16 length);
extern struct ppp_buffer *net_buffer_prepend_space(struct ppp_buffer *packet, short length);
extern Uint8 *net_put_be16(Uint8 *destination, Uint16 value);
extern Uint16 net_get_be16(const Uint8 *source);
enum {
    NO_SLOT = 255,
    TCP_PROTOCOL = 6,
    NEW_URGENT = 1,
    NEW_WINDOW = 2,
    NEW_ACK = 4,
    NEW_SEQUENCE = 8,
    PUSH = 16,
    NEW_ID = 32,
    NEW_SLOT = 64,
    INTERACTIVE = NEW_SEQUENCE | NEW_WINDOW | NEW_URGENT,
    ONE_WAY = NEW_SEQUENCE | NEW_ACK | NEW_WINDOW | NEW_URGENT,
    CHANGE_FIELDS = ONE_WAY,
    DISCARD_IMPLICIT_SLOT = 1,
    COMPRESSED_HEADER_BYTES = 3,
    SLOT_NUMBER_BYTES = 1,
    ENCODED_DELTA_BYTES = 16
};
struct connection_slot {
    Uint8 number;
    struct connection_slot *next;
    struct ppp_ip ip;
    struct ppp_tcp tcp;
};
struct ppp_compression {
    struct connection_slot *send, *receive;
    Uint8 last_send_slot, last_receive_slot;
    Uint8 oldest, current_send, current_receive, flags;
    Uint32 sent_other, sent_tcp, sent_full, sent_delta;
    Uint32 search_steps, misses;
    Uint32 received_full, received_delta, errors, discarded;
};
extern Uint8 network_slhc_word_bytes[4], network_slhc_byte;
extern struct ppp_compression network_slhc_state;
extern struct connection_slot network_slhc_receive_slots[VJ_SLOTS], network_slhc_send_slots[VJ_SLOTS];
extern Uint8 network_slhc_delta_buffer[ENCODED_DELTA_BYTES];
unsigned char *network_encode_delta(unsigned char *out, unsigned short value);
int network_decode_delta(struct ppp_buffer **packet);
sa2_ppp_compression_ptr network_pp_slhc_init(short receive_count, short send_count);
void ppp_vj_test_handle(struct ppp_compression *state);
short network_pp_slhc_compress(struct ppp_compression *state,
                       struct ppp_buffer **packet, short compress_slot);
short network_pp_slhc_uncompress(struct ppp_compression *state,
                         struct ppp_buffer **packet);
short network_pp_slhc_remember(struct ppp_compression *state,
                       struct ppp_buffer **packet);
short network_pp_slhc_toss(struct ppp_compression *state);

unsigned char *network_encode_delta(unsigned char *out, unsigned short value)
{
    if (value >= 256 || value == 0) {
        *out++ = 0;
        out = net_put_be16(out, value);
    } else {
        *out++ = value;
    }
    return out;
}

int network_decode_delta(struct ppp_buffer **packet)
{
    int value = ((packet) && *(packet) && (*(packet))->length > 1 ? ((*(packet))->length--, (int)*(*(packet))->data++) : (net_buffer_read_bytes((packet), &network_slhc_byte, 1) != 1 ? -1 : (int)network_slhc_byte));
    if (value == 0) {
        value = (net_buffer_read_bytes((packet), network_slhc_word_bytes, 2) != 2 ? -1 : net_get_be16(network_slhc_word_bytes));
    }
    return value;
}

sa2_ppp_compression_ptr network_pp_slhc_init(short receive_count, short send_count)
{
    short i;
    struct connection_slot *slots;
    struct ppp_compression *state = &network_slhc_state;
    if (receive_count > 0 && receive_count <= VJ_SLOTS) {
        state->receive = network_slhc_receive_slots;
        state->last_receive_slot = receive_count - 1;
    }
    if (send_count > 0 && send_count <= VJ_SLOTS) {
        state->send = network_slhc_send_slots;
        state->last_send_slot = send_count - 1;
    }
    state->oldest = 0;
    state->current_send = NO_SLOT;
    state->current_receive = NO_SLOT;
    if (send_count > 0) {
        slots = state->send;
        for (i = state->last_send_slot; i > 0; i--) {
            slots[i].number = i;
            slots[i].next = &slots[i - 1];
        }
        slots[0].next = &slots[state->last_send_slot];
        slots[0].number = 0;
    }
    return state;
}

void ppp_vj_test_handle(struct ppp_compression *state)
{
    if (state == ((void *)0)) {
        return;
    }
}

short network_pp_slhc_compress(struct ppp_compression *state,
                       struct ppp_buffer **packet, short compress_slot)
{
    struct connection_slot *oldest;
    struct connection_slot *previous;
    struct connection_slot *slot;
    short header_length;
    struct ppp_tcp *last;
    Uint32 sequence_delta;
    Uint32 ack_delta;
    short changes;
    Uint8 *out;
    struct ppp_buffer *compressed;
    struct ppp_tcp tcp;
    struct ppp_ip ip;
    oldest = &state->send[state->oldest];
    previous = oldest;
    slot = previous->next;
    changes = 0;
    out = network_slhc_delta_buffer;
    header_length = net_ipv4_decode_header(&ip, packet);
    if (ip.protocol != TCP_PROTOCOL || ip.fragment_offset != 0 ||
        ip.more_fragments) {
        if (ip.protocol != TCP_PROTOCOL) {
            state->sent_other++;
        } else {
            state->sent_tcp++;
        }
        *packet = net_ipv4_encode_header(&ip, *packet, 1);
        return VJ_PLAIN_IP;
    }
    header_length += tcp_decode_wire_header(&tcp, packet);
    if (tcp.flags.syn || tcp.flags.fin || tcp.flags.reset || !tcp.flags.ack) {
        state->sent_tcp++;
        *packet = tcp_header_encode(&tcp, *packet, ((void *)0));
        *packet = net_ipv4_encode_header(&ip, *packet, 1);
        return VJ_PLAIN_IP;
    }
    for (;;) {
        if (ip.source == slot->ip.source &&
            ip.destination == slot->ip.destination &&
            tcp.source == slot->tcp.source &&
            tcp.destination == slot->tcp.destination) {
            goto found;
        }
        if (slot == oldest) {
            break;
        }
        previous = slot;
        slot = slot->next;
        state->search_steps++;
    }
    state->misses++;
    state->oldest = previous->number;
    goto full_header;
found:
    if (previous != oldest) {
        if (slot == oldest) {
            state->oldest = previous->number;
        } else {
            previous->next = slot->next;
            slot->next = oldest->next;
            oldest->next = slot;
        }
    }
    last = &slot->tcp;
    if (ip.version != slot->ip.version ||
        ip.option_length != slot->ip.option_length ||
        ip.service != slot->ip.service ||
        ip.dont_fragment != slot->ip.dont_fragment || ip.ttl != slot->ip.ttl ||
        tcp.option_length != slot->tcp.option_length ||
        (ip.option_length > 0 &&
         runtime_memory_compare(ip.options, slot->ip.options, ip.option_length) != 0) ||
        (tcp.option_length > 0 &&
         runtime_memory_compare(tcp.options, slot->tcp.options, tcp.option_length) != 0)) {
        goto full_header;
    }
    if (tcp.flags.urgent) {
        sequence_delta = tcp.urgent_pointer;
        out = network_encode_delta(out, sequence_delta);
        changes |= NEW_URGENT;
    } else if (tcp.urgent_pointer != last->urgent_pointer) {
        goto full_header;
    }
    if ((sequence_delta = tcp.window - last->window) != 0) {
        out = network_encode_delta(out, sequence_delta);
        changes |= NEW_WINDOW;
    }
    if ((ack_delta = tcp.acknowledgement - last->acknowledgement) != 0) {
        if (ack_delta > 0xffff) {
            goto full_header;
        }
        out = network_encode_delta(out, ack_delta);
        changes |= NEW_ACK;
    }
    if ((sequence_delta = tcp.sequence - last->sequence) != 0) {
        if (sequence_delta > 0xffff) {
            goto full_header;
        }
        out = network_encode_delta(out, sequence_delta);
        changes |= NEW_SEQUENCE;
    }
    switch (changes) {
    case 0:
        if (ip.length != slot->ip.length && slot->ip.length == header_length) {
            break;
        }
        goto full_header;
    case INTERACTIVE:
    case ONE_WAY:
        goto full_header;
    case NEW_SEQUENCE | NEW_ACK:
        if (sequence_delta == ack_delta &&
            sequence_delta == (Uint32)(slot->ip.length - header_length)) {
            changes = INTERACTIVE;
            out = network_slhc_delta_buffer;
        }
        break;
    case NEW_SEQUENCE:
        if (sequence_delta == (Uint32)(slot->ip.length - header_length)) {
            changes = ONE_WAY;
            out = network_slhc_delta_buffer;
        }
        break;
    }
    sequence_delta = ip.identification - slot->ip.identification;
    if (sequence_delta != 1) {
        out = network_encode_delta(out, sequence_delta);
        changes |= NEW_ID;
    }
    if (tcp.flags.push) {
        changes |= PUSH;
    }
    ack_delta = tcp.checksum;
    slot->ip = ip;
    slot->tcp = tcp;
    sequence_delta = out - network_slhc_delta_buffer;
    if (!compress_slot || state->current_send != slot->number) {
        compressed = *packet =
            net_buffer_prepend_space(*packet, sequence_delta + (COMPRESSED_HEADER_BYTES +
                                                   SLOT_NUMBER_BYTES));
        out = compressed->data;
        *out++ = changes | NEW_SLOT;
        *out++ = slot->number;
        state->current_send = slot->number;
    } else {
        compressed = *packet =
            net_buffer_prepend_space(*packet, sequence_delta + COMPRESSED_HEADER_BYTES);
        out = compressed->data;
        *out++ = changes;
    }
    out = net_put_be16(out, (Uint16)ack_delta);
    memcpy(out, network_slhc_delta_buffer, (short)sequence_delta);
    state->sent_delta++;
    return VJ_DELTA_HEADER;
full_header:
    ip.protocol = slot->number;
    slot->ip = ip;
    slot->tcp = tcp;
    state->current_send = slot->number;
    state->sent_full++;
    *packet = tcp_header_encode(&tcp, *packet, ((void *)0));
    *packet = net_ipv4_encode_header(&ip, *packet, 1);
    return VJ_FULL_HEADER;
}

short network_pp_slhc_uncompress(struct ppp_compression *state,
                         struct ppp_buffer **packet)
{
    short changes;
    Sint32 value;
    struct ppp_tcp *tcp;
    struct connection_slot *slot;
    short length;
    state->received_delta++;
    if (net_buffer_get_length(*packet) < COMPRESSED_HEADER_BYTES) {
        state->errors++;
        return 0;
    }
    changes = ((packet) && *(packet) && (*(packet))->length > 1 ? ((*(packet))->length--, (int)*(*(packet))->data++) : (net_buffer_read_bytes((packet), &network_slhc_byte, 1) != 1 ? -1 : (int)network_slhc_byte));
    if (changes & NEW_SLOT) {
        value = ((packet) && *(packet) && (*(packet))->length > 1 ? ((*(packet))->length--, (int)*(*(packet))->data++) : (net_buffer_read_bytes((packet), &network_slhc_byte, 1) != 1 ? -1 : (int)network_slhc_byte));
        if (value < 0 || value > state->last_receive_slot) {
            goto bad;
        }
        state->flags &= ~DISCARD_IMPLICIT_SLOT;
        state->current_receive = value;
    } else if (state->flags & DISCARD_IMPLICIT_SLOT) {
        state->discarded++;
        return 0;
    }
    if (state->current_receive > state->last_receive_slot) {
        state->discarded++;
        return 0;
    }
    slot = &state->receive[state->current_receive];
    tcp = &slot->tcp;
    value = (net_buffer_read_bytes((packet), network_slhc_word_bytes, 2) != 2 ? -1 : net_get_be16(network_slhc_word_bytes));
    if (value == -1) {
        goto bad;
    }
    tcp->checksum = value;
    tcp->flags.push = (changes & PUSH) ? 1 : 0;
    switch (changes & CHANGE_FIELDS) {
    case INTERACTIVE: {
        short payload = slot->ip.length;
        payload -=
            slot->ip.option_length + 20 + 20;
        tcp->acknowledgement += payload;
        tcp->sequence += payload;
        break;
    }
    case ONE_WAY:
        tcp->sequence +=
            slot->ip.length - (slot->ip.option_length + 20 +
                               20);
        break;
    default:
        if (changes & NEW_URGENT) {
            tcp->flags.urgent = 1;
            if ((value = network_decode_delta(packet)) == -1) {
                goto bad;
            }
            tcp->urgent_pointer = value;
        } else {
            tcp->flags.urgent = 0;
        }
        if (changes & NEW_WINDOW) {
            if ((value = network_decode_delta(packet)) == -1) {
                goto bad;
            }
            tcp->window += value;
        }
        if (changes & NEW_ACK) {
            if ((value = network_decode_delta(packet)) == -1) {
                goto bad;
            }
            tcp->acknowledgement += value;
        }
        if (changes & NEW_SEQUENCE) {
            if ((value = network_decode_delta(packet)) == -1) {
                goto bad;
            }
            tcp->sequence += value;
        }
        break;
    }
    if (changes & NEW_ID) {
        if ((value = network_decode_delta(packet)) == -1) {
            goto bad;
        }
        slot->ip.identification += value;
    } else {
        slot->ip.identification++;
    }
    length = net_buffer_get_length(*packet) + 20 + 20 +
             slot->ip.option_length;
    slot->ip.length = length;
    *packet = tcp_header_encode(tcp, *packet, ((void *)0));
    *packet = net_ipv4_encode_header(&slot->ip, *packet, 0);
    return length;
bad:
    state->errors++;
    return network_pp_slhc_toss(state);
}

short network_pp_slhc_remember(struct ppp_compression *state,
                       struct ppp_buffer **packet)
{
    struct connection_slot *slot;
    struct ppp_ip ip;
    struct ppp_tcp tcp;
    net_ipv4_decode_header(&ip, packet);
    tcp_decode_wire_header(&tcp, packet);
    if (ip.protocol > state->last_receive_slot) {
        state->errors++;
        return network_pp_slhc_toss(state);
    }
    slot = &state->receive[state->current_receive = ip.protocol];
    state->flags &= ~DISCARD_IMPLICIT_SLOT;
    ip.protocol = TCP_PROTOCOL;
    slot->ip = ip;
    slot->tcp = tcp;
    *packet = tcp_header_encode(&tcp, *packet, ((void *)0));
    *packet = net_ipv4_encode_header(&ip, *packet, 1);
    state->received_full++;
    return net_buffer_get_length(*packet);
}

short network_pp_slhc_toss(struct ppp_compression *state)
{
    if (state != ((void *)0)) {
        state->flags |= DISCARD_IMPLICIT_SLOT;
    }
    return 0;
}
