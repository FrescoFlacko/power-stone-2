/* @unit 0c183d4c-0c183ec0 @fill 00 */
/* tcp_disp command handlers (table 0c206094): each logs its source line through access_debug_trace_noop,
   then returns the service call's result, which tcp_disp_api_call stores as the command status. */
extern const char tcp_disp_debug_format[], tcp_disp_source_file[];
extern void access_debug_trace_noop(int, const char *, ...);
extern unsigned int net_channel_read_segments(void *);
extern unsigned int net_service_submit_and_wait(int, int *);
extern unsigned int net_service_clear_handlers(int);
extern unsigned int net_channel_send_block(int);
extern unsigned int net_service_return_unsupported(int, int *);
extern unsigned int net_service_open_channel(int);
extern unsigned int net_service_send_batch(int);
extern unsigned int net_service_attach_channel(int);

int tcp_disp_cmd_4118_handler(void *request)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 322);
    return (int)net_channel_read_segments(request);
}

int tcp_disp_cmd_4119_handler(int value)
{
    int slot;
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 334);
    return (int)net_service_submit_and_wait(value, &slot);
}

int tcp_disp_cmd_411a_handler(int value)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 345);
    return (int)net_service_clear_handlers(value);
}

int tcp_disp_cmd_411b_handler(int value)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 356);
    return (int)net_channel_send_block(value);
}

int tcp_disp_cmd_411c_handler(int value)
{
    int slot;
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 368);
    return (int)net_service_return_unsupported(value, &slot);
}

int tcp_disp_cmd_4120_handler(int value)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 379);
    return (int)net_service_open_channel(value);
}

int tcp_disp_cmd_4121_handler(int value)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 390);
    return (int)net_service_send_batch(value);
}

int tcp_disp_cmd_4124_handler(int value)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 401);
    return (int)net_service_attach_channel(value);
}
