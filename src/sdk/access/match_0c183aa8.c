/* @unit 0c183a80-0c183bdc @fill 00 */
/* custom\tcp_disp.c: driver ops-table entries that trace their source line and forward. */
extern const char tcp_disp_debug_format[];
extern char tcp_disp_source_file[];
extern int access_config_block_ptr;
void access_debug_trace_noop(int, const char *, ...);
void *net_channel_dispatch_command(int);
void *net_channel_configure_and_init(int);
void *net_channel_continue_pass(int);
void *net_service_write_param(int);
void *net_service_read_param(int);
void *net_channel_open_with_callback(int);

int tcp_disp_slot1_read_state(int unused, int *out)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 109);
    {
        int *dest = out;
        *dest = access_config_block_ptr;
    }
    return 0;
}

int tcp_disp_slot_default_zero(void)
{
    return 0x0;
}

int tcp_disp_slot2_forward(int arg)
{
    return (int)net_channel_dispatch_command(arg);
}

int tcp_disp_slot3_zero(void)
{
    return 0x0;
}

int tcp_disp_slot4_read_state(int unused, int *out)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 154);
    {
        int *dest = out;
        *dest = *(int *)0x0c8a978c;
    }
    return 0;
}

int tcp_disp_slot5_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 167);
    return (int)net_channel_configure_and_init(arg);
}

int tcp_disp_slot6_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 178);
    return (int)net_channel_continue_pass(arg);
}

int tcp_disp_slot8_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 189);
    return (int)net_service_write_param(arg);
}

int tcp_disp_slot9_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 200);
    return (int)net_service_read_param(arg);
}

int tcp_disp_slot16_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 211);
    return (int)net_channel_open_with_callback(arg);
}
