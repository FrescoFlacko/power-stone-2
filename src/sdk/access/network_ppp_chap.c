/* @unit 0c19c948-0c19d19c @fill 00 */
typedef struct ppp_buffer *sa2_ppp_buffer_ptr;
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
extern int runtime_memory_compare(const void *s1, const void *s2, size_t n);
extern void *memset(void *s, int c, size_t n);
extern size_t strlen(const char *s);
typedef struct {
    Uint32 state[4];
    Uint32 count[2];
    Uint8 buffer[64];
} MD5_CTX;
extern void network_md5_init(MD5_CTX *context);
extern void network_md5_update(MD5_CTX *context, const Uint8 *input, unsigned int length);
extern void network_md5_final(Uint8 digest[16], MD5_CTX *context);
struct ppp_buffer {
    Uint8 *data;
    Uint16 length;
    Uint16 reserved;
};
extern struct ppp_buffer *net_buffer_acquire_reset(Uint16 index);
extern void net_buffer_trim_length(struct ppp_buffer **cursor, short length);
extern short net_buffer_read_bytes(struct ppp_buffer **cursor, Uint8 *destination, Uint16 length);
extern struct ppp_buffer *net_buffer_create_from_copy(const Uint8 *source, Uint16 length);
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
extern void retry_timer_disarm(struct ppp_timer *timer);
extern void network_pp_set_timer(struct ppp_timer *timer, Uint32 interval);
extern void network_pp_timerproc(void);
extern void network_pp_srandom(void);
extern short network_pp_random(void);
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
extern short stream_packet_decode_four_byte(struct ppp_control_header *header, struct ppp_buffer **packet);
extern short network_pp_fsm_send(struct ppp_fsm *fsm, Uint8 code, Uint8 id,
                  struct ppp_buffer *data);
extern void network_pp_fsm_close(struct ppp_fsm *fsm);
extern void network_ppp_ready(struct ppp_session *session);
extern int network_ppp_is_abort(void);
struct ppp_buffer;
enum { CHAP_CHALLENGE = 1, CHAP_RESPONSE, CHAP_SUCCESS, CHAP_FAILURE };
enum { CHAP_NAME_BYTES = 128, CHAP_CHALLENGE_BYTES = 128 };
enum { CHALLENGE_MIN_BYTES = 16, CHALLENGE_SPREAD = 0x1f };
struct chap_context {
    char *login, *secret, *message;
};
extern ppp_event link_reset_peer_streams;
extern Uint8 pull_word[4], network_chap_value_byte;
extern Uint16 network_chap_challenge_length;
extern Uint8 network_chap_challenge[CHAP_CHALLENGE_BYTES];
extern struct chap_context network_chap_context;
extern char network_chap_user_name[CHAP_NAME_BYTES], network_chap_secret[CHAP_NAME_BYTES];
extern struct ppp_protocol ppp_chap_protocol;
extern char network_chap_welcome_message[12];
extern char network_chap_timeout_message[16];
extern char network_chap_retry_exceeded_message[24];
sa2_ppp_buffer_ptr link_build_challenge_buffer(struct ppp_fsm *fsm);
void link_reset_peer_streams(struct ppp_fsm *fsm);
void link_clear_session_flags(struct ppp_fsm *fsm, int flag);
void network_chap_respond(struct ppp_fsm *fsm, struct ppp_control_header *header,
                         struct ppp_buffer *packet);
short network_chap_verify(struct ppp_fsm *fsm, struct ppp_control_header *header,
                         struct ppp_buffer *packet);
void network_chap_timeout(void *argument);
short network_pp_dochap_user(char *login, char *secret, void *argument);
void network_pp_chap_proc(struct ppp_fsm *fsm, struct ppp_buffer *packet);
void network_pp_chap_init(struct ppp_session *session);
short network_pp_chap_local(struct ppp_session *session);
short network_pp_chap_remote(struct ppp_session *session);
short network_pp_chap_monitor(struct ppp_fsm *fsm);

sa2_ppp_buffer_ptr link_build_challenge_buffer(struct ppp_fsm *fsm)
{
    struct chap_context *chap = fsm->context;
    struct ppp_buffer *packet;
    Uint8 *output;
    int length;
    int i;
    if (chap->login == ((void *)0) || chap->secret == ((void *)0)) {
        return ((void *)0);
    }
    packet = net_buffer_acquire_reset(0);
    if (packet == ((void *)0)) {
        return ((void *)0);
    }
    output = packet->data;
    network_pp_srandom();
    network_chap_challenge_length = (network_pp_random() & CHALLENGE_SPREAD) + CHALLENGE_MIN_BYTES;
    *output++ = network_chap_challenge_length;
    for (i = 0; i < network_chap_challenge_length; i++) {
        *output++ = network_pp_random();
    }
    length = strlen(chap->login);
    if (length > 0) {
        _builtin_strcpy((char *)output, chap->login);
        output += length;
        *output++ = '\0';
        *output = '\0';
    }
    packet->length += length + network_chap_challenge_length + 2;
    length = packet->length;
    if ((unsigned int)length > sizeof(network_chap_challenge)) {
        length = sizeof(network_chap_challenge);
    }
    memcpy(network_chap_challenge, packet->data, length);
    return packet;
}

void link_reset_peer_streams(struct ppp_fsm *fsm)
{
    struct ppp_session *session = fsm->session;
    network_pp_fsm_close(&session->fsm[PPP_CHAP]);
    network_pp_fsm_close(&session->fsm[PPP_LCP]);
}

void link_clear_session_flags(struct ppp_fsm *fsm, int flag)
{
    struct ppp_session *session = fsm->session;
    retry_timer_disarm(&fsm->timer);
    if (!((fsm->flags &= ~flag) & PPP_AUTH_LOCAL)) {
        fsm->state = PPP_OPENED;
    }
    session->flags &= ~flag;
    if (flag == PPP_AUTH_LOCAL) {
        session->flags &= ~PPP_AUTH_REMOTE;
    }
    network_ppp_ready(session);
}

void network_chap_respond(struct ppp_fsm *fsm, struct ppp_control_header *header,
                         struct ppp_buffer *packet)
{
    struct chap_context *chap = fsm->context;
    struct ppp_buffer *reply;
    Uint8 *value = ((void *)0);
    Uint8 *cursor;
    Uint8 *name_cursor;
    short length;
    short value_length;
    short name_length;
    int i;
    Uint16 secret_length;
    short login_length;
    MD5_CTX hash;
    Uint8 name[33];
    Uint8 value_bytes[64];
    Uint8 hashed[129];
    Uint8 response[129];
    length = header->length;
    value_length = (net_buffer_read_bytes((&packet), &network_chap_value_byte, 1) != 1 ? -1 : network_chap_value_byte);
    if (value_length != -1) {
        cursor = value = value_bytes;
        for (i = 0; i < value_length; i++) {
            *cursor++ = ((&packet) && *(&packet) && (*(&packet))->length > 1 ? ((*(&packet))->length--, (int)*(*(&packet))->data++) : (net_buffer_read_bytes((&packet), &network_chap_value_byte, 1) != 1 ? -1 : (int)network_chap_value_byte));
        }
    }
    name_length = length - value_length - 1;
    if (name_length < 0) {
        name_length = 0;
    }
    if (name_length != 0) {
        name_cursor = name;
        for (i = 0; i < name_length; i++) {
            *name_cursor++ = ((&packet) && *(&packet) && (*(&packet))->length > 1 ? ((*(&packet))->length--, (int)*(*(&packet))->data++) : (net_buffer_read_bytes((&packet), &network_chap_value_byte, 1) != 1 ? -1 : (int)network_chap_value_byte));
        }
        *name_cursor = '\0';
    }
    hashed[0] = header->id;
    _builtin_strcpy((char *)&hashed[1], chap->secret);
    secret_length = strlen(chap->secret);
    login_length = strlen(chap->login);
    memcpy(&hashed[secret_length + 1], value, value_length);
    memset(response, 0, sizeof(response));
    response[0] = 16;
    network_md5_init(&hash);
    network_md5_update(&hash, hashed, secret_length + value_length + 1);
    network_md5_final(&response[1], &hash);
    memcpy(&response[1 + 16], chap->login, login_length);
    reply = net_buffer_create_from_copy(response, login_length + 1 + 16);
    network_pp_fsm_send(fsm, CHAP_RESPONSE, header->id, reply);
    if (fsm->nak_retries > 0) {
        fsm->nak_retries--;
    } else {
        link_reset_peer_streams(fsm);
    }
}

short network_chap_verify(struct ppp_fsm *fsm, struct ppp_control_header *header,
                         struct ppp_buffer *packet)
{
    struct chap_context *chap = fsm->context;
    struct ppp_buffer *reply;
    Uint8 *value = ((void *)0);
    Uint8 *cursor;
    Uint8 *name_cursor;
    short length;
    short value_length;
    short name_length;
    int i;
    short secret_length;
    short code;
    short result;
    MD5_CTX hash;
    Uint8 name[33];
    Uint8 value_bytes[64];
    Uint8 hashed[129];
    Uint8 message[129];
    if (header->id != fsm->last_id) {
        return -1;
    }
    length = header->length;
    value_length = (net_buffer_read_bytes((&packet), &network_chap_value_byte, 1) != 1 ? -1 : network_chap_value_byte);
    if (value_length != -1) {
        cursor = value = value_bytes;
        for (i = 0; i < value_length; i++) {
            *cursor++ = ((&packet) && *(&packet) && (*(&packet))->length > 1 ? ((*(&packet))->length--, (int)*(*(&packet))->data++) : (net_buffer_read_bytes((&packet), &network_chap_value_byte, 1) != 1 ? -1 : (int)network_chap_value_byte));
        }
    }
    name_length = length - value_length - 1;
    if (name_length < 0) {
        name_length = 0;
    }
    if (name_length != 0) {
        name_cursor = name;
        for (i = 0; i < name_length; i++) {
            *name_cursor++ = ((&packet) && *(&packet) && (*(&packet))->length > 1 ? ((*(&packet))->length--, (int)*(*(&packet))->data++) : (net_buffer_read_bytes((&packet), &network_chap_value_byte, 1) != 1 ? -1 : (int)network_chap_value_byte));
        }
        *name_cursor = '\0';
    }
    hashed[0] = header->id;
    _builtin_strcpy((char *)&hashed[1], chap->secret);
    secret_length = strlen(chap->secret);
    network_md5_init(&hash);
    network_md5_update(&hash, hashed, secret_length + 1);
    network_md5_update(&hash, &network_chap_challenge[1], network_chap_challenge_length);
    network_md5_final(message, &hash);
    if (runtime_memory_compare(message, value, 16) == 0) {
        _builtin_strcpy((char *)message, network_chap_welcome_message);
        code = CHAP_SUCCESS;
        result = 0;
    } else {
        _builtin_strcpy((char *)message, network_chap_welcome_message);
        code = CHAP_SUCCESS;
        result = 0;
    }
    reply = net_buffer_create_from_copy(message, strlen((char *)message));
    network_pp_fsm_send(fsm, code, header->id, reply);
    return result;
}

void network_chap_timeout(void *argument)
{
    struct ppp_fsm *fsm = argument;
    struct chap_context *chap = fsm->context;
    if (fsm->retries > 0) {
        chap->message = network_chap_timeout_message;
        fsm->retries--;
    } else {
        chap->message = network_chap_retry_exceeded_message;
        link_reset_peer_streams(fsm);
        fsm->fault = PPP_FAULT_FAILED;
    }
}

short network_pp_dochap_user(char *login, char *secret, void *argument)
{
    struct ppp_fsm *fsm = argument;
    struct chap_context *chap = fsm->context;
    char *login_copy;
    char *secret_copy;
    if (strlen(login) >= sizeof(network_chap_user_name)) {
        login[sizeof(network_chap_user_name) - 1] = '\0';
    }
    if (strlen(secret) >= sizeof(network_chap_secret)) {
        secret[sizeof(network_chap_secret) - 1] = '\0';
    }
    login_copy = network_chap_user_name;
    _builtin_strcpy(login_copy, login);
    secret_copy = network_chap_secret;
    _builtin_strcpy(secret_copy, secret);
    chap->login = login_copy;
    chap->secret = secret_copy;
    return 0;
}

void network_pp_chap_proc(struct ppp_fsm *fsm, struct ppp_buffer *packet)
{
    struct ppp_control_header header;
    if (stream_packet_decode_four_byte(&header, &packet) == -1) {
        return;
    }
    header.length -= 4;
    net_buffer_trim_length(&packet, header.length);
    switch (header.code) {
    case CHAP_CHALLENGE:
        network_chap_respond(fsm, &header, packet);
        break;
    case CHAP_RESPONSE:
        if (network_chap_verify(fsm, &header, packet) == 0) {
            link_clear_session_flags(fsm, PPP_AUTH_REMOTE);
        }
        break;
    case CHAP_SUCCESS:
        retry_timer_disarm(&fsm->timer);
        link_clear_session_flags(fsm, PPP_AUTH_LOCAL);
        break;
    case CHAP_FAILURE:
        retry_timer_disarm(&fsm->timer);
        link_reset_peer_streams(fsm);
        fsm->fault = 1;
        break;
    }
}

void network_pp_chap_init(struct ppp_session *session)
{
    struct ppp_fsm *fsm = &session->fsm[PPP_CHAP];
    struct ppp_timer *timer;
    if (fsm->context != ((void *)0)) {
        return;
    }
    fsm->session = session;
    fsm->protocol = &ppp_chap_protocol;
    fsm->context = &network_chap_context;
    fsm->max_requests = fsm->protocol->max_requests;
    fsm->max_naks = fsm->protocol->max_naks;
    fsm->max_terminate = fsm->protocol->max_terminate;
    fsm->state = PPP_CLOSED;
    fsm->retries = fsm->max_requests;
    fsm->nak_retries = fsm->max_naks;
    timer = &fsm->timer;
    timer->callback = network_chap_timeout;
    timer->argument = fsm;
    network_pp_set_timer(timer, fsm->protocol->timeout);
}

short network_pp_chap_local(struct ppp_session *session)
{
    struct ppp_fsm *fsm = &session->fsm[PPP_CHAP];
    fsm->state = PPP_LISTEN;
    fsm->flags |= PPP_AUTH_LOCAL;
    session->flags |= PPP_AUTH_LOCAL;
    fsm->retries = fsm->max_requests;
    return 0;
}

short network_pp_chap_remote(struct ppp_session *session)
{
    struct ppp_fsm *fsm = &session->fsm[PPP_CHAP];
    fsm->state = PPP_REQUEST_SENT;
    fsm->flags |= PPP_AUTH_REMOTE;
    session->flags |= PPP_AUTH_REMOTE;
    return 0;
}

short network_pp_chap_monitor(struct ppp_fsm *fsm)
{
    struct ppp_session *session = fsm->session;
    fsm->fault = PPP_FAULT_NONE;
    while (fsm->state != PPP_OPENED) {
        if (network_ppp_is_abort() || fsm->fault != PPP_FAULT_NONE ||
            session->phase == PPP_TERMINATING) {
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
