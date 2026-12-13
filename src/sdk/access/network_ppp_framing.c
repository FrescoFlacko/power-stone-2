/* @unit 0c19225c-0c192f54 @fill 00 */
typedef struct ppp_buffer *sa2_ppp_buffer_ptr;
enum {
    AvepppConnectUnused,
    AvepppConnectOpenStandby,
    AvepppConnectDialing,
    AvepppConnectAuthen,
    AvepppConnectEstablished,
    AvepppConnectDisconnected,
    AvepppConnectCloseStandby,
    AvepppConnectOnhooking,
    AvepppConnectFail
};
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
extern void *memset(void *s, int c, size_t n);
extern int network_db_debug_flags;
extern void access_debug_trace_noop(int category, const char *format, ...);
struct ppp_buffer;
struct ppp_compression;
enum { VJ_PLAIN_IP = 0x40, VJ_FULL_HEADER = 0x70, VJ_DELTA_HEADER = 0x80 };
enum {
    PPP_IPV4 = 0x21,
    PPP_VJ_COMPRESSED = 0x2d,
    PPP_VJ_UNCOMPRESSED = 0x2f,
    PPP_IPCP_PROTOCOL = 0x8021,
    PPP_LCP_PROTOCOL = 0xc021,
    PPP_PAP_PROTOCOL = 0xc023,
    PPP_CHAP_PROTOCOL = 0xc223
};
extern const Uint16 ppp_fcs16_table[256];
extern short network_pp_slhc_compress(struct ppp_compression *state,
                       struct ppp_buffer **packet, short compress_slot);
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
struct ppp_timer {
    struct ppp_timer *next;
    Uint32 interval, timeout, started;
    void (*callback)(void *);
    void *argument;
    Uint8 state;
};
enum ppp_fsm_state {
    PPP_CLOSED,
    PPP_LISTEN,
    PPP_REQUEST_SENT,
    PPP_ACK_RECEIVED,
    PPP_ACK_SENT,
    PPP_OPENED,
    PPP_TERMINATE_SENT
};
enum ppp_protocol_index { PPP_LCP, PPP_PAP, PPP_IPCP, PPP_CHAP, PPP_PROTOCOLS };
struct ppp_session;
struct ppp_fsm;
struct ppp_control_header {
    Uint8 code, id;
    Uint16 length;
};
typedef void ppp_event(struct ppp_fsm *);
typedef short ppp_check(struct ppp_fsm *, struct ppp_control_header *,
                        struct ppp_buffer *);
struct ppp_protocol {
    const char *name;
    Uint16 protocol, receive_mask;
    Uint8 index, max_requests, max_naks, max_terminate;
    Uint32 timeout;
    ppp_event *release, *reset, *starting, *opening, *closing, *stopping;
    struct ppp_buffer *(*make_request)(struct ppp_fsm *);
    ppp_check *request, *ack, *nak, *reject;
};
struct ppp_fsm {
    Uint8 state, last_id, flags, retries;
    Uint8 max_requests, max_terminate, nak_retries, max_naks;
    Sint16 fault;
    Uint8 reserved, ack_count;
    struct ppp_session *session;
    struct ppp_timer timer;
    const struct ppp_protocol *protocol;
    void *context;
};
struct ppp_session {
    Uint8 phase, id, flags, trace;
    struct ppp_fsm fsm[PPP_PROTOCOLS];
    Sint32 up_since;
    char *peer_name;
    Sint32 octets_sent, packets_sent;
    Sint16 control_sent[PPP_PROTOCOLS];
    Sint16 send_status, receive_status;
    Sint32 octets_received, packets_received;
    union {
        struct {
            Uint16 lcp, pap, ipcp, chap;
        } protocol;
        Uint16 count[PPP_PROTOCOLS];
    } received;
    Uint16 unknown_protocol, discarded, overflow, receive_errors,
        allocation_errors;
};
struct ppp_lcp_options {
    Sint16 negotiate, mru;
    Uint32 accm;
    Uint16 authentication, encryption;
    Uint32 magic_number, report_period;
    Uint8 chap_algorithm, chap_any;
};
struct ppp_lcp_side {
    Sint16 will_negotiate;
    struct ppp_lcp_options want, work;
};
struct ppp_lcp {
    struct ppp_lcp_side local, remote;
};
struct ipcp_options {
    Sint16 negotiate;
    Sint32 address, peer_address;
    Sint16 compression, slots;
    Uint8 slot_compression;
    Sint32 dns1, dns2, peer_dns1, peer_dns2;
};
struct ipcp_side {
    Sint16 will_negotiate;
    struct ipcp_options want, work;
};
struct ppp_ipcp {
    struct ipcp_side local, remote;
    struct ppp_compression *compression;
};
extern struct ppp_session network_ppp_session;
enum {
    IPCP_ADDRESSES = 1,
    IPCP_COMPRESS = 2,
    IPCP_ADDRESS = 3,
    IPCP_DNS1 = 0x81,
    IPCP_DNS2 = 0x83,
    IPCP_OWN_TYPES = 8,
    IPCP_HIGH_TYPES = 0x80,
    IPCP_HIGH_END = 0x90
};
enum {
    IPCP_ADDRESS_BIT = (1 << ((IPCP_ADDRESS) < IPCP_OWN_TYPES ? (IPCP_ADDRESS) : (IPCP_ADDRESS) >= IPCP_HIGH_TYPES && (IPCP_ADDRESS) < IPCP_HIGH_END ? (IPCP_ADDRESS) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0)),
    IPCP_COMPRESS_BIT = (1 << ((IPCP_COMPRESS) < IPCP_OWN_TYPES ? (IPCP_COMPRESS) : (IPCP_COMPRESS) >= IPCP_HIGH_TYPES && (IPCP_COMPRESS) < IPCP_HIGH_END ? (IPCP_COMPRESS) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0)),
    IPCP_DNS1_BIT = (1 << ((IPCP_DNS1) < IPCP_OWN_TYPES ? (IPCP_DNS1) : (IPCP_DNS1) >= IPCP_HIGH_TYPES && (IPCP_DNS1) < IPCP_HIGH_END ? (IPCP_DNS1) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0)),
    IPCP_DNS2_BIT = (1 << ((IPCP_DNS2) < IPCP_OWN_TYPES ? (IPCP_DNS2) : (IPCP_DNS2) >= IPCP_HIGH_TYPES && (IPCP_DNS2) < IPCP_HIGH_END ? (IPCP_DNS2) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0))
};
enum {
    LCP_MRU = 1,
    LCP_ACCM,
    LCP_AUTHENTICATION,
    LCP_ENCRYPTION,
    LCP_MAGIC,
    LCP_QUALITY,
    LCP_PROTOCOL_COMPRESSION,
    LCP_ADDRESS_COMPRESSION,
    LCP_OPTION_TYPES
};
struct ppp_lcp_options;
struct ppp_lcp_side;
extern long access_ppp_session_state, PPP_LastError, PPP_ComUsing;
struct ipcp_side;
extern int modem_link_read_all(Uint16 size, char *bytes);
enum {
    HDLC_ADDRESS = 255,
    HDLC_CONTROL = 3,
    HDLC_FLAG = 0x7e,
    HDLC_ESCAPE = 0x7d,
    HDLC_ESCAPE_BIT = 0x20,
    HDLC_HEADER = 4,
    HDLC_ADDRESS_CONTROL_BYTES = 2,
    HDLC_CONTROL_CHARACTERS = 32,
    LCP_ACCM_BIT = 1 << LCP_ACCM,
    LCP_PROTOCOL_COMPRESSION_BIT = 1 << LCP_PROTOCOL_COMPRESSION,
    LCP_ADDRESS_COMPRESSION_BIT = 1 << LCP_ADDRESS_COMPRESSION,
    FCS_INITIAL = 0xffff,
    FCS_GOOD = 0xf0b8,
    FCS_BYTES = 2,
    TRACE_BYTES = 8192,
    FRAME_BYTES = 2048,
    DUMP_BYTES = 64,
    DUMP_ROW_BYTES = 16,
    ASCII_SPACE = 32,
    ASCII_DELETE = 127
};
struct hdlc_header {
    Uint8 address, control;
    Uint16 protocol;
};
struct ppp_tx_frame {
    struct ppp_buffer packet;
    Uint8 headroom[16];
    Uint8 bytes[4096];
};
extern char network_dump_header_format[16];
extern char network_dump_offset_format[12];
extern char network_dump_pad_format[4];
extern char network_dump_byte_format[8];
extern char network_dump_open_bracket[4];
extern char network_dump_gap_format[4];
extern char network_dump_char_format[4];
extern char network_dump_close_bracket[];
extern Uint8 network_ppp_frame_byte;
extern Uint8 ppp_tx_trace_buffer[TRACE_BYTES], ppp_rx_trace_buffer[TRACE_BYTES];
extern Uint8 *ppp_tx_trace_cursor, *ppp_rx_trace_cursor;
extern struct ppp_tx_frame ppp_tx_frame;
extern Uint8 ppp_receive_buffer[256];
extern int ppp_trace_initialized;
extern Uint8 *ppp_receive_read_ptr;
extern Uint8 *ppp_receive_end_ptr;
void network_dump_packet(const char *name, unsigned short length, const unsigned char *data);
sa2_ppp_buffer_ptr network_prepend_header(const struct hdlc_header *header,
                                         struct ppp_buffer *packet);
int network_write_frame(struct ppp_buffer *packet);
short network_ppp_send(struct ppp_buffer *packet);
short network_ppp_output(void *interface, void *destination, unsigned short protocol,
                 struct ppp_buffer *packet);
void network_ppp_ini_recv_buff(void);

void network_dump_packet(const char *name, unsigned short length, const unsigned char *data)
{
    int i;
    int j;
    int c;
    if (!(network_db_debug_flags & 8)) {
        return;
    }
    access_debug_trace_noop(4, network_dump_header_format, name, length);
    for (i = 0; i < (length > DUMP_BYTES ? DUMP_BYTES : length);
         i += DUMP_ROW_BYTES) {
        access_debug_trace_noop(4, network_dump_offset_format, i);
        for (j = 0; j < DUMP_ROW_BYTES; j++) {
            if (((i + j) > (length))) {
                access_debug_trace_noop(4, network_dump_pad_format);
            } else {
                access_debug_trace_noop(4, network_dump_byte_format, data[i + j]);
            }
        }
        access_debug_trace_noop(4, network_dump_open_bracket, i);
        for (j = 0; j < DUMP_ROW_BYTES; j++) {
            if (((i + j) > (length))) {
                access_debug_trace_noop(4, network_dump_gap_format);
            } else {
                c = data[i + j];
                access_debug_trace_noop(4, network_dump_char_format,
                        c > ASCII_SPACE && c < ASCII_DELETE ? c : '.');
            }
        }
        access_debug_trace_noop(4, network_dump_close_bracket);
    }
}

sa2_ppp_buffer_ptr network_prepend_header(const struct hdlc_header *header,
                                         struct ppp_buffer *packet)
{
    Uint8 *data;
    packet = net_buffer_prepend_space(packet, HDLC_HEADER);
    data = packet->data;
    *data++ = header->address;
    *data++ = header->control;
    net_put_be16(data, header->protocol);
    return packet;
}

int network_write_frame(struct ppp_buffer *packet)
{
    struct ppp_session *session;
    struct ppp_lcp *lcp;
    struct hdlc_header header;
    unsigned long escape;
    Uint16 crc;
    int header_size;
    int is_lcp;
    int full_protocol;
    int full_address;
    int c;
    Uint8 *out;
    struct ppp_buffer *encoded;
    struct ppp_tx_frame *frame;
    Uint8 *bytes;
    session = &network_ppp_session;
    lcp = session->fsm[PPP_LCP].context;
    crc = FCS_INITIAL;
    escape = 0xffffffff;
    header_size = HDLC_HEADER;
    session->octets_sent += net_buffer_get_length(packet) + 2;
    if (!packet || packet->length < HDLC_HEADER) {
        session->send_status++;
        return -1;
    }
    header.address = packet->data[0];
    header.control = packet->data[1];
    header.protocol = net_get_be16(packet->data + 2);
    is_lcp = header.protocol == PPP_LCP_PROTOCOL;
    if (!is_lcp && (lcp->remote.work.negotiate & LCP_ACCM_BIT)) {
        escape = lcp->remote.work.accm;
    }
    full_protocol =
        !(!is_lcp &&
          (lcp->remote.work.negotiate & LCP_PROTOCOL_COMPRESSION_BIT) &&
          header.protocol < 255);
    if (!full_protocol) {
        header_size--;
    }
    full_address = !(
        !is_lcp && (lcp->remote.work.negotiate & LCP_ADDRESS_COMPRESSION_BIT));
    if (!full_address) {
        header_size -= HDLC_ADDRESS_CONTROL_BYTES;
    }
    packet->length -= HDLC_HEADER - header_size;
    packet->data += HDLC_HEADER - header_size;
    out = packet->data;
    if (full_address) {
        *out++ = header.address;
        *out = header.control;
        out = out + 1;
    }
    if (full_protocol) {
        *out = header.protocol >> 8;
        out = out + 1;
    }
    *out = header.protocol;
    encoded = &(frame = &ppp_tx_frame)->packet;
    bytes = frame->bytes;
    encoded->data = bytes;
    out = bytes;
    *out++ = HDLC_FLAG;
    session->packets_sent = session->packets_sent + 1;
    while ((c = ((&packet) && *(&packet) && (*(&packet))->length > 1 ? ((*(&packet))->length--, (int)*(*(&packet))->data++) : (net_buffer_read_bytes((&packet), &network_ppp_frame_byte, 1) != 1 ? -1 : (int)network_ppp_frame_byte))) != -1) {
        crc = (((crc) >> 8) ^ ppp_fcs16_table[((crc) ^ (c)) & 255]);
        if ((((c) < HDLC_CONTROL_CHARACTERS && ((1 << (c)) & (escape))) || (c) == HDLC_ESCAPE || (c) == HDLC_FLAG)) {
            *out++ = HDLC_ESCAPE;
            *out++ = c ^ HDLC_ESCAPE_BIT;
        } else {
            *out++ = c;
        }
    }
    crc ^= FCS_INITIAL;
    c = crc & 255;
    if ((((c) < HDLC_CONTROL_CHARACTERS && ((1 << (c)) & (escape))) || (c) == HDLC_ESCAPE || (c) == HDLC_FLAG)) {
        *out++ = HDLC_ESCAPE;
        *out++ = c ^ HDLC_ESCAPE_BIT;
    } else {
        *out++ = c;
    }
    c = crc >> 8;
    if ((((c) < HDLC_CONTROL_CHARACTERS && ((1 << (c)) & (escape))) || (c) == HDLC_ESCAPE || (c) == HDLC_FLAG)) {
        *out++ = HDLC_ESCAPE;
        *out++ = c ^ HDLC_ESCAPE_BIT;
    } else {
        *out++ = c;
    }
    *out++ = HDLC_FLAG;
    encoded->length = out - encoded->data;
    if (access_ppp_session_state == AvepppConnectOnhooking ||
        access_ppp_session_state == AvepppConnectUnused) {
        return 0;
    }
    if (!ppp_trace_initialized) {
        ppp_trace_initialized = 1;
        memset(ppp_tx_trace_buffer, 0, TRACE_BYTES);
        memset(ppp_rx_trace_buffer, 0, TRACE_BYTES);
        ppp_tx_trace_cursor = ppp_tx_trace_buffer;
        ppp_rx_trace_cursor = ppp_rx_trace_buffer;
    }
    if (ppp_tx_trace_cursor + encoded->length < ppp_tx_trace_buffer + TRACE_BYTES) {
        memcpy(ppp_tx_trace_cursor, encoded->data, encoded->length);
        ppp_tx_trace_cursor += encoded->length;
    }
    return modem_link_read_all(encoded->length, (char *)encoded->data);
}

short network_ppp_send(struct ppp_buffer *packet)
{
    struct ppp_session *session;
    struct ppp_ipcp *ipcp;
    int protocol = PPP_IPV4;
    if ((session = &network_ppp_session)->fsm[PPP_IPCP].state != PPP_OPENED) {
        session->send_status++;
        return -1;
    }
    ipcp = session->fsm[PPP_IPCP].context;
    if (ipcp->remote.work.negotiate & IPCP_COMPRESS_BIT) {
        switch (network_pp_slhc_compress(ipcp->compression, &packet,
                                 ipcp->remote.work.slot_compression)) {
        case VJ_PLAIN_IP:
            protocol = PPP_IPV4;
            break;
        case VJ_DELTA_HEADER:
            protocol = PPP_VJ_COMPRESSED;
            break;
        case VJ_FULL_HEADER:
            protocol = PPP_VJ_UNCOMPRESSED;
            break;
        default:
            session->send_status++;
            return -1;
        }
    }
    return network_ppp_output(((void *)0), ((void *)0), protocol, packet);
}

short network_ppp_output(void *interface, void *destination, unsigned short protocol,
                 struct ppp_buffer *packet)
{
    struct ppp_session *session = &network_ppp_session;
    struct hdlc_header header;
    struct ppp_buffer *output;
    if (!session->phase) {
        session->send_status++;
        return -1;
    }
    header.address = HDLC_ADDRESS;
    header.control = HDLC_CONTROL;
    header.protocol = protocol;
    output = network_prepend_header(&header, packet);
    if (!output) {
        session->receive_status++;
        return -1;
    }
    return network_write_frame(output);
}

void network_ppp_ini_recv_buff(void)
{
    ppp_receive_read_ptr = ppp_receive_buffer;
    ppp_receive_end_ptr = ppp_receive_buffer;
}

enum { PPP_SERIAL_HANG_UP = 129, PPP_SERIAL_CONNECT };
enum ppp_phase { PPP_DEAD, PPP_LINK, PPP_AUTH, PPP_READY, PPP_TERMINATING };
enum { PPP_CONFIGURE_REQ = 1, PPP_CONFIGURE_ACK, PPP_CONFIGURE_NAK, PPP_CONFIGURE_REJ, PPP_TERMINATE_REQ, PPP_TERMINATE_ACK, PPP_CODE_REJ, PPP_PROTOCOL_REJ };
struct ppp_input_frame {
    struct ppp_buffer packet;
    Uint8 headroom[144];
    Uint8 bytes[FRAME_BYTES];
};
extern char ppp_debug_format[];
extern char ppp_debug_source[];
extern Uint8 ppp_pull_word[4];
extern struct ppp_input_frame ppp_input_frame;
extern struct ppp_buffer *ppp_receiving;
extern Uint16 ppp_receive_fcs;
extern int ppp_escape_pending;
int modem_link_read_block(Uint16 size, char *bytes, Uint16 *received);
void net_buffer_trim_length(struct ppp_buffer **cursor, short length);
Uint16 modem_link_is_connected(void);
short ppp_deliver_ipv4_frame(struct ppp_buffer *packet, int port);
short network_pp_slhc_uncompress(struct ppp_compression *state, struct ppp_buffer **packet);
short network_pp_slhc_remember(struct ppp_compression *state, struct ppp_buffer **packet);
void network_pp_fsm_proc(struct ppp_fsm *fsm, struct ppp_buffer *packet);
void network_lcp_opening(struct ppp_fsm *fsm);
void ppp_pap_input(struct ppp_fsm *fsm, struct ppp_buffer *packet);
void network_pp_chap_proc(struct ppp_fsm *fsm, struct ppp_buffer *packet);
short network_pp_fsm_send(struct ppp_fsm *fsm, Uint8 code, Uint8 id, struct ppp_buffer *packet);
void network_pp_fsm_start(struct ppp_fsm *fsm);
void network_pp_fsm_down(struct ppp_fsm *fsm);
void network_pp_lcp_init(struct ppp_session *session);
void ppp_pap_init(struct ppp_session *session);
void network_pp_chap_init(struct ppp_session *session);
void network_pp_ipcp_init(struct ppp_session *session);
void network_ppp_dispatch_packet(struct ppp_buffer *packet);
short network_ppp_serial_status(short status);
int network_ppp_receive_frame(void)
{
    Uint16 count;
    Uint8 c;
    Uint8 *trace_end = ppp_rx_trace_buffer + TRACE_BYTES;
    Uint8 *data;
    for (data = ppp_input_frame.bytes;;) {
        if (ppp_receive_read_ptr == ppp_receive_end_ptr) {
            if (modem_link_read_block(sizeof(ppp_receive_buffer), (char *)ppp_receive_buffer,
                           &count) ||
                count < 1) {
                break;
            }
            ppp_receive_read_ptr = ppp_receive_buffer;
            ppp_receive_end_ptr = ppp_receive_buffer + count;
            if (!ppp_trace_initialized) {
                ppp_trace_initialized = 1;
                memset(ppp_tx_trace_buffer, 0, TRACE_BYTES);
                memset(ppp_rx_trace_buffer, 0, TRACE_BYTES);
                ppp_tx_trace_cursor = ppp_tx_trace_buffer;
                ppp_rx_trace_cursor = ppp_rx_trace_buffer;
            }
            if (ppp_rx_trace_cursor + count < trace_end) {
                memcpy(ppp_rx_trace_cursor, ppp_receive_buffer, count);
                ppp_rx_trace_cursor += count;
            }
        }
        if ((c = *ppp_receive_read_ptr++) == HDLC_FLAG) {
            if (ppp_receiving && ppp_receiving->length < FRAME_BYTES &&
                ppp_receive_fcs == FCS_GOOD) {
                net_buffer_trim_length(&ppp_receiving, net_buffer_get_length(ppp_receiving) - FCS_BYTES);
                access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 622);
                network_ppp_dispatch_packet(ppp_receiving);
                ppp_receiving = ((void *)0);
                return 1;
            } else if (ppp_receiving && ppp_receiving->length > 0) {
            }
            ppp_receiving = ((void *)0);
            continue;
        }
        if (c == HDLC_ESCAPE) {
            ppp_escape_pending |= 1;
            continue;
        }
        if (!ppp_receiving) {
            ppp_receiving = &ppp_input_frame.packet;
            ppp_receiving->data = data;
            ppp_receiving->length = 0;
            ppp_escape_pending = 0;
            ppp_receive_fcs = FCS_INITIAL;
        }
        if (ppp_escape_pending & 1) {
            ppp_escape_pending &= ~1;
            c ^= HDLC_ESCAPE_BIT;
        }
        if (ppp_receiving->length < FRAME_BYTES) {
            ppp_receiving->data[ppp_receiving->length++] = c;
            ppp_receive_fcs = (((ppp_receive_fcs) >> 8) ^ ppp_fcs16_table[((ppp_receive_fcs) ^ (c)) & 255]);
        }
    }
    if (access_ppp_session_state == AvepppConnectAuthen ||
        access_ppp_session_state == AvepppConnectEstablished) {
        if (!modem_link_is_connected()) {
            access_ppp_session_state = AvepppConnectDisconnected;
        }
    }
    if (0U) {
        count = (Uint16)(unsigned int)ppp_receive_end_ptr;
    }
    return 0;
}
void network_ppp_dispatch_packet(struct ppp_buffer *packet)
{
    struct ppp_session *session;
    struct ppp_ipcp *ipcp;
    struct hdlc_header header;
    struct ppp_buffer *rejected;
    access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 689);
    if (0U) {
        rejected = (struct ppp_buffer *)ppp_debug_source;
    }
    if (!packet) {
        return;
    }
    access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 696);
    session = &network_ppp_session;
    if (packet->data[0] == HDLC_ADDRESS &&
        packet->data[1] == HDLC_CONTROL) {
        if (net_buffer_read_bytes(&packet, ppp_pull_word, HDLC_ADDRESS_CONTROL_BYTES) ==
            HDLC_ADDRESS_CONTROL_BYTES) {
            net_get_be16(ppp_pull_word);
        }
    } else {
    }
    access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 708);
    header.address = HDLC_ADDRESS;
    header.control = HDLC_CONTROL;
    header.protocol = ((&packet) && *(&packet) && (*(&packet))->length > 1 ? ((*(&packet))->length--, (int)*(*(&packet))->data++) : (net_buffer_read_bytes((&packet), &network_ppp_frame_byte, 1) != 1 ? -1 : (int)network_ppp_frame_byte));
    if (!(header.protocol & 1)) {
        header.protocol = (header.protocol << 8) | ((&packet) && *(&packet) && (*(&packet))->length > 1 ? ((*(&packet))->length--, (int)*(*(&packet))->data++) : (net_buffer_read_bytes((&packet), &network_ppp_frame_byte, 1) != 1 ? -1 : (int)network_ppp_frame_byte));
    }
    switch (header.protocol) {
    case PPP_IPV4:
        access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 725);
        if (session->fsm[PPP_IPCP].state != PPP_OPENED) {
            session->receive_errors++;
            break;
        }
        ppp_deliver_ipv4_frame(packet, 0);
        break;
    case PPP_VJ_COMPRESSED:
        access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 741);
        if (session->fsm[PPP_IPCP].state != PPP_OPENED) {
            session->receive_errors++;
            break;
        }
        ipcp = session->fsm[PPP_IPCP].context;
        if (!(ipcp->local.work.negotiate & IPCP_COMPRESS_BIT)) {
            session->receive_errors++;
            break;
        }
        if (network_pp_slhc_uncompress(ipcp->compression, &packet) <= 0) {
            session->receive_errors++;
            break;
        }
        ppp_deliver_ipv4_frame(packet, 0);
        break;
    case PPP_VJ_UNCOMPRESSED:
        access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 776);
        if (session->fsm[PPP_IPCP].state != PPP_OPENED) {
            session->receive_errors++;
            break;
        }
        ipcp = session->fsm[PPP_IPCP].context;
        if (!(ipcp->local.work.negotiate & IPCP_COMPRESS_BIT)) {
            session->receive_errors++;
            break;
        }
        if (network_pp_slhc_remember(ipcp->compression, &packet) <= 0) {
            session->receive_errors++;
            break;
        }
        ppp_deliver_ipv4_frame(packet, 0);
        break;
    case PPP_LCP_PROTOCOL:
        access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 811);
        session->received.protocol.lcp++;
        network_pp_fsm_proc(&session->fsm[PPP_LCP], packet);
        break;
    case PPP_PAP_PROTOCOL:
        access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 822);
        if (session->phase != PPP_AUTH && session->phase != PPP_READY) {
            session->receive_errors++;
            if (session->phase == PPP_DEAD) {
                network_lcp_opening(&session->fsm[PPP_LCP]);
            }
            break;
        }
        session->received.protocol.pap = session->received.protocol.pap + 1;
        ppp_pap_input(&session->fsm[PPP_PAP], packet);
        break;
    case PPP_CHAP_PROTOCOL:
        access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 849);
        if (session->phase != PPP_AUTH && session->phase != PPP_READY) {
            session->receive_errors++;
            if (session->phase == PPP_DEAD) {
                network_lcp_opening(&session->fsm[PPP_LCP]);
            }
            break;
        }
        session->received.protocol.chap++;
        network_pp_chap_proc(&session->fsm[PPP_CHAP], packet);
        break;
    case PPP_IPCP_PROTOCOL:
        access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 876);
        if (session->phase != PPP_READY) {
            session->receive_errors++;
            break;
        }
        session->received.protocol.ipcp = session->received.protocol.ipcp + 1;
        network_pp_fsm_proc(&session->fsm[PPP_IPCP], packet);
        break;
    default:
        access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 897);
        session->unknown_protocol++;
        rejected = network_prepend_header(&header, packet);
        if (!rejected) {
            session->allocation_errors++;
            return;
        }
        if (net_buffer_read_bytes(&rejected, ppp_pull_word, HDLC_ADDRESS_CONTROL_BYTES) ==
            HDLC_ADDRESS_CONTROL_BYTES) {
            net_get_be16(ppp_pull_word);
        }
        network_pp_fsm_send(&session->fsm[PPP_LCP], PPP_PROTOCOL_REJ, 0, rejected);
        break;
    }
    access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 922);
}
short network_ppp_serial_status(short status)
{
    struct ppp_session *session = &network_ppp_session;
    switch (status) {
    case PPP_SERIAL_CONNECT:
        if (session->phase == PPP_DEAD) {
            session->phase = PPP_LINK;
        }
        network_pp_fsm_start(&session->fsm[PPP_LCP]);
        return 0;
    case PPP_SERIAL_HANG_UP:
        network_pp_fsm_down(&session->fsm[PPP_LCP]);
        session->phase = PPP_DEAD;
        return 0;
    }
    return -1;
}
short network_ppp_session_init(void)
{
    struct ppp_session *session;
    access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 1020);
    session = &network_ppp_session;
    memset(session, 0, sizeof(*session));
    session->phase = PPP_DEAD;
    access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 1032);
    network_pp_lcp_init(session);
    access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 1036);
    ppp_pap_init(session);
    access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 1040);
    network_pp_chap_init(session);
    access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 1044);
    network_pp_ipcp_init(session);
    access_debug_trace_noop(1, ppp_debug_format, ppp_debug_source, 1048);
    network_ppp_serial_status(PPP_SERIAL_CONNECT);
    return 0;
}
