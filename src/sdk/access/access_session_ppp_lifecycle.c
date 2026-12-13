/* @unit 0c1842e8-0c184b4c @fill 00 */
typedef struct {
    short speed, stop, parity, pad06;
    int pad08[3];
} SerialParam;
typedef struct {
    int pad00;
    short timeout, pad06;
    int pad08;
    char *outside_number;
    int pad10[2];
} TelephoneParam;
typedef struct {
    int pad00[2];
    short recognize, mru;
    int magic_number;
    short acfcomp, protocomp, vjcomp, pad16;
    int pad18[2];
} ConnectionParam;
typedef struct {
    SerialParam *serial;
    TelephoneParam *telephone;
    ConnectionParam *pppconection;
    char *login_script1, *login_script2, *telephone_number, *login, *password;
} OpenParam;

extern const char ppp_api_debug_format[];
extern char ppp_api_source_file[];
extern SerialParam ppp_api_saved_serial;
extern TelephoneParam ppp_api_saved_telephone;
extern char ppp_api_saved_outside_number[64];
extern ConnectionParam ppp_api_saved_link;
extern char ppp_api_connect_script[512], ppp_api_login_script[1024];
extern char ppp_api_telephone_number[64], ppp_api_user_name[64], ppp_api_password[64];
extern OpenParam ppp_api_open_params;
extern int access_ppp_session_state, access_ppp_connect_pending, access_ppp_connect_start_time;
extern union { int word; short low; } access_ppp_open_requested;
extern union { int word; short low; } access_ppp_open_result;
extern void access_debug_trace_noop(int, const char *, ...);
extern void handshake_store_slot(void), handshake_jump_slot(void);
extern int network_pp_get_time_low(void);
extern char *_builtin_strcpy(char *, const char *);

typedef struct {
    char pad0[8];
    int word08, word0c;
    char pad10[8];
    int word18, word1c;
    char pad20[68];
    int word64, word68;
} ConfigRecord;
typedef struct {
    int a, b;
    short mode, pad;
    int value;
    short request, status;
} ConfigSummary;
typedef struct {
    int a, b;
    short c, d, e, pad;
    int f, g;
    short h, i, j, k, l, m;
} ConfigSnapshot;

extern char network_ppp_session[];
extern int ppp_script_connect_speed;
extern char access_ppp_login_script3[];
extern int access_ppp_abort_requested;
extern int access_ppp_modem_link_open, access_ppp_ip_configured;
extern int access_ppp_param_my_ip, access_ppp_param_his_ip, access_ppp_param_my_dns1;
extern int access_ppp_param_my_dns2, access_ppp_param_his_dns1, access_ppp_param_his_dns2;
extern void request_value_after_zero(int), request_zero_clear(int, int);
extern void ppp_driver_shutdown(void), modem_link_flush_pending(void);
extern unsigned int strlen(const char *);

typedef struct {
    int character_map;
    short address_compression;
    unsigned short authentication;
    int magic_number;
    short mru, protocol_compression;
    char *login, *password;
} Connection;
typedef struct {
    unsigned char local_ip[4], peer_ip[4];
} PppInfo;
extern PppInfo network_ppp_info;
extern unsigned char access_ppp_peer_ip[4];
extern short ppp_packet_driver_init(int, int, short, short, short, short);
extern void handshake_skip_nonnegative(int);
extern void handshake_jump_step(void);
extern unsigned short modem_link_is_connected(void);
extern short ppp_lcp_open_and_negotiate(Connection *);
extern void modem_line_configure(short, int, int, int, int, int, int);
extern short ppp_pap_authenticate(char *, char *);
extern short modem_descriptor_setup(char *, char *);
extern void network_pp_delay(int);
extern short modem_channel_check(void);
extern void network_ppp_copy_statistics(void);
extern short request_pair_then_retry(unsigned int, unsigned int);
extern void request_blank_buffer(void);
extern void request_value_and_ten(int);
extern short network_ppp_run_script(char *, void *);
int access_session_request_abort(void);
int access_session_get_status_summary(ConfigSummary *out);
int access_session_read_config_snapshot(ConfigSnapshot *out);
int network_ppp_request_open(OpenParam *parameters);

int access_session_dispatch_command(int command, OpenParam *parameters, void *result)
{
    int status;
    switch (command) {
    case 0:
        access_debug_trace_noop(1, ppp_api_debug_format, ppp_api_source_file, 64);
        status = network_ppp_request_open(parameters);
        break;
    case 1:
        status = access_session_request_abort();
        break;
    case 2:
        handshake_store_slot();
        status = access_session_get_status_summary(result);
        handshake_jump_slot();
        break;
    case 3:
        handshake_store_slot();
        status = access_session_read_config_snapshot(result);
        handshake_jump_slot();
        break;
    default:
        status = -99;
        break;
    }
    return status;
}

int network_ppp_request_open(OpenParam *parameters)
{
    OpenParam *request;
    access_debug_trace_noop(1, ppp_api_debug_format, ppp_api_source_file, 133);
    handshake_store_slot();
    if (!access_ppp_open_requested.word) {
        access_ppp_open_requested.word = 1;
        access_ppp_open_result.word = 0;
        request = parameters;
        ppp_api_saved_serial = *request->serial;
        ppp_api_saved_telephone = *request->telephone;
        _builtin_strcpy(ppp_api_saved_outside_number, request->telephone->outside_number);
        ppp_api_saved_telephone.outside_number = ppp_api_saved_outside_number;
        ppp_api_saved_link = *request->pppconection;
        _builtin_strcpy(ppp_api_connect_script, request->login_script1);
        _builtin_strcpy(ppp_api_login_script, request->login_script2);
        _builtin_strcpy(ppp_api_telephone_number, request->telephone_number);
        _builtin_strcpy(ppp_api_user_name, request->login);
        _builtin_strcpy(ppp_api_password, request->password);
        ppp_api_open_params.serial = &ppp_api_saved_serial;
        ppp_api_open_params.telephone = &ppp_api_saved_telephone;
        ppp_api_open_params.pppconection = &ppp_api_saved_link;
        ppp_api_open_params.login_script1 = ppp_api_connect_script;
        ppp_api_open_params.login_script2 = ppp_api_login_script;
        ppp_api_open_params.telephone_number = ppp_api_telephone_number;
        ppp_api_open_params.login = ppp_api_user_name;
        ppp_api_open_params.password = ppp_api_password;
        access_ppp_session_state = 1;
        access_ppp_connect_pending = 1;
    }
    access_debug_trace_noop(1, ppp_api_debug_format, ppp_api_source_file, 162);
    handshake_jump_slot();
    return 0;
}

int network_ppp_is_abort(void)
{
    return access_ppp_session_state == 5 || access_ppp_abort_requested ||
           (unsigned int)network_pp_get_time_low() - (unsigned int)access_ppp_connect_start_time >
               (unsigned int)(ppp_api_open_params.telephone->timeout * 1000);
}

int access_session_connect_sequence(void)
{
    Connection connection;
    short result;
    short i;
    int init_result;
    unsigned int timeout;
    unsigned int started;
    unsigned long local_ip;
    unsigned long peer_ip;
    unsigned long mask;
    OpenParam *parameters;
    access_debug_trace_noop(1, ppp_api_debug_format, ppp_api_source_file, 182);
    parameters = &ppp_api_open_params;
    access_ppp_connect_pending = 0;
    access_ppp_ip_configured = 0;
    access_ppp_session_state = 2;
    init_result = ppp_packet_driver_init(0, 0, parameters->serial->parity, parameters->serial->stop,
                                         parameters->serial->speed, 1);
    if (init_result != 0) {
        access_ppp_open_result.word = 1;
        access_ppp_session_state = 8;
        return 0;
    }
    handshake_jump_slot();
    access_debug_trace_noop(1, ppp_api_debug_format, ppp_api_source_file, 206);
    handshake_skip_nonnegative(2000);
    handshake_store_slot();
    access_debug_trace_noop(1, ppp_api_debug_format, ppp_api_source_file, 210);
    init_result = network_ppp_run_script(parameters->login_script1, parameters);
    if (init_result != 0) {
        access_ppp_open_result.word = 1;
        access_ppp_session_state = 8;
        return 0;
    }
    access_debug_trace_noop(1, ppp_api_debug_format, ppp_api_source_file, 218);
    result = network_ppp_run_script(parameters->login_script2, parameters);
    if (result != 0) {
        access_ppp_open_result.word = result;
        access_ppp_session_state = 8;
        return 0;
    }
    access_debug_trace_noop(1, ppp_api_debug_format, ppp_api_source_file, 227);
    timeout = parameters->telephone->timeout * 1000;
    started = network_pp_get_time_low();
    for (;;) {
        if (modem_link_is_connected()) {
            break;
        }
        if (access_ppp_abort_requested ||
            (unsigned int)(network_pp_get_time_low() - started) > timeout) {
            access_ppp_open_result.word = 3;
            access_ppp_session_state = 8;
            return 0;
        }
        handshake_jump_slot();
        handshake_jump_step();
        handshake_store_slot();
    }
    access_debug_trace_noop(1, ppp_api_debug_format, ppp_api_source_file, 249);
    handshake_jump_slot();
    handshake_skip_nonnegative(500);
    handshake_store_slot();
    access_debug_trace_noop(1, ppp_api_debug_format, ppp_api_source_file, 254);
    access_ppp_connect_start_time = network_pp_get_time_low();
    access_ppp_session_state = 3;
    access_debug_trace_noop(1, ppp_api_debug_format, ppp_api_source_file, 260);
    connection.character_map = 0xa0000;
    connection.address_compression = parameters->pppconection->acfcomp;
    connection.authentication = parameters->pppconection->recognize;
    connection.magic_number = parameters->pppconection->magic_number;
    connection.mru = parameters->pppconection->mru;
    connection.protocol_compression = parameters->pppconection->protocomp;
    connection.login = parameters->login;
    connection.password = parameters->password;
    init_result = ppp_lcp_open_and_negotiate(&connection);
    if (init_result != 0) {
        access_ppp_open_result.word = 5;
        access_ppp_session_state = 8;
        return 0;
    }
    modem_line_configure(parameters->pppconection->vjcomp, access_ppp_param_my_ip, access_ppp_param_his_ip,
                         access_ppp_param_my_dns1, access_ppp_param_my_dns2, access_ppp_param_his_dns1, access_ppp_param_his_dns2);
    if ((parameters->pppconection->recognize & 127) == 0) {
        result = ppp_pap_authenticate(parameters->login, parameters->password);
        if (result != 0) {
            access_ppp_open_result.word = 6;
            access_ppp_session_state = 8;
            return 0;
        }
    } else if ((parameters->pppconection->recognize & 127) == 2) {
        result = modem_descriptor_setup(parameters->login, parameters->password);
        if (result != 0) {
            access_ppp_open_result.word = 6;
            access_ppp_session_state = 8;
            return 0;
        }
    } else if ((parameters->pppconection->recognize & 127) == 1) {
    } else if ((parameters->pppconection->recognize & 127) == 4) {
        if (connection.authentication == 128) {
            result = ppp_pap_authenticate(parameters->login, parameters->password);
            if (result != 0) {
                access_ppp_open_result.word = 6;
                access_ppp_session_state = 8;
                return 0;
            }
        } else if (connection.authentication == 130) {
            network_pp_delay(100);
            result = modem_descriptor_setup(parameters->login, parameters->password);
            if (result != 0) {
                access_ppp_open_result.word = 6;
                access_ppp_session_state = 8;
                return 0;
            }
        }
    }
    init_result = modem_channel_check();
    if (init_result != 0) {
        access_ppp_open_result.word = 7;
        access_ppp_session_state = 8;
        return 0;
    }
    network_ppp_copy_statistics();
    local_ip = 0;
    for (i = 3; i >= 0; i--) {
        local_ip <<= 8;
        local_ip |= network_ppp_info.local_ip[i];
    }
    mask = 0xffffff;
    handshake_jump_slot();
    result = request_pair_then_retry(local_ip, mask);
    handshake_store_slot();
    if (result != 0) {
        access_ppp_open_result.word = 8;
        access_ppp_session_state = 8;
        return 0;
    }
    peer_ip = 0;
    for (i = 3; i >= 0; i--) {
        peer_ip <<= 8;
        peer_ip |= network_ppp_info.peer_ip[i];
    }
    (void)peer_ip;
    for (i = 0; i <= 3; i++) {
        access_ppp_peer_ip[i] = network_ppp_info.peer_ip[i];
    }
    handshake_jump_slot();
    request_blank_buffer();
    request_value_and_ten(0);
    handshake_store_slot();
    access_ppp_ip_configured = 1;
    access_ppp_session_state = 4;
    return 0;
}

int access_session_request_abort(void)
{
    handshake_store_slot();
    if (access_ppp_open_requested.word != 0) {
        access_ppp_abort_requested = 1;
        access_ppp_session_state = 6;
    }
    handshake_jump_slot();
    return 0;
}

short access_session_apply_request(void)
{
    unsigned int primary, secondary;
    unsigned char *bytes;
    int i;
    struct { int mask; } request;
    access_ppp_abort_requested = 0;
    access_ppp_session_state = 7;
    bytes = network_ppp_info.local_ip;
    i = (primary = 0, 3);
decode_primary: {
        primary <<= 8;
        primary |= (unsigned char)*(signed char *)((int)(bytes + 4) + i);
        --i;
        if (i < 0)
            goto decode_second_word;
        goto decode_primary;
    }
decode_second_word:
    secondary = 0;
    i = 3;
decode_secondary: {
        secondary = (unsigned int)secondary << 8;
        secondary |= (unsigned char)*(signed char *)((int)bytes + i);
        --i;
        if (i < 0)
            goto submit_request;
        goto decode_secondary;
    }
submit_request:
    request.mask = 0xffffff;
    if (access_ppp_ip_configured != 0) {
        access_ppp_ip_configured = 0;
        handshake_jump_slot();
        request_value_after_zero(primary);
        request_zero_clear(secondary, request.mask);
        handshake_store_slot();
    }
    ppp_driver_shutdown();
    if (strlen(access_ppp_login_script3) != 0)
        network_ppp_run_script(access_ppp_login_script3, &ppp_api_open_params);
    if (access_ppp_modem_link_open != 0) {
        modem_link_flush_pending();
        access_ppp_modem_link_open = 0;
    }
    access_ppp_open_requested.word = 0;
    access_ppp_connect_pending = 0;
    access_ppp_abort_requested = 0;
    access_ppp_session_state = 0;
    return 0;
}

int access_session_get_status_summary(ConfigSummary *out)
{
    struct { char pad[48]; ConfigRecord *record; } *link;
    char *base = network_ppp_session;
    ConfigRecord *record;
    link = (void *)(base + 108);
    record = link->record;
    out->a = record->word0c;
    out->b = record->word08;
    out->mode = base[0] == 0 ? 5 : access_ppp_session_state;
    out->value = ppp_script_connect_speed;
    out->status = access_ppp_open_result.low;
    out->request = access_ppp_open_requested.low;
    return 0;
}

int access_session_read_config_snapshot(ConfigSnapshot *out)
{
    char *s = network_ppp_session;
    if (!out)
        return -1;
    out->a = *(int *)(s + 220);
    out->b = *(int *)(s + 224);
    out->c = *(short *)(s + 232);
    out->d = *(short *)(s + 236);
    out->e = *(short *)(s + 238);
    out->f = *(int *)(s + 240);
    out->g = *(int *)(s + 244);
    out->h = *(short *)(s + 252);
    out->i = *(short *)(s + 256);
    out->j = *(short *)(s + 258);
    out->k = *(short *)(s + 260);
    out->l = *(short *)(s + 262);
    out->m = *(short *)(s + 264);
    return 0;
}

void access_session_set_pending_config(int a, int b, int c, int d, int e, int f)
{
    handshake_store_slot();
    access_ppp_param_my_ip = a;
    access_ppp_param_his_ip = b;
    access_ppp_param_my_dns1 = c;
    access_ppp_param_my_dns2 = d;
    access_ppp_param_his_dns1 = e;
    access_ppp_param_his_dns2 = f;
    handshake_jump_slot();
}

void access_session_read_active_config(int *a, int *b, int *c, int *d, int *e, int *f)
{
    struct { char pad[48]; ConfigRecord *record; } *link;
    char *base = network_ppp_session;
    ConfigRecord *record;
    link = (void *)(base + 108);
    record = link->record;
    handshake_store_slot();
    *a = record->word08;
    *b = record->word0c;
    *c = record->word18;
    *d = record->word1c;
    *e = record->word64;
    *f = record->word68;
    handshake_jump_slot();
}
