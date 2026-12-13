/* @unit 0c183bdc-0c183d4c @fill 00 */
extern const char tcp_disp_debug_format[];
extern const char tcp_disp_source_file[];
extern void access_debug_trace_noop(int, const char *, ...);
extern void *net_channel_open_sync(int);
extern int net_channel_accept_wait(int, int *, short *, short *);
extern void *net_channel_dispatch_close(int);
extern void *net_channel_request_stop(int);
extern void *net_channel_abort_handle(int);
extern void *net_channel_query_info(int, int *, short *, short *);
extern int net_channel_query_status(int, short *, short *, short *, short *);

typedef struct {
    int address;
    short port;
    short family;
} TcpAddress;


int tcp_disp_slot17_trace_forward(int handle)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 222);
    return (int)net_channel_open_sync(handle);
}

int tcp_disp_slot18_read_address(int handle, TcpAddress *out)
{
    int address;
    short port, family;
    int result;

    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 239);
    result = net_channel_accept_wait(handle, &address, &port, &family);
    if (out) {
        TcpAddress *dest = out;
        dest->address = address;
        dest->port = port;
        dest->family = family;
    }
    return result;
}

int tcp_disp_slot19_trace_forward(int handle)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 258);
    return (int)net_channel_dispatch_close(handle);
}

int tcp_disp_slot20_trace_forward(int handle)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 269);
    return (int)net_channel_request_stop(handle);
}

int tcp_disp_slot21_trace_forward(int handle)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 280);
    return (int)net_channel_abort_handle(handle);
}

int tcp_disp_slot22_write_address(int handle, TcpAddress *out)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 293);
    {
        TcpAddress *dest = out;
        return (int)net_channel_query_info(handle, &dest->address, &dest->port, &dest->family);
    }
}

int tcp_disp_slot23_forward_words(int handle, short *out)
{
    return net_channel_query_status(handle, &out[0], &out[1], &out[2], &out[3]);
}
