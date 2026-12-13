/* @unit 0c192f54-0c193b80 @data 0c20a6c8-0c20a7d8 @fill 00 */
extern int _slow_strcmp1(const char *, const char *);
typedef struct AvepppSerialParam {
    short speed, stop, parity, databit, flow;
    long reserved_1, reserved_2;
} AvepppSerialParam;
typedef struct AvepppTelephoneParam {
    short dialtype, outside_line, timeout, dial_retry, dial_interval;
    char *outside_number;
    long reserved_1, reserved_2;
} AvepppTelephoneParam;
typedef struct AvepppConnectionParam {
    unsigned long his_ip, my_ip;
    short recognize, mru;
    long magic_number;
    short acfcomp, protocomp, vjcomp;
    long reserved_1, reserved_2;
} AvepppConnectionParam;
typedef struct AvepppOpenParam {
    AvepppSerialParam *serial;
    AvepppTelephoneParam *telephone;
    AvepppConnectionParam *pppconection;
    char *login_script1, *login_script2, *telephone_number, *login, *password,
        *signup;
    long reserved_1, reserved_2;
} AvepppOpenParam;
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
enum {
    AvepppErrorNon,
    AvepppErrorModem,
    AvepppErrorBusy,
    AvepppErrorNoDialTone,
    AvepppErrorScript,
    AvepppErrorLcp,
    AvepppErrorAuth,
    AvepppErrorIpcp,
    AvepppErrorTcp
};
typedef struct AvepppStatus {
    unsigned long his_ip, my_ip;
    short phase;
    long baud_rate;
    short port_inuse, last_error;
} AvepppStatus;
short AvepppInitialize2(char *tx, char *rx, int tx_size, int rx_size);
short AvepppInitialize(void);
void AvepppSetDisconnectScript(char *script);
void AvepppTerminate(void);
short AvepppOpen(const AvepppOpenParam *param);
short AvepppClose(short handle);
short AvepppGetStatus(AvepppStatus *status);
void AvepppSetDns(long myip, long hisip, long mydns1, long mydns2, long hisdns1,
                  long hisdns2);
void AvepppGetDns(long *myip, long *hisip, long *mydns1, long *mydns2,
                  long *hisdns1, long *hisdns2);
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef int Int;
typedef float Float;
typedef Sint32 Bool;
typedef unsigned long size_t;
void *memcpy(void *s1, const void *s2, size_t n);
int memcmp(const void *s1, const void *s2, size_t n);
void *memset(void *s, int c, size_t n);
char *strcpy(char *s1, const char *s2);
char *strncpy(char *s1, const char *s2, size_t n);
int strncmp(const char *s1, const char *s2, size_t n);
char *strcat(char *s1, const char *s2);
char *strncat(char *s1, const char *s2, size_t n);
char *strchr(const char *s, int c);
char *strpbrk(const char *string, const char *set);
size_t strlen(const char *s);
void *memmove(void *s1, const void *s2, size_t n);
int strcmp(const char *s1, const char *s2);
typedef void *(*pd_receiver)(void *driver, Sint32 status, Sint32 length,
                             void *buffer);
struct pd_info {
    Sint32 version;
    Uint8 if_class, if_type, if_number;
    char *name;
    Uint8 functionality;
};
struct ppp_buffer;
enum {
    PD_BAD_HANDLE = -1,
    PD_NO_CLASS = -2,
    PD_NO_TYPE = -3,
    PD_NO_NUMBER = -4,
    PD_BAD_MODE = -8,
    PD_NO_SPACE = -9,
    PD_TYPE_IN_USE = -10,
    PD_BAD_COMMAND = -11,
    PD_CANNOT_RESET = -15
};
enum {
    PD_TYPE_BYTES = 8,
    PD_HANDLES = 8,
    PD_MAX_FRAME = 1514,
    PD_MIN_SEND = 60,
    PD_MIN_RECEIVE = 64,
    PD_CLASS_ETHERNET = 1,
    PD_DRIVER_TYPE = 51,
    PD_ANY_TYPE = -1,
    PD_INTERFACES = 2,
    PD_RECEIVE_OFF = 1,
    PD_RECEIVE_ALL = 6
};
struct pd_parameters {
    Uint8 version_major, version_minor, record_length, address_length;
    Uint16 mtu, multicast_bytes, receive_buffers, send_buffers, interrupt;
};
struct pd_statistics {
    Sint32 packets_in, packets_out, bytes_in, bytes_out;
    Sint32 errors_in, errors_out, dropped;
};
Sint32 DPD_driver_info(Sint32 interface, struct pd_info *info);
Sint32 DPD_access_type(Sint32 if_class, Sint32 if_type, Sint32 if_number,
                       const char *type, Uint32 type_length,
                       pd_receiver receive);
Sint32 DPD_release_type(Sint32 handle);
Sint32 DPD_send_pkt(const void *frame, Uint32 length);
Sint32 DPD_terminate(Sint32 mode);
Sint32 DPD_get_address(Sint32 handle, Uint8 *address, Sint32 *length);
Sint32 DPD_reset_interface(Sint32 handle);
Sint32 Pd_get_parameter(struct pd_parameters *parameters);
Sint32 DPD_as_send_pkt(void);
Sint32 DPD_set_rcv_mode(Sint32 handle, Sint32 mode);
Sint32 DPD_get_rcv_mode(Sint32 handle, Sint32 *mode);
Sint32 DPD_get_statistics(struct pd_statistics *output);
short modem_link_read_buffer(char *bytes, short length);
short modem_link_read_bytes(char *bytes, short length);
short modem_link_get_received_count(Uint16 *count);
short PP_ip_route(struct ppp_buffer *packet, int port);
struct ppp_buffer {
    Uint8 *data;
    Uint16 length;
    Uint16 reserved;
};
struct ppp_buffer *PP_alloc_mbuf_work(Uint16 index);
short PP_len_p(const struct ppp_buffer *packet);
void PP_trim_mbuf(struct ppp_buffer **cursor, short length);
short PP_pullup(struct ppp_buffer **cursor, Uint8 *destination, Uint16 length);
struct ppp_buffer *PP_pushdown(struct ppp_buffer *packet, short length);
struct ppp_buffer *PP_qdata(const Uint8 *source, Uint16 length);
Uint16 PP_dqdata(const struct ppp_buffer *packet, Uint8 *destination,
                 Uint16 length);
Uint8 *PP_put16(Uint8 *destination, Uint16 value);
Uint8 *PP_put32(Uint8 *destination, Uint32 value);
Uint16 PP_get16(const Uint8 *source);
Uint32 PP_get32(const Uint8 *source);
struct ppp_timer {
    struct ppp_timer *next;
    Uint32 interval, timeout, started;
    void (*callback)(void *);
    void *argument;
    Uint8 state;
};
extern int PP_TaskCount, PP_TaskTerminateReq;
extern int PPP_OpenRequest, access_ppp_abort_requested, PPP_Executing;
void PP_OS_Initialize(void);
void PP_OS_Terminate(void);
void handshake_store_slot(void);
void handshake_jump_slot(void);
void handshake_jump_step(void);
void PP_OS_WaitMs(int milliseconds);
long PP_OS_GetTime(void);
void PP_OS_IoWaitSub(void);
void PP_ComTerminate(void);
int PP_main(int argc, char **argv);
int ppp_restart(void);
short ppp_init(int port);
int ppp_recv(void);
int ppp_open_sub(void);
short ppp_close_sub(void);
void PP_start_timer(struct ppp_timer *timer);
void PP_stop_timer(struct ppp_timer *timer);
void PP_set_timer(struct ppp_timer *timer, Uint32 interval);
void PP_timerproc(void);
short PP_TimerDriverInitialize(void);
void PP_start_arp_timer(void);
void PP_stop_arp_timer(void);
long network_pp_get_time_low(void);
long PP_Clock(void);
long PP_secclock(void);
void _PP_srandom(void);
short _PP_random(void);
int network_pp_strnicmp(const unsigned char *left, const unsigned char *right,
                short count);
void _PP_delay(unsigned short milliseconds);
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
struct ppp_buffer *PP_htoncnf(const struct ppp_control_header *header,
                              struct ppp_buffer *packet);
short PP_ntohcnf(struct ppp_control_header *header, struct ppp_buffer **packet);
short PP_ntohopt(struct ppp_option_header *option, struct ppp_buffer **packet);
void PP_fsm_no_action(struct ppp_fsm *fsm);
short PP_fsm_no_check(struct ppp_fsm *fsm, struct ppp_control_header *header,
                      struct ppp_buffer *packet);
void PP_fsm_timer(struct ppp_fsm *fsm);
short PP_fsm_send(struct ppp_fsm *fsm, Uint8 code, Uint8 id,
                  struct ppp_buffer *data);
short PP_fsm_sendreq(struct ppp_fsm *fsm);
void PP_fsm_reset(struct ppp_fsm *fsm);
void PP_fsm_proc(struct ppp_fsm *fsm, struct ppp_buffer *packet);
void PP_fsm_start(struct ppp_fsm *fsm);
void PP_fsm_down(struct ppp_fsm *fsm);
void PP_fsm_close(struct ppp_fsm *fsm);
void PP_fsm_init(struct ppp_fsm *fsm);
void PP_fsm_free(struct ppp_fsm *fsm);
short PP_doppp_close(struct ppp_fsm *fsm);
short PP_doppp_active(struct ppp_fsm *fsm);
short ppp_output(void *interface, void *destination, Uint16 protocol,
                 struct ppp_buffer *packet);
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
struct ppp_compression;
struct ppp_ipcp {
    struct ipcp_side local, remote;
    struct ppp_compression *compression;
};
extern struct ppp_ipcp cont_ipcp_s;
struct ppp_driver_statistics {
    Uint8 local_ip[4], peer_ip[4], local_dns1[4], local_dns2[4], peer_dns1[4],
        peer_dns2[4];
    Sint32 octets_sent, packets_sent, control_sent[PPP_PROTOCOLS];
    Sint32 send_status;
    Sint16 receive_status;
    Sint32 octets_received, packets_received;
    Uint16 control_received[PPP_PROTOCOLS];
    Uint16 unknown, discarded, overflow, receive_errors,
        receive_allocation_errors;
};
struct ppp_statistics {
    Uint8 local_ip[4], peer_ip[4], local_dns1[4], local_dns2[4], peer_dns1[4],
        peer_dns2[4];
    Sint32 octets_sent, packets_sent;
    Uint16 control_sent[PPP_PROTOCOLS];
    Sint16 send_status, receive_status;
    Sint32 octets_received, packets_received;
    Uint16 control_received[PPP_PROTOCOLS];
    Uint16 unknown, discarded, overflow, receive_errors,
        receive_allocation_errors;
};
void ppp_ready(struct ppp_session *session);
short ppp_iostatus(short status);
short ppp_send(struct ppp_buffer *packet);
short ppp_driver_get_net_status(struct ppp_driver_statistics *status);
extern struct ppp_session PP_ppp_str;
short PP_pkd_ppp_up(short flags, short port, short parity, short stop,
                    short speed, short data_bits);
short PP_pkd_lcp_open(struct ppp_connection *configuration);
short PP_pkd_pap_open(char *login, char *password);
short PP_pkd_chap_open(char *login, char *password);
short PP_pkd_ipcp_standby(short vj_compression, long local_ip, long peer_ip,
                          long local_dns1, long local_dns2, long peer_dns1,
                          long peer_dns2);
short PP_pkd_ipcp_open(void);
short PP_pkd_ppp_close(void);
void PP_ComClose(void);
Uint16 PP_ComLineSence(void);
int ppp_is_abort(void);
enum { SCRIPT_DIAL, SCRIPT_SEND, SCRIPT_WAIT, SCRIPT_DELAY, SCRIPT_COMMANDS };
enum { COMMAND_SPELLINGS = 2 };
enum {
    MACRO_TELEPHONE_NUMBER,
    MACRO_LOGIN,
    MACRO_PASSWORD,
    MACRO_SIGNUP,
    MACRO_PERCENT,
    MACROS
};
enum { STRING_ARG, NUMBER_ARG };
enum { MAX_ARGUMENTS = 4, SCRIPT_BYTES = 128 };
enum { CONNECT_WINDOW_BYTES = 64, MS_PER_SECOND = 1000 };
struct command_arguments {
    int count;
    int kind[MAX_ARGUMENTS];
};
static const struct command_arguments argument_types[] = {
    {1, {STRING_ARG}},
    {1, {STRING_ARG}},
    {2, {STRING_ARG, NUMBER_ARG}},
    {1, {NUMBER_ARG}}};
extern const char *ppp_script_substitutions[MACROS + 1];
extern unsigned long ppp_script_timeout_start, ppp_script_timeout_ms;
extern void *ppp_script_arguments[MAX_ARGUMENTS];
extern char ppp_script_strings[MAX_ARGUMENTS][SCRIPT_BYTES];
extern short ppp_script_numbers[MAX_ARGUMENTS];
struct ppp_statistics;
extern struct ppp_statistics network_ppp_info;
extern long ppp_script_connect_speed;
short network_ppp_run_script(const Uint8 *script, AvepppOpenParam *parameters);
void network_ppp_copy_statistics(void);
extern const char *ppp_script_command_names[(COMMAND_SPELLINGS * SCRIPT_COMMANDS) + 1];
extern const char *ppp_script_macro_names[MACROS + 1];
short modem_read_bytes_timeout(Uint8 *bytes, short length);
void modem_drain_received_bytes(void);
short script_copy_line(const Uint8 *source, Uint8 *line, const Uint8 **next);
short script_parse_token(const Uint8 *source, Uint8 *word, const Uint8 **next);
short script_count_leading_spaces(const Uint8 *source);
short script_command_number(const Uint8 *name);
void script_parse_argument(int command, int argument, const Uint8 *text,
                           int *string_count, int *number_count);
short script_dial_command();
short script_send_command(void);
short script_wait_command(const AvepppTelephoneParam *telephone);
short script_delay_command(const AvepppTelephoneParam *telephone);
short script_wait_for_string(const Uint8 *text, short length, short timeout);
short script_wait_for_connect(short timeout);
extern void access_debug_trace_noop(int category, const char *format, ...);
short network_ppp_run_script(const Uint8 *script, AvepppOpenParam *parameters)
{
    Uint8 line[SCRIPT_BYTES];
    Uint8 word[SCRIPT_BYTES];
    const Uint8 *line_at;
    const Uint8 *word_at;
    int string_count;
    int number_count;
    int argument;
    int command;
    short result;
    AvepppOpenParam *options = parameters;
    if (0U) {
        word_at = (const Uint8 *)"DEBUG: %s(%d)\n\0";
    }
    access_debug_trace_noop(1, "DEBUG: %s(%d)\n\0", "pppcon\\pppcon.c", 121);
    ppp_script_substitutions[MACRO_TELEPHONE_NUMBER] = options->telephone_number;
    ppp_script_substitutions[MACRO_LOGIN] = options->login;
    ppp_script_substitutions[MACRO_PASSWORD] = options->password;
    ppp_script_substitutions[MACRO_SIGNUP] = options->signup;
    ppp_script_substitutions[MACRO_PERCENT] = "%\0\0";
    access_debug_trace_noop(1, "DEBUG: %s(%d)\n\0", "pppcon\\pppcon.c", 132);
    modem_drain_received_bytes();
    access_debug_trace_noop(1, "DEBUG: %s(%d)\n\0", "pppcon\\pppcon.c", 135);
    line_at = script;
    for (;;) {
        ppp_script_arguments[0] = ppp_script_arguments[1] = ppp_script_arguments[2] = ppp_script_arguments[3] = ((void *)0);
        if (!script_copy_line(line_at, line, &line_at)) {
            break;
        }
        word_at = line;
        if (!script_parse_token(line, word, &word_at)) {
            continue;
        }
        if ((command = script_command_number(word)) == -1) {
            modem_drain_received_bytes();
            return AvepppErrorScript;
        }
        string_count = 0;
        number_count = 0;
        for (argument = 0; argument < argument_types[command].count;
             argument++) {
            if (!script_parse_token(word_at, word, &word_at)) {
                break;
            }
            script_parse_argument(command, argument, word, &string_count,
                           &number_count);
        }
        switch (command) {
        case SCRIPT_DIAL:
            result = script_dial_command(options->telephone);
            break;
        case SCRIPT_SEND:
            result = script_send_command();
            break;
        case SCRIPT_WAIT:
            result = script_wait_command(options->telephone);
            break;
        case SCRIPT_DELAY:
            result = script_delay_command(options->telephone);
            break;
        default:
            result = AvepppErrorScript;
            break;
        }
        if (result) {
            modem_drain_received_bytes();
            return result;
        }
    }
    access_debug_trace_noop(1, "DEBUG: %s(%d)\n\0", "pppcon\\pppcon.c", 183);
    modem_drain_received_bytes();
    access_debug_trace_noop(1, "DEBUG: %s(%d)\n\0", "pppcon\\pppcon.c", 186);
    return 0;
}
short modem_read_bytes_timeout(Uint8 *bytes, short length)
{
    Uint16 available;
    char byte[1];
    int i = 0;
    while (i < length) {
        modem_link_get_received_count(&available);
        if (available && !modem_link_read_bytes(byte, 1)) {
            bytes[i++] = *byte;
            continue;
        }
        if (access_ppp_abort_requested || !ppp_script_timeout_ms ||
            network_pp_get_time_low() - ppp_script_timeout_start > ppp_script_timeout_ms) {
            ppp_script_timeout_ms = 0;
            return -1;
        }
        handshake_jump_slot();
        handshake_jump_step();
        handshake_store_slot();
    }
    return 0;
}
void modem_drain_received_bytes(void)
{
    Uint16 count;
    char byte[1];
    do {
        if (modem_link_get_received_count(&count) || !count) {
            break;
        }
    } while (!modem_link_read_bytes(byte, 1));
}
short script_copy_line(const Uint8 *source, Uint8 *line, const Uint8 **next)
{
    int c;
    if (!*source) {
        return 0;
    }
    while ((c = *source++) != 0) {
        if (c == '\n') {
            source++;
            break;
        }
        *line++ = c;
    }
    source--;
    *line = 0;
    *next = source;
    return 1;
}
short script_parse_token(const Uint8 *source, Uint8 *word, const Uint8 **next)
{
    int c;
    int escaped;
    int digits;
    int value;
    source += script_count_leading_spaces(source);
    if (!*source) {
        return 0;
    }
    if (*source == '"') {
        escaped = 0;
        digits = 0;
        value = 0;
        source++;
        while ((c = *source++) != 0 && c != '\n') {
            if (digits) {
                if (c >= '0' && c <= '9') {
                    value = (value * 16) + c - '0';
                    if (!--digits) {
                        *word++ = c;
                    }
                    continue;
                }
                if (c >= 'a' && c <= 'f') {
                    value = (value * 16) + c - ('0' - 10);
                    if (!--digits) {
                        *word++ = c;
                    }
                    continue;
                } else {
                    digits = 0;
                    continue;
                }
            } else if (escaped) {
                if (c == 'r') {
                    c = '\r';
                    *word++ = c;
                } else if (c == 'n') {
                    c = '\n';
                    *word++ = c;
                } else if (c == '\\') {
                    c = '\\';
                    *word++ = c;
                } else if (c == '"') {
                    c = '"';
                    *word++ = c;
                } else if (c == 'x') {
                    digits = 2;
                    value = 0;
                }
                escaped = 0;
                continue;
            } else if (c == '\\') {
                escaped = 1;
                continue;
            } else if (c == '"') {
                source++;
                break;
            }
            *word++ = c;
        }
    } else {
        while ((c = *source++) != 0 && c != '\n') {
            if (c == ' ' || c == ',' || c == '"') {
                break;
            }
            *word++ = c;
        }
    }
    source--;
    *word = 0;
    source += script_count_leading_spaces(source);
    if (*source == ',') {
        source++;
    }
    *next = source;
    return 1;
}
short script_count_leading_spaces(const Uint8 *source)
{
    int count = 0;
    while (*source++ == ' ') {
        count++;
    }
    return count;
}
short script_command_number(const Uint8 *name)
{
    int i = 0;
    while (ppp_script_command_names[i]) {
        if (!_builtin_strcmp((const char *)name, ppp_script_command_names[i])) {
            break;
        }
        i++;
    }
    if (!ppp_script_command_names[i]) {
        return -1;
    }
    return i / COMMAND_SPELLINGS;
}
void script_parse_argument(int command, int argument, const Uint8 *text,
                           int *string_count, int *number_count)
{
    int i;
    int value;
    int index;
    short *slot;
    if (argument_types[command].kind[argument] == STRING_ARG) {
        index = *string_count;
        _builtin_strcpy(ppp_script_strings[index], (const char *)text);
        ppp_script_arguments[argument] = ppp_script_strings[index];
        index++;
        *string_count = index;
    }
    if (argument_types[command].kind[argument] == NUMBER_ARG) {
        index = *number_count;
        for (i = 0, value = 0; text[i]; i++) {
            value *= 10;
            value += text[i] - '0';
        }
        slot = &ppp_script_numbers[index++];
        *slot = value;
        ppp_script_arguments[argument] = slot;
        *number_count = index;
    }
}
short script_dial_command(telephone, unused_r5, unused_r6)
const AvepppTelephoneParam *telephone;
int unused_r5;
int unused_r6;
{
    char text[32];
    int length;
    int i;
    int match;
    text[0] = 0;
    if (telephone->dialtype == 0) {
        _builtin_strcpy(text, "ATDT\0\0\0");
    } else {
        _builtin_strcpy(text, "ATDP\0\0\0");
    }
    if (telephone->outside_line) {
        strcat(text, telephone->outside_number);
    }
    length = strlen(text);
    i = 0;
    while (((char *)ppp_script_arguments[0])[i]) {
        for ((match) = 0; ppp_script_macro_names[match]; (match)++) { if (!strncmp(ppp_script_macro_names[match], (char *)ppp_script_arguments[0] + (i), strlen(ppp_script_macro_names[match]))) { break; } } if (!ppp_script_macro_names[match]) { (text)[length] = ((char *)ppp_script_arguments[0])[i]; (length)++; (i)++; } else { strcat((text) + (length), ppp_script_substitutions[match]); (length) += strlen(ppp_script_substitutions[match]); (i) += strlen(ppp_script_macro_names[match]); }
    }
    if (length > 0 && text[length - 1] != '\r') {
        text[length++] = '\r';
    }
    text[length] = 0;
    modem_drain_received_bytes();
    if (modem_link_read_buffer(text, strlen(text))) {
        return AvepppErrorScript;
    }
    return script_wait_for_connect(telephone->timeout);
}
short script_send_command(void)
{
    char text[SCRIPT_BYTES];
    int length;
    int i;
    int match;
    text[0] = 0;
    i = length = 0;
    while (((char *)ppp_script_arguments[0])[i]) {
        for ((match) = 0; ppp_script_macro_names[match]; (match)++) { if (!strncmp(ppp_script_macro_names[match], (char *)ppp_script_arguments[0] + (i), strlen(ppp_script_macro_names[match]))) { break; } } if (!ppp_script_macro_names[match]) { (text)[length] = ((char *)ppp_script_arguments[0])[i]; (length)++; (i)++; } else { strcat((text) + (length), ppp_script_substitutions[match]); (length) += strlen(ppp_script_substitutions[match]); (i) += strlen(ppp_script_macro_names[match]); }
    }
    text[length] = 0;
    modem_drain_received_bytes();
    if (modem_link_read_buffer(text, strlen(text))) {
        return AvepppErrorScript;
    }
    return 0;
}
short script_wait_command(const AvepppTelephoneParam *telephone)
{
    char text[SCRIPT_BYTES];
    int length;
    short timeout;
    short *argument;
    int i;
    int match;
    text[0] = 0;
    length = 0;
    i = 0;
    while (((char *)ppp_script_arguments[0])[i]) {
        for ((match) = 0; ppp_script_macro_names[match]; (match)++) { if (!strncmp(ppp_script_macro_names[match], (char *)ppp_script_arguments[0] + (i), strlen(ppp_script_macro_names[match]))) { break; } } if (!ppp_script_macro_names[match]) { (text)[length] = ((char *)ppp_script_arguments[0])[i]; (length)++; (i)++; } else { strcat((text) + (length), ppp_script_substitutions[match]); (length) += strlen(ppp_script_substitutions[match]); (i) += strlen(ppp_script_macro_names[match]); }
    }
    text[length] = 0;
    if (!ppp_script_arguments[1]) {
        timeout = telephone->timeout;
    } else {
        argument = ppp_script_arguments[1];
        timeout = *argument;
    }
    if (script_wait_for_string((Uint8 *)text, strlen(text), timeout)) {
        return AvepppErrorScript;
    }
    return 0;
}
short script_delay_command(const AvepppTelephoneParam *telephone)
{
    unsigned long started;
    unsigned long duration;
    short result;
    started = network_pp_get_time_low();
    result = 0;
    if (!ppp_script_arguments[0]) {
        duration = telephone->timeout * MS_PER_SECOND;
    } else {
        duration = *(short *)ppp_script_arguments[0] * MS_PER_SECOND;
    }
    for (;;) {
        if (access_ppp_abort_requested) {
            result = AvepppErrorScript;
            break;
        }
        if (network_pp_get_time_low() - started > duration) {
            break;
        }
        handshake_jump_slot();
        handshake_jump_step();
        handshake_store_slot();
    }
    return result;
}
short script_wait_for_string(const Uint8 *text, short length, short timeout)
{
    Uint8 window[SCRIPT_BYTES];
    ppp_script_timeout_start = network_pp_get_time_low();
    ppp_script_timeout_ms = timeout * MS_PER_SECOND;
    if ((unsigned long)length > sizeof(window)) {
        length = sizeof(window);
    }
    if (modem_read_bytes_timeout(window, length)) {
        return -1;
    }
    while ((short)network_pp_strnicmp(window, text, length)) {
        memmove(window, window + 1, length - 1);
        if (modem_read_bytes_timeout(window + length - 1, 1)) {
            return -1;
        }
    }
    return 0;
}
short script_wait_for_connect(short timeout)
{
    Uint8 window[CONNECT_WINDOW_BYTES];
    Uint8 *position;
    int i;
    int c;
    ppp_script_timeout_start = network_pp_get_time_low();
    ppp_script_timeout_ms = timeout * MS_PER_SECOND;
    memset(window, 0, sizeof(window));
    for (;;) {
        memmove(window, window + 1, sizeof(window) - 1);
        if (modem_read_bytes_timeout(window + (sizeof(window) - 1), 1)) {
            return AvepppErrorScript;
        }
        if ((!(short)network_pp_strnicmp((window) + (sizeof(window) - 7), (const Uint8 *)("CONNECT"), 7))) {
            break;
        }
        if ((!(short)network_pp_strnicmp((window) + (sizeof(window) - 4), (const Uint8 *)("BUSY\0\0\0"), 4))) {
            return AvepppErrorBusy;
        }
        if ((!(short)network_pp_strnicmp((window) + (sizeof(window) - 5), (const Uint8 *)("ERROR\0\0"), 5))) {
            return AvepppErrorBusy;
        }
        if ((!(short)network_pp_strnicmp((window) + (sizeof(window) - 7), (const Uint8 *)("DELAYED"), 7))) {
            return AvepppErrorBusy;
        }
        if ((!(short)network_pp_strnicmp((window) + (sizeof(window) - 10), (const Uint8 *)("NO CARRIER\0"), 10))) {
            return AvepppErrorNoDialTone;
        }
        if ((!(short)network_pp_strnicmp((window) + (sizeof(window) - 11), (const Uint8 *)("NO DIALTONE"), 11))) {
            return AvepppErrorNoDialTone;
        }
    }
    ppp_script_connect_speed = 0;
    for (i = 0; (unsigned int)i < sizeof(window) - 1; i++) {
        if (modem_read_bytes_timeout(window + i, 1)) {
            return AvepppErrorScript;
        }
        if (window[i] == '\r') {
            break;
        }
    }
    window[i] = 0;
    position = window + script_count_leading_spaces(window);
    for (;;) {
        c = *position++;
        if (c < '0' || c > '9') {
            break;
        }
        ppp_script_connect_speed = (ppp_script_connect_speed * 10) + c - '0';
    }
    return 0;
}
void network_ppp_copy_statistics(void)
{
    struct ppp_driver_statistics driver;
    short i;
    short status;
    status = ppp_driver_get_net_status(&driver);
    if (status) {
        return;
    }
    for (i = 0; i < (short)sizeof(network_ppp_info.local_ip); i++) {
        network_ppp_info.local_ip[i] = driver.local_ip[i];
        network_ppp_info.peer_ip[i] = driver.peer_ip[i];
        network_ppp_info.local_dns1[i] = driver.local_dns1[i];
        network_ppp_info.local_dns2[i] = driver.local_dns2[i];
        network_ppp_info.peer_dns1[i] = driver.peer_dns1[i];
        network_ppp_info.peer_dns2[i] = driver.peer_dns2[i];
    }
    network_ppp_info.octets_sent = driver.octets_sent;
    network_ppp_info.packets_sent = driver.packets_sent;
    for (i = 0; i < (short)PPP_PROTOCOLS; i++) {
        network_ppp_info.control_sent[i] = driver.control_sent[i];
        network_ppp_info.control_received[i] = driver.control_received[i];
    }
    network_ppp_info.send_status = driver.send_status;
    network_ppp_info.receive_status = driver.receive_status;
    network_ppp_info.octets_received = driver.octets_received;
    network_ppp_info.packets_received = driver.packets_received;
    network_ppp_info.unknown = driver.unknown;
    network_ppp_info.discarded = driver.discarded;
    network_ppp_info.overflow = driver.overflow;
    network_ppp_info.receive_errors = driver.receive_errors;
    network_ppp_info.receive_allocation_errors = driver.receive_allocation_errors;
}
const char ppp_script_command_text[][8] = {"DIAL", "dial", "SEND", "send", "WAIT", "wait", "DELAY", "delay"};
const char ppp_script_macro_text[][4] = {"%t", "%u", "%p", "%i", "%%"};
