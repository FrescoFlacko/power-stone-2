/* @unit 0c183ec0-0c184000 @fill 00 */
extern const char tcp_disp_debug_format[];
extern char tcp_disp_source_file[];
void access_debug_trace_noop(int, const char *, ...);
void *net_packet_send_fragments(int);
void *net_channel_lookup_and_send(int);
void *net_channel_lookup_and_recv(int);
void *net_channel_set_option_sync(int);
void *net_address_bind_port(int);
void *net_address_connect(int);
void *net_channel_set_option_async(int);

int tcp_disp_slot37_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 412);
    return (int)net_packet_send_fragments(arg);
}

int tcp_disp_slot48_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 423);
    return (int)net_channel_lookup_and_send(arg);
}

int tcp_disp_slot49_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 434);
    return (int)net_channel_lookup_and_recv(arg);
}

int tcp_disp_slot50_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 445);
    return (int)net_channel_set_option_sync(arg);
}

int tcp_disp_slot52_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 456);
    return (int)net_address_bind_port(arg);
}

int tcp_disp_slot53_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 467);
    return (int)net_address_connect(arg);
}

int tcp_disp_slot54_trace_forward(int arg)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 478);
    return (int)net_channel_set_option_async(arg);
}
