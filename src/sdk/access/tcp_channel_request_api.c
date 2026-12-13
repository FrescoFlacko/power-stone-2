/* @unit 0c193fc0-0c194660 @fill 00:0900:0900 -extra=a=800 */
typedef unsigned short U16, u16;
typedef unsigned char u8;
extern int tcp_disp_api_call(int command, void *input, void *output);

int tcp_channel_query_status(int handle, U16 *status, U16 *zero, U16 *count, U16 *extra)
{
    struct { short handle; short pad; } input;
    struct { U16 status, reserved, count, extra; } output;
    int result;
    input.handle = handle;
    result = tcp_disp_api_call(0x4117, &input, &output);
    if ((short)result != 0)
        return result;
    switch (output.status) {
    case 0: *status = 0; break;
    case 1: *status = 1; break;
    case 2: *status = 2; break;
    case 3: *status = 3; break;
    case 4: *status = 4; break;
    case 5: *status = 5; break;
    case 6: *status = 6; break;
    case 7: *status = 7; break;
    case 8: *status = 8; break;
    case 9: *status = 9; break;
    case 10: *status = 10; break;
    }
    if (zero) *zero = 0;
    if (count) *count = output.count;
    if (extra) *extra = output.extra;
    return 0;
}

typedef struct {
    int address;
    short port, handle;
    char type, reserved[3];
    short options;
    int context;
    int (*callback)(int, int);
} SocketRequest;

extern int network_channel_set_transfer_state_swapped(int, int);
extern void network_channel_open_child_slot(void);
extern int network_reverse_halfword_bytes(int);
extern int network_reverse_word_bytes(int);
extern void network_vs_wait_v_sync(int);
extern void *memcpy(void *, const void *, unsigned int);

int tcp_open_channel_default(short handle, int address, short port)
{
    SocketRequest request;
    memcpy(&request.address, &address, 4);
    memcpy(&request.port, &port, 2);
    memcpy(&request.handle, &handle, 2);
    request.reserved[0] = 0;
    request.reserved[1] = 0;
    request.reserved[2] = 0;
    request.options = 0;
    request.context = 0;
    request.callback = 0;
    return tcp_disp_api_call(0x4110, &request, 0);
}

int tcp_open_channel_event_callback(short handle, int address, short port)
{
    SocketRequest request;
    memcpy(&request.address, &address, 4);
    memcpy(&request.port, &port, 2);
    memcpy(&request.handle, &handle, 2);
    request.reserved[0] = 0;
    request.reserved[1] = 0;
    request.reserved[2] = 0;
    request.options = 0;
    request.context = 0;
    request.callback = network_channel_set_transfer_state_swapped;
    return tcp_disp_api_call(0x4110, &request, 0);
}

int tcp_open_channel_listener(short handle, int address, short port)
{
    struct {
        int address;
        short port, handle;
        char type, reserved[3];
        short options;
        int context;
    } request;
    request.address = address;
    request.port = port;
    request.handle = handle;
    request.reserved[0] = 0;
    request.reserved[1] = 0;
    request.reserved[2] = 0;
    request.options = 0;
    request.context = 0;
    return tcp_disp_api_call(0x4111, &request, 0);
}

int tcp_channel_accept_peer(int handle, void *word, void *half)
{
    struct { short handle, pad; int zero1, zero2; } request;
    struct { short handle, pad; } next;
    struct { int word; short first, second; } result;
    short converted_half;
    int status, converted_word;
    request.zero1 = (request.handle = handle, 0);
    request.zero2 = 0;
    status = tcp_disp_api_call(0x4112, &request, 0);
    if ((short)status >= 0) {
        next.handle = status;
        tcp_disp_api_call(0x4116, &next, &result);
        converted_half = network_reverse_halfword_bytes(result.second);
        memcpy(half, &converted_half, 2);
        converted_word = network_reverse_word_bytes(result.word);
        memcpy(word, &converted_word, 4);
    }
    return status;
}

int tcp_channel_accept_peer_notify(int id, void *out_long, void *out_short)
{
    struct {
        short id;
        void (*callback)(void);
        int zero;
    } request;
    struct { short handle, pad; } handle;
    struct {
        int value;
        short unused;
        short value_short;
    } result;
    short status;
    short converted_short;
    int first, converted_long;
    request.id = id;
    request.callback = network_channel_open_child_slot;
    request.zero = 0;
    first = tcp_disp_api_call(0x4112, &request, 0);
    if ((short)first < 0)
        return first;
    handle.handle = first;
    status = tcp_disp_api_call(0x4116, &handle, &result);
    converted_short = network_reverse_halfword_bytes(result.value_short);
    memcpy(out_short, &converted_short, 2);
    converted_long = network_reverse_word_bytes(result.value);
    memcpy(out_long, &converted_long, 4);
    return status;
}

int tcp_channel_read_wait_ready(int handle, void *buffer, short length)
{
    struct {
        short handle;
        short unused;
        int zero;
        u8 mode;
        u8 enabled;
        short unused2;
        short length;
        short unused3;
        void *buffer;
    } request;
    u16 extra, count, zero, status, cur;
    int result, ret;
    result = tcp_channel_query_status(handle, &status, &zero, &count, &extra);
    if ((u16)result != 0) return result;
    for (;;) {
        result = tcp_channel_query_status(handle, &cur, &status, &count, &zero);
        if (cur >= 4) break;
        network_vs_wait_v_sync(1);
        if ((u16)result != 0) return result;
    }
    request.handle = (short)handle;
    request.mode = 0;
    request.enabled = 1;
    request.length = length;
    request.buffer = buffer;
    request.zero = 0;
    ret = tcp_disp_api_call(0x4118, &request, 0);
    if ((short)ret == 0) return length;
    if ((short)ret == -1) return 0;
    return ret;
}

int tcp_channel_read_if_available(short handle, void *buffer, int length)
{
    struct {
        short handle;
        short unused;
        int zero;
        u8 mode;
        u8 enabled;
        short unused2;
        short length;
        short unused3;
        void *buffer;
    } request;
    u16 extra, zero, status, count;
    int result, ret;
    result = tcp_channel_query_status(handle, &status, &zero, &count, &extra);
    if ((u16)result != 0) return result;
    if (count < (short)length) return -1;
    request.handle = handle;
    request.enabled = 1;
    request.length = length;
    request.buffer = buffer;
    request.zero = 0;
    ret = tcp_disp_api_call(0x4118, &request, 0);
    if ((short)ret == 0) return length;
    if ((short)ret == -1) return 0;
    return ret;
}

int tcp_channel_receive_check_state(short handle, char *buffer, short length)
{
    unsigned short status, extra, zero, count;
    struct { short handle, length; char *buffer; int zero; } request;
    int result = tcp_channel_query_status(handle, &status, &zero, &count, &extra);
    if ((short)result)
        return result;
    if (!extra && (status == 5 || status == 7 || status == 8 || status == 10)) {
        *buffer = 0;
        return -1;
    }
    request.handle = handle;
    request.length = length;
    request.buffer = buffer;
    request.zero = 0;
    result = tcp_disp_api_call(0x4119, &request, 0);
    if ((short)result == -1)
        return -1;
    return result;
}

int tcp_channel_receive_when_pending(short handle, char *buffer, short length)
{
    unsigned short status, extra;
    struct { short handle, length; char *buffer; int zero; } request;
    int result = tcp_channel_query_status(handle, &status, 0, 0, &extra);
    if ((short)result)
        return result;
    if (extra == 0) {
        *buffer = 0;
        /* Both classes of channel state take the empty result. */
        if (status == 5 || status == 7 || status == 8 || status == 10)
            return -1;
        return -1;
    }
    request.handle = handle;
    request.length = length;
    request.buffer = buffer;
    request.zero = 0;
    result = tcp_disp_api_call(0x4119, &request, 0);
    if ((short)result == -1)
        return -1;
    return result;
}
