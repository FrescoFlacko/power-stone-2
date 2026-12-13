/* @unit 0c19db04-0c19e784 @fill 00 */
typedef struct ppp_buffer *sa2_ppp_buffer_ptr;
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
struct ppp_buffer;
enum {
    PPP_IPV4 = 0x21,
    PPP_VJ_COMPRESSED = 0x2d,
    PPP_VJ_UNCOMPRESSED = 0x2f,
    PPP_IPCP_PROTOCOL = 0x8021,
    PPP_LCP_PROTOCOL = 0xc021,
    PPP_PAP_PROTOCOL = 0xc023,
    PPP_CHAP_PROTOCOL = 0xc223
};
struct ppp_buffer {
    Uint8 *data;
    Uint16 length;
    Uint16 reserved;
};
extern struct ppp_buffer *net_buffer_acquire_reset(Uint16 index);
extern short net_buffer_get_length(const struct ppp_buffer *packet);
extern short net_buffer_read_bytes(struct ppp_buffer **cursor, Uint8 *destination, Uint16 length);
extern Uint8 *net_put_be16(Uint8 *destination, Uint16 value);
extern Uint8 *net_put_be32(Uint8 *destination, Uint32 value);
extern Uint16 net_get_be16(const Uint8 *source);
extern Uint32 net_get_be32(const Uint8 *source);
struct ppp_timer {
    struct ppp_timer *next;
    Uint32 interval, timeout, started;
    void (*callback)(void *);
    void *argument;
    Uint8 state;
};
extern void handshake_store_slot(void);
extern void handshake_jump_slot(void);
extern void handshake_jump_step(void);
extern void network_pp_timerproc(void);
extern long network_pp_clock(void);
extern long network_pp_secclock(void);
enum ppp_fsm_state {
    PPP_CLOSED,
    PPP_LISTEN,
    PPP_REQUEST_SENT,
    PPP_ACK_RECEIVED,
    PPP_ACK_SENT,
    PPP_OPENED,
    PPP_TERMINATE_SENT
};
enum ppp_code {
    PPP_CONFIG_REQ = 1,
    PPP_CONFIG_ACK,
    PPP_CONFIG_NAK,
    PPP_CONFIG_REJ,
    PPP_TERM_REQ,
    PPP_TERM_ACK,
    PPP_CODE_REJ,
    PPP_PROTOCOL_REJ,
    PPP_ECHO_REQ,
    PPP_ECHO_REPLY,
    PPP_DISCARD_REQ,
    PPP_QUALITY_REPORT
};
enum ppp_protocol_index { PPP_LCP, PPP_PAP, PPP_IPCP, PPP_CHAP, PPP_PROTOCOLS };
enum ppp_phase { PPP_DEAD, PPP_LINK, PPP_AUTH, PPP_READY, PPP_TERMINATING };
enum {
    PPP_AUTH_LOCAL = 0x10,
    PPP_AUTH_REMOTE = 0x20,
    PPP_PASSIVE = 0x40,
    PPP_ACTIVE = 0x80
};
enum { PPP_FAULT_NONE, PPP_FAULT_FAILED, PPP_FAULT_REFUSED };
struct ppp_session;
struct ppp_fsm;
struct ppp_control_header {
    Uint8 code, id;
    Uint16 length;
};
struct ppp_option_header {
    Uint8 type, length;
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
extern short stream_packet_decode_two_byte(struct ppp_option_header *option, struct ppp_buffer **packet);
extern short network_pp_fsm_send(struct ppp_fsm *fsm, Uint8 code, Uint8 id,
                  struct ppp_buffer *data);
extern void network_pp_fsm_reset(struct ppp_fsm *fsm);
extern void network_pp_fsm_start(struct ppp_fsm *fsm);
extern void network_pp_fsm_down(struct ppp_fsm *fsm);
extern void network_pp_fsm_close(struct ppp_fsm *fsm);
extern void network_pp_fsm_init(struct ppp_fsm *fsm);
extern short network_pp_channel_mark_up(struct ppp_fsm *fsm);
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
enum { LCP_PAP_OPTION_BYTES = 4, LCP_CHAP_OPTION_BYTES = 5 };
enum { LCP_MIN_MRU = 128, LCP_MAX_MRU = 4096, CHAP_MD5 = 5 };
struct ppp_lcp_options;
struct ppp_lcp_side;
extern Uint8 ppp_lcp_option_sizes[LCP_OPTION_TYPES];
enum {
    PPP_AUTH_PAP = 0,
    PPP_AUTH_NONE = 1,
    PPP_AUTH_CHAP = 2,
    PPP_AUTH_AUTO = 4,
    PPP_AUTH_METHOD = 0x7f,
    PPP_AUTH_PEER = 0x80,
    PPP_LINK_FAILED = -17,
    PPP_AUTH_REJECTED = -18
};
struct ppp_connection {
    Uint32 character_map;
    Uint16 address_compression, authentication;
    Sint32 magic_number;
    Uint16 mru, protocol_compression;
    char *login, *password;
};
extern short network_ppp_serial_status(short status);
extern int network_ppp_is_abort(void);
struct ppp_connection;
extern void ppp_pap_auth_peer_begin(struct ppp_session *session);
extern short ppp_pap_auth_with_peer_begin(struct ppp_session *session);
extern void ppp_pap_lower_down(struct ppp_fsm *fsm);
extern short network_pp_chap_local(struct ppp_session *session);
extern short network_pp_chap_remote(struct ppp_session *session);
enum { PPP_SERIAL_HANG_UP = 129, PPP_SERIAL_CONNECT };

extern ppp_check network_lcp_request, network_lcp_ack, network_lcp_nak, network_lcp_reject;
extern Uint8 network_lcp_option_bytes[4], network_lcp_option_byte;
enum { LCP_OPTION_HEADER_BYTES = 2 };
extern struct ppp_protocol ppp_lcp_protocol;
extern struct ppp_lcp_options ppp_lcp_default_options;
extern Uint16 ppp_lcp_default_negotiate;
extern struct ppp_lcp network_lcp_context;
short network_lcp_set_accm(struct ppp_lcp_side *side, long map);
void channel_set_control_bit_eight(struct ppp_lcp_side *side, short disable);
short channel_set_format_mode(struct ppp_lcp_side *side, short method);
short network_lcp_set_magic(struct ppp_lcp_side *side, long magic_number);
short channel_set_frame_limit(struct ppp_lcp_side *side, short mru);
short channel_set_control_bit_seven(struct ppp_lcp_side *side, short disable);
void network_lcp_emit_option(struct ppp_buffer **packet,
                            const struct ppp_lcp_options *settings, unsigned char type,
                            unsigned char length, struct ppp_buffer **parameters);
void network_lcp_write_options(struct ppp_buffer **packet,
                              const struct ppp_lcp_options *settings,
                              short mask);
sa2_ppp_buffer_ptr network_lcp_make_request(struct ppp_fsm *fsm);
short network_lcp_check(struct ppp_buffer **packet, struct ppp_lcp *lcp,
                       struct ppp_lcp_side *side,
                       struct ppp_option_header *option, short request);
short network_lcp_request(struct ppp_fsm *fsm, struct ppp_control_header *header,
                         struct ppp_buffer *data);
short network_lcp_ack(struct ppp_fsm *fsm, struct ppp_control_header *header,
                     struct ppp_buffer *data);
short network_lcp_nak(struct ppp_fsm *fsm, struct ppp_control_header *header,
                     struct ppp_buffer *data);
short network_lcp_reject(struct ppp_fsm *fsm, struct ppp_control_header *header,
                        struct ppp_buffer *data);
void network_lcp_reset(struct ppp_fsm *fsm);
void network_lcp_starting(struct ppp_fsm *fsm);
void network_lcp_stopping();
void network_lcp_closing(struct ppp_fsm *fsm);
void network_lcp_opening(struct ppp_fsm *fsm);
void network_lcp_release();
short network_pp_dolcp_open(struct ppp_fsm *fsm, struct ppp_connection *configuration);
void network_ppp_ready(struct ppp_session *session);
void network_pp_lcp_init(struct ppp_session *session);
short network_pp_lcp_monitor(struct ppp_fsm *fsm);

short network_lcp_set_accm(struct ppp_lcp_side *side, long map)
{
    side->want.accm = map;
    if (map != (-1)) {
        side->want.negotiate |= (1U << (LCP_ACCM));
        side->will_negotiate |= (1U << (LCP_ACCM));
    } else {
        side->want.negotiate &= ~(1U << (LCP_ACCM));
        side->will_negotiate &= ~(1U << (LCP_ACCM));
    }
    return 0;
}

void channel_set_control_bit_eight(struct ppp_lcp_side *side, short disable)
{
    if (disable == 0) {
        side->will_negotiate |= (1U << (LCP_ADDRESS_COMPRESSION));
    } else {
        side->will_negotiate &= ~(1U << (LCP_ADDRESS_COMPRESSION));
    }
}

short channel_set_format_mode(struct ppp_lcp_side *side, short method)
{
    if (method == PPP_AUTH_PAP) {
        side->want.negotiate |= (1U << (LCP_AUTHENTICATION));
        side->want.authentication = PPP_PAP_PROTOCOL;
    } else if (method == PPP_AUTH_NONE) {
        side->want.negotiate &= ~(1U << (LCP_AUTHENTICATION));
        side->want.chap_any = 0;
    } else if (method == PPP_AUTH_CHAP) {
        side->want.negotiate |= (1U << (LCP_AUTHENTICATION));
        side->want.authentication = PPP_CHAP_PROTOCOL;
        side->want.chap_algorithm = CHAP_MD5;
        side->want.chap_any = 0;
    } else if (method == PPP_AUTH_AUTO) {
        side->want.negotiate |= (1U << (LCP_AUTHENTICATION));
        side->want.authentication = PPP_CHAP_PROTOCOL;
        side->want.chap_algorithm = CHAP_MD5;
        side->want.chap_any = 1;
    } else {
        return 1;
    }
    return 0;
}

short network_lcp_set_magic(struct ppp_lcp_side *side, long magic_number)
{
    if (magic_number != 0) {
        side->want.negotiate |= (1U << (LCP_MAGIC));
    } else {
        side->want.negotiate &= ~(1U << (LCP_MAGIC));
    }
    side->want.magic_number = magic_number;
    return 0;
}

short channel_set_frame_limit(struct ppp_lcp_side *side, short mru)
{
    if (mru < LCP_MIN_MRU || mru > LCP_MAX_MRU) {
        return -1;
    }
    side->want.negotiate |= (1U << (LCP_MRU));
    side->want.mru = mru;
    return 0;
}

short channel_set_control_bit_seven(struct ppp_lcp_side *side, short disable)
{
    if (disable == 0) {
        side->will_negotiate |= (1U << (LCP_PROTOCOL_COMPRESSION));
    } else {
        side->will_negotiate &= ~(1U << (LCP_PROTOCOL_COMPRESSION));
    }
    return 0;
}

void network_lcp_emit_option(struct ppp_buffer **packet,
                            const struct ppp_lcp_options *settings, unsigned char type,
                            unsigned char length, struct ppp_buffer **parameters)
{
    struct ppp_buffer *output;
    Uint8 *bytes;
    Uint8 *length_byte;
    short remaining = length - LCP_OPTION_HEADER_BYTES;
    if (*packet == ((void *)0)) {
        *packet = net_buffer_acquire_reset(1);
        if (*packet == ((void *)0)) {
            return;
        }
    }
    output = *packet;
    bytes = output->data + output->length;
    *bytes++ = type;
    length_byte = bytes;
    *bytes++ = length;
    switch (type) {
    case LCP_MRU:
        bytes = net_put_be16(bytes, settings->mru);
        remaining -= 2;
        break;
    case LCP_ACCM:
        bytes = net_put_be32(bytes, settings->accm);
        remaining -= 4;
        break;
    case LCP_AUTHENTICATION:
        bytes = net_put_be16(bytes, settings->authentication);
        remaining -= 2;
        if (settings->authentication == PPP_CHAP_PROTOCOL) {
            *length_byte = LCP_CHAP_OPTION_BYTES;
            *bytes++ = settings->chap_algorithm;
            if (length == LCP_PAP_OPTION_BYTES) {
                length++;
            }
            remaining = 0;
        }
        if (settings->authentication == PPP_PAP_PROTOCOL) {
            *length_byte = LCP_PAP_OPTION_BYTES;
            if (length == LCP_CHAP_OPTION_BYTES) {
                length--;
            }
            remaining = 0;
        }
        break;
    case LCP_MAGIC:
        bytes = net_put_be32(bytes, settings->magic_number);
        remaining -= 4;
        break;
    case LCP_PROTOCOL_COMPRESSION:
    case LCP_ADDRESS_COMPRESSION:
    case LCP_ENCRYPTION:
    case LCP_QUALITY:
    default:
        break;
    }
    while (remaining-- > 0) {
        *bytes++ = (net_buffer_read_bytes((parameters), &network_lcp_option_byte, 1) != 1 ? -1 : network_lcp_option_byte);
    }
    output->length += length;
}

void network_lcp_write_options(struct ppp_buffer **packet,
                              const struct ppp_lcp_options *settings,
                              short mask)
{
    short type;
    for (type = LCP_MRU; type <= (short)LCP_ADDRESS_COMPRESSION; type++) {
        if (mask & (1 << (type))) {
            network_lcp_emit_option(packet, settings, type, ppp_lcp_option_sizes[type],
                            ((void *)0));
        }
    }
}

sa2_ppp_buffer_ptr network_lcp_make_request(struct ppp_fsm *fsm)
{
    struct ppp_lcp *lcp = fsm->context;
    struct ppp_buffer *packet = ((void *)0);
    packet = net_buffer_acquire_reset(0);
    if (!packet) {
        return ((void *)0);
    }
    network_lcp_write_options(&packet, &lcp->local.work, lcp->local.work.negotiate);
    return packet;
}

short network_lcp_check(struct ppp_buffer **packet, struct ppp_lcp *lcp,
                       struct ppp_lcp_side *side,
                       struct ppp_option_header *option, short request)
{
    short remaining = option->length - LCP_OPTION_HEADER_BYTES;
    int option_result = PPP_CONFIG_ACK;
    switch (option->type) {
    case LCP_MRU:
        side->work.mru = (net_buffer_read_bytes((packet), network_lcp_option_bytes, 2) != 2 ? -1 : net_get_be16(network_lcp_option_bytes));
        remaining -= 2;
        if (side->work.mru < LCP_MIN_MRU) {
            side->work.mru = LCP_MIN_MRU;
            option_result = PPP_CONFIG_NAK;
        } else if (side->work.mru > LCP_MAX_MRU) {
            side->work.mru = LCP_MAX_MRU;
            option_result = PPP_CONFIG_NAK;
        }
        if (!request) {
            break;
        }
        if ((side->want.negotiate & (1U << (LCP_MRU))) &&
            side->work.mru > side->want.mru) {
            side->work.mru = side->want.mru;
            option_result = PPP_CONFIG_NAK;
        }
        break;
    case LCP_ACCM:
        side->work.accm = (net_buffer_read_bytes((packet), network_lcp_option_bytes, 4) != 4 ? 0 : net_get_be32(network_lcp_option_bytes));
        remaining -= 4;
        if ((!request || (side->want.negotiate & (1U << (LCP_ACCM)))) &&
            side->work.accm != (side->work.accm | side->want.accm)) {
            side->work.accm |= side->want.accm;
            option_result = PPP_CONFIG_NAK;
        }
        break;
    case LCP_AUTHENTICATION:
        side->work.authentication = (net_buffer_read_bytes((packet), network_lcp_option_bytes, 2) != 2 ? -1 : net_get_be16(network_lcp_option_bytes));
        remaining -= 2;
        if (side->work.authentication == PPP_CHAP_PROTOCOL) {
            side->work.chap_algorithm = (net_buffer_read_bytes((packet), &network_lcp_option_byte, 1) != 1 ? -1 : network_lcp_option_byte);
            remaining -= 1;
        }
        if (side->want.chap_any) {
            if (side->work.authentication == PPP_PAP_PROTOCOL ||
                (side->work.authentication == PPP_CHAP_PROTOCOL &&
                 (Sint8)side->work.chap_algorithm == CHAP_MD5)) {
                side->want.authentication = side->work.authentication;
                side->want.chap_algorithm = side->work.chap_algorithm;
                break;
            }
            side->work.authentication = PPP_PAP_PROTOCOL;
            side->work.chap_algorithm = 0;
            option_result = PPP_CONFIG_NAK;
            option->length = LCP_PAP_OPTION_BYTES;
            while (remaining > 0) {
                remaining--;
                if ((net_buffer_read_bytes((packet), &network_lcp_option_byte, 1) != 1 ? -1 : network_lcp_option_byte) == -1) {
                    return -1;
                }
            }
            break;
        }
        if (side->work.authentication != side->want.authentication ||
            (side->work.authentication == PPP_CHAP_PROTOCOL &&
             side->work.chap_algorithm != side->want.chap_algorithm)) {
            side->work.authentication = side->want.authentication;
            option_result = PPP_CONFIG_NAK;
            side->work.chap_algorithm = side->want.chap_algorithm;
        }
        break;
    case LCP_MAGIC:
        side->work.magic_number = (net_buffer_read_bytes((packet), network_lcp_option_bytes, 4) != 4 ? 0 : net_get_be32(network_lcp_option_bytes));
        remaining -= 4;
        if (side->work.magic_number == 0 ||
            lcp->remote.work.magic_number == lcp->local.work.magic_number) {
            side->work.magic_number += network_pp_clock();
            option_result = PPP_CONFIG_NAK;
        }
        break;
    case LCP_PROTOCOL_COMPRESSION:
    case LCP_ADDRESS_COMPRESSION:
        break;
    case 0:
    case LCP_ENCRYPTION:
    case LCP_QUALITY:
    default:
        option_result = PPP_CONFIG_REJ;
        break;
    }
    if (option->type > LCP_ADDRESS_COMPRESSION ||
        !(side->will_negotiate & (1 << (option->type)))) {
        option_result = PPP_CONFIG_REJ;
    }
    if (remaining < 0) {
        return -1;
    }
    if (!request && remaining > 0) {
        while (remaining-- > 0) {
            if ((net_buffer_read_bytes((packet), &network_lcp_option_byte, 1) != 1 ? -1 : network_lcp_option_byte) == -1) {
                return -1;
            }
        }
    }
    switch (option_result) {
    }
    return option_result;
}

short network_lcp_request(struct ppp_fsm *fsm, struct ppp_control_header *header,
                         struct ppp_buffer *data)
{
    struct ppp_lcp *lcp = fsm->context;
    long left = (short)header->length;
    struct ppp_buffer *reply = ((void *)0);
    short reply_result = PPP_CONFIG_ACK;
    short suggested;
    struct ppp_option_header option;
    short option_result;
    lcp->remote.work.negotiate = 0;
    reply = net_buffer_acquire_reset(1);
    if (lcp->remote.want.chap_any) {
        lcp->remote.work.authentication = 0;
        lcp->remote.work.negotiate |= (1U << (LCP_AUTHENTICATION));
    }
    while (left > 0 && stream_packet_decode_two_byte(&option, &data) != -1) {
        if ((left -= option.length) < 0) {
            return -1;
        }
        option_result = network_lcp_check(&data, lcp, &lcp->remote, &option, 1);
        if (option_result == -1) {
            return -1;
        }
        if (option_result < reply_result) {
            continue;
        } else if (option_result > reply_result) {
            reply = ((void *)0);
            reply_result = option_result;
        }
        if (option_result != PPP_CONFIG_REJ &&
            option.type <= LCP_ADDRESS_COMPRESSION) {
            lcp->remote.work.negotiate |= (1 << (option.type));
        }
        network_lcp_emit_option(&reply, &lcp->remote.work, option.type, option.length,
                        &data);
    }
    suggested = lcp->remote.want.negotiate & ~lcp->remote.work.negotiate;
    if (reply_result == PPP_CONFIG_NAK) {
        if (fsm->nak_retries > 0) {
            network_lcp_write_options(&reply, &lcp->remote.work, suggested);
            fsm->nak_retries--;
        } else {
            reply_result = PPP_CONFIG_REJ;
        }
    }
    network_pp_fsm_send(fsm, reply_result, header->id, reply);
    return reply_result != PPP_CONFIG_ACK;
}

short network_lcp_ack(struct ppp_fsm *fsm, struct ppp_control_header *header,
                     struct ppp_buffer *data)
{
    struct ppp_buffer *request_packet;
    short error = 0;
    if (header->id != fsm->last_id) {
        return -1;
    }
    request_packet = network_lcp_make_request(fsm);
    if ((short)header->length != net_buffer_get_length(request_packet)) {
        error = 1;
    } else {
        short requested_byte;
        short acknowledged_byte;
        while ((requested_byte = (net_buffer_read_bytes((&request_packet), &network_lcp_option_byte, 1) != 1 ? -1 : network_lcp_option_byte)) != -1) {
            if ((acknowledged_byte = (net_buffer_read_bytes((&data), &network_lcp_option_byte, 1) != 1 ? -1 : network_lcp_option_byte)) == -1 ||
                acknowledged_byte != requested_byte) {
                error = 1;
                break;
            }
        }
    }
    if (error) {
        return -1;
    }
    return 0;
}

short network_lcp_nak(struct ppp_fsm *fsm, struct ppp_control_header *header,
                     struct ppp_buffer *data)
{
    struct ppp_lcp *lcp = fsm->context;
    struct ppp_lcp_side *local = &lcp->local;
    long left = (short)header->length;
    struct ppp_option_header option;
    short last_option = 0;
    short result;
    if (header->id != fsm->last_id) {
        return -1;
    }
    while (left > 0 && stream_packet_decode_two_byte(&option, &data) != -1) {
        if ((left -= option.length) < 0) {
            return -1;
        }
        if (option.type <= LCP_ADDRESS_COMPRESSION) {
            if (option.type < last_option ||
                !(local->work.negotiate & (1 << (option.type)))) {
                if (local->work.negotiate & (1 << (option.type))) {
                    return -1;
                }
                local->work.negotiate |= (1 << (option.type));
                last_option = LCP_OPTION_TYPES;
            } else {
                last_option = option.type;
            }
        }
        result = network_lcp_check(&data, lcp, local, &option, 0);
        if (result == -1) {
            return -1;
        }
        if (result == PPP_CONFIG_REJ &&
            option.type <= LCP_ADDRESS_COMPRESSION) {
            if (option.type != LCP_AUTHENTICATION ||
                !(local->work.negotiate & (1 << (option.type)))) {
                local->work.negotiate &= ~(1 << (option.type));
            }
        }
    }
    return 0;
}

short network_lcp_reject(struct ppp_fsm *fsm, struct ppp_control_header *header,
                        struct ppp_buffer *data)
{
    struct ppp_lcp *lcp = fsm->context;
    struct ppp_lcp_side *local = &lcp->local;
    long left = (short)header->length;
    struct ppp_option_header option;
    short last_option = 0;
    if (header->id != fsm->last_id) {
        return -1;
    }
    while (left > 0 && stream_packet_decode_two_byte(&option, &data) != -1) {
        short remaining;
        if ((left -= option.length) < 0) {
            return -1;
        }
        if (option.type <= LCP_ADDRESS_COMPRESSION) {
            if (option.type < last_option ||
                !(local->work.negotiate & (1 << (option.type)))) {
                return -1;
            }
        }
        for (remaining = option.length - LCP_OPTION_HEADER_BYTES;
             remaining-- > 0;) {
            if ((net_buffer_read_bytes((&data), &network_lcp_option_byte, 1) != 1 ? -1 : network_lcp_option_byte) == -1) {
                return -1;
            }
        }
        last_option = option.type;
        if (option.type <= LCP_ADDRESS_COMPRESSION) {
            if (option.type != LCP_AUTHENTICATION ||
                !(local->work.negotiate & (1 << (option.type)))) {
                local->work.negotiate &= ~(1 << (option.type));
            }
        }
    }
    return 0;
}

void network_lcp_reset(struct ppp_fsm *fsm)
{
    struct ppp_lcp *lcp = fsm->context;
    if (lcp->local.want.negotiate & (1U << (LCP_MAGIC))) {
        lcp->local.want.magic_number += network_pp_clock();
    }
    lcp->local.work = lcp->local.want;
    lcp->local.will_negotiate |= lcp->local.want.negotiate;
    lcp->remote.work.negotiate = 0;
    lcp->remote.will_negotiate |= lcp->remote.want.negotiate;
}

void network_lcp_starting(struct ppp_fsm *fsm)
{
    fsm->session->phase = PPP_LINK;
}

void network_lcp_stopping()
{
    network_ppp_serial_status(PPP_SERIAL_HANG_UP);
}

void network_lcp_closing(struct ppp_fsm *fsm)
{
    struct ppp_session *session = fsm->session;
    session->phase = PPP_TERMINATING;
    network_pp_fsm_down(&session->fsm[PPP_IPCP]);
    ppp_pap_lower_down(&session->fsm[PPP_PAP]);
}

void network_lcp_opening(struct ppp_fsm *fsm)
{
    struct ppp_lcp *lcp = fsm->context;
    fsm->session->phase = PPP_AUTH;
    fsm->session->flags &= ~(PPP_AUTH_LOCAL | PPP_AUTH_REMOTE);
    fsm->session->peer_name = ((void *)0);
    if (lcp->local.work.negotiate & (1U << (LCP_AUTHENTICATION))) {
        switch (lcp->local.work.authentication) {
        case PPP_PAP_PROTOCOL:
            ppp_pap_auth_peer_begin(fsm->session);
            break;
        case PPP_CHAP_PROTOCOL:
            network_pp_chap_local(fsm->session);
            network_pp_chap_remote(fsm->session);
            break;
        }
    }
    if (lcp->remote.work.negotiate & (1U << (LCP_AUTHENTICATION))) {
        switch (lcp->remote.work.authentication) {
        case PPP_PAP_PROTOCOL:
            ppp_pap_auth_with_peer_begin(fsm->session);
            break;
        case PPP_CHAP_PROTOCOL:
            network_pp_chap_remote(fsm->session);
            network_pp_chap_local(fsm->session);
            break;
        }
    }
    network_ppp_ready(fsm->session);
}

void network_lcp_release()
{
}

short network_pp_dolcp_open(struct ppp_fsm *fsm, struct ppp_connection *configuration)
{
    struct ppp_fsm *link_fsm = fsm;
    struct ppp_lcp *lcp;
    network_pp_fsm_reset(link_fsm);
    network_pp_channel_mark_up(link_fsm);
    network_lcp_starting(link_fsm);
    if (link_fsm->session->phase >= PPP_LINK) {
        lcp = link_fsm->context;
        channel_set_frame_limit(&lcp->local, configuration->mru);
        network_lcp_set_accm(&lcp->local, configuration->character_map);
        if ((configuration->authentication & PPP_AUTH_PEER) ||
            configuration->authentication == PPP_AUTH_AUTO) {
            channel_set_format_mode(&lcp->remote, configuration->authentication &
                                                     PPP_AUTH_METHOD);
        } else {
            channel_set_format_mode(&lcp->remote, configuration->authentication);
            channel_set_format_mode(&lcp->local, configuration->authentication);
        }
        network_lcp_set_magic(&lcp->local, configuration->magic_number);
        channel_set_control_bit_seven(&lcp->local,
                                     configuration->protocol_compression);
        channel_set_control_bit_eight(&lcp->local,
                                    configuration->address_compression);
        network_pp_fsm_start(link_fsm);
    }
    return 0;
}

void network_ppp_ready(struct ppp_session *session)
{
    if (!(session->flags & (PPP_AUTH_LOCAL | PPP_AUTH_REMOTE))) {
        session->phase = PPP_READY;
        session->up_since = network_pp_secclock();
        network_pp_fsm_start(&session->fsm[PPP_IPCP]);
    }
}

void network_pp_lcp_init(struct ppp_session *session)
{
    struct ppp_fsm *fsm = &session->fsm[PPP_LCP];
    struct ppp_lcp *lcp;
    fsm->session = session;
    fsm->protocol = &ppp_lcp_protocol;
    fsm->context = lcp = &network_lcp_context;
    lcp->local.want = ppp_lcp_default_options;
    lcp->local.will_negotiate = ppp_lcp_default_negotiate;
    lcp->remote.want = ppp_lcp_default_options;
    lcp->remote.work = ppp_lcp_default_options;
    lcp->remote.will_negotiate = ppp_lcp_default_negotiate;
    network_pp_fsm_init(fsm);
}

short network_pp_lcp_monitor(struct ppp_fsm *fsm)
{
    struct ppp_session *session = fsm->session;
    fsm->fault = PPP_FAULT_NONE;
    while (fsm->state != PPP_OPENED) {
        if (network_ppp_is_abort() || fsm->fault != PPP_FAULT_NONE ||
            session->phase == PPP_TERMINATING) {
            network_pp_fsm_close(fsm);
            fsm->fault = PPP_FAULT_NONE;
            return -1;
        }
        handshake_jump_slot();
        handshake_jump_step();
        network_pp_timerproc();
        handshake_store_slot();
    }
    fsm->fault = PPP_FAULT_NONE;
    return 0;
}
