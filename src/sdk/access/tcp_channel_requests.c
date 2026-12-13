/* @unit 0c1947a0-0c1949a0 @fill 00:00:0900 -extra=a=800 */
extern short tcp_disp_api_call(int command, const void *input, void *output);
extern int network_reverse_word_bytes(int);
extern short network_reverse_halfword_bytes(short);
extern void tcp_channel_event_callback(void);
extern void *memcpy(void *, const void *, unsigned int);
void tcp_empty_hook(void);
unsigned int tcp_swap_u32(unsigned int value);
short tcp_swap_u16(unsigned int value);

void tcp_request_channel_stop(int handle)
{
    short request = handle;
    tcp_disp_api_call(0x4114, &request, 0);
}

void tcp_request_channel_close(int handle)
{
    short request = handle;
    tcp_disp_api_call(0x4113, &request, 0);
}

int tcp_request_channel_info(int handle, short *first, int *word, short *second)
{
    short status, value;
    int converted;
    struct { struct { int word; short first, second; } result; short request; } transfer;
    transfer.request = handle;
    status = tcp_disp_api_call(0x4116, &transfer.request, &transfer);
    value = network_reverse_halfword_bytes(transfer.result.first);
    memcpy(first, &value, 2);
    value = network_reverse_halfword_bytes(transfer.result.second);
    memcpy(second, &value, 2);
    converted = network_reverse_word_bytes(transfer.result.word);
    memcpy(word, &converted, 4);
    return status;
}

void tcp_call_empty_hook(void)
{
    tcp_empty_hook();
    goto done;
done:
    return;
}

void tcp_swap_u32_discard(unsigned int value)
{
    unsigned int result = tcp_swap_u32(value);
    (void)result;
}

void tcp_swap_u16_discard(unsigned int value)
{
    short result = tcp_swap_u16(value);
    (void)result;
}

unsigned int tcp_swap_u32(unsigned int value)
{
    unsigned int result;
    unsigned char *bytes = (unsigned char *)&result;
    bytes[0] = (value & 0xff000000U) >> 24;
    bytes[1] = (value & 0x00ff0000U) >> 16;
    bytes[2] = (value & 0x0000ff00U) >> 8;
    bytes[3] = value;
    return result;
}

short tcp_swap_u16(unsigned int value)
{
    short result;
    unsigned char *bytes = (unsigned char *)&result;
    int word;
    bytes[0] = ((word = (unsigned short)value) & 0xff00) >> 8;
    bytes[1] = word;
    return result;
}

short tcp_request_open_channel(short handle, int address, short size)
{
    struct {
        int address;
        short size, handle;
        unsigned char flags[4];
        short state, reserved;
        int context, extra;
        void (*callback)(void);
    } request;
    request.address = network_reverse_word_bytes(address);
    request.size = network_reverse_halfword_bytes(size);
    request.handle = network_reverse_halfword_bytes(handle);
    request.flags[0] = 0;
    request.flags[1] = 0;
    request.flags[2] = 0;
    request.flags[3] = 0;
    request.state = 0;
    request.context = 0;
    request.extra = 0;
    request.callback = tcp_channel_event_callback;
    return tcp_disp_api_call(0x4120, &request, 0);
}

void tcp_request_send_batch(int handle, int pointer, int size, int last, int extra)
{
    struct { short handle, pad; int pointer; short size; char one, pad2; short extra, pad3; int last; } request;
    request.handle = handle; request.pointer = pointer; request.size = size;
    request.one = 1; request.extra = extra; request.last = last;
    tcp_disp_api_call(0x4121, &request, 0);
}

void tcp_request_channel_close_dup(int handle)
{
    short request = handle;
    tcp_disp_api_call(0x4113, &request, 0);
}

void tcp_empty_hook(void)
{
}
