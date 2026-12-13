/* @unit 0c184b4c-0c184cf8 @fill 00 */
extern unsigned int tcppapi_startup_args;
extern const char tcppapi_debug_format[], tcppapi_source_file[], tcppapi_empty_argument[];
extern unsigned int access_ppp_session_state, access_ppp_connect_pending, access_ppp_abort_requested;
extern unsigned int access_ppp_open_requested, access_ppp_open_result, access_ppp_modem_link_open, access_session_default_address;
extern int access_ppp_param_my_ip, access_ppp_param_his_ip, access_ppp_param_my_dns1;
extern int access_ppp_param_my_dns2, access_ppp_param_his_dns1, access_ppp_param_his_dns2;
extern void access_debug_trace_noop(int, const char *, ...);
extern void network_ppp_ini_recv_buff(void), handshake_wait_ready(void), handshake_wait_clear(void);
extern int network_initialize_main_with_trace();
extern void *access_session_dispatch_command(int, unsigned int, unsigned int);
extern void tcp_disp_init(unsigned int);
extern void tcp_disp_shutdown(int);
extern void *memcpy(void *, const void *, unsigned int);
typedef struct {
    unsigned short family;
    unsigned short port;
    unsigned int addr;
    unsigned int reserved;
} NetAddress;

int access_session_initialize(void)
{
    unsigned int config = tcppapi_startup_args;
    access_debug_trace_noop(1, tcppapi_debug_format, tcppapi_source_file, 98);
    _builtin_strcpy((char *)0x0c89bc38, tcppapi_empty_argument);
    access_ppp_session_state = 0;
    access_ppp_connect_pending = 0;
    access_ppp_abort_requested = 0;
    access_ppp_open_requested = 0;
    access_ppp_open_result = 0;
    access_ppp_modem_link_open = 0;
    network_ppp_ini_recv_buff();
    access_debug_trace_noop(1, tcppapi_debug_format, tcppapi_source_file, 111);
    network_initialize_main_with_trace(1, &config);
    access_debug_trace_noop(1, tcppapi_debug_format, tcppapi_source_file, 114);
    handshake_wait_ready();
    access_ppp_param_my_ip = 0;
    access_ppp_param_his_ip = 0;
    access_ppp_param_my_dns1 = -1;
    access_ppp_param_my_dns2 = -1;
    access_ppp_param_his_dns1 = -1;
    access_ppp_param_his_dns2 = -1;
    access_debug_trace_noop(1, tcppapi_debug_format, tcppapi_source_file, 125);
    return 0;
}

void access_session_wait_clear(void)
{
    handshake_wait_clear();
}

void access_session_set_name(const char *name)
{
    _builtin_strcpy((char *)0x0c89bc38, name);
}

int access_session_request_open(int value)
{
    access_debug_trace_noop(1, tcppapi_debug_format, tcppapi_source_file, 150);
    return (int)access_session_dispatch_command(0, value, 0);
}

void access_session_request_close(void)
{
    void *status = access_session_dispatch_command(1, 0, 0);
}

void access_session_request_kind2(int value)
{
    void *status = access_session_dispatch_command(2, 0, value);
}

int access_session_apply_address(void)
{
    NetAddress local;
    memcpy(&local.addr, &access_session_default_address, sizeof(local.addr));
    tcp_disp_init(local.addr);
    return 0;
}

void access_session_sync_stub(void)
{
    tcp_disp_shutdown(0);
}
