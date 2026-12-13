/* @unit 0c18cf5c-0c18d320 @fill 00 */

typedef struct {
    unsigned int address;
    signed char type;
} Buffer;


extern int access_tcp_close(int command);
extern int net_ipv4_listener_close(int command);
extern int access_udp_close(int command);
extern int channel_request_stop(int command, int mode);
extern int channel_abort(int command);
extern int access_udp_get_address(int command, void *out);
extern int channel_get_info(int command, void *out);
extern int channel_get_status(int command, void *out);
extern int access_tcp_get_errcode(int command);
extern void access_os_set_vptr_external(Buffer *dst, void *src);
extern int channel_queue_header(int handle, void *list, int callback, int async);
extern void sync_restore_counter_value(void);
extern void sync_sleep_one_frame(void);
extern void sync_save_counter_value(void);
extern int net_invoke_read_callback(int endpoint, int flag, int value);
extern short channel_set_option_d0(int endpoint, int result);
extern int channel_append_block(int endpoint, Buffer *descriptor, short length, int mode, signed char push);
extern void net_invoke_send_callback(int endpoint, int flag, int value, int extra);

typedef struct {
    short length;
    Buffer buffer;
} Segment;

typedef struct {
    int count;
    unsigned int sum;
    Segment segment[12];
} SegmentList;

typedef struct {
    short length;
    void *data;
} ReadSegment;

typedef struct {
    short handle;
    int callback;
    signed char async;
    signed char count;
    short gap;
    ReadSegment segment[4];
} ReadRequest;

typedef struct {
    int state;
    int result;
    int handle;
} ReadStatus;

typedef struct {
    short endpoint;
    int mode;
    signed char push;
    short length;
    void *data;
} SendRequest;

typedef struct {
    int status;
    int result;
} SendResult;

extern volatile ReadStatus net_channel_read_status[];
extern volatile SendResult net_channel_send_status[];

int net_channel_dispatch_close(const short *command)
{
    switch (*command & 0xc0) {
    case 0x80:
        return access_udp_close(*command & 0x3f);
    case 0xc0:
        return net_ipv4_listener_close(*command & 0x3f);
    }
    return access_tcp_close(*command);
}

int net_channel_request_stop(const short *command)
{
    if (channel_request_stop(*command, 1) < 0)
        return -4;
    return 0;
}

int net_channel_abort_handle(const short *command)
{
    return channel_abort(*command);
}

int net_channel_query_info(const short *handle, int *word, short *first, short *second)
{
    struct {
        int word;
        short first;
        short second;
    } result;

    if (*handle & 0x80) {
        if (access_udp_get_address(*handle & 0x7f, &result) < 0)
            return -4;
        *word = result.word;
        *first = result.first;
        *second = result.second;
        return 0;
    } else {
        if (channel_get_info(*handle, &result) < 0)
            return -4;
        *word = result.word;
        *first = result.first;
        *second = result.second;
    }
    return 0;
}

int net_channel_query_status(const short *handle, short *count, short *first, short *second, short *third)
{
    struct {
        short first;
        short second;
        short third;
    } result;
    int status;

    status = channel_get_status(*handle, &result);
    if (status < 0)
        return -4;
    *count = status;
    *first = result.first;
    *second = result.second;
    *third = result.third;
    switch (access_tcp_get_errcode(*handle)) {
    case 0: return 0;
    case 4: return -11;
    case 6: return -7;
    default: return -6;
    }
}

int net_channel_read_segments(ReadRequest *request)
{
    SegmentList list;
    int i;
    int result;

    list.sum = 0;
    list.count = request->count;
    if (request->count > 4)
        return -12;
    request->async = 0;
    for (i = 0; i < list.count; ++i) {
        access_os_set_vptr_external(&list.segment[i].buffer, request->segment[i].data);
        list.segment[i].length = request->segment[i].length;
        list.sum += list.segment[i].length;
    }
    if (list.sum == 0)
        return 0;
    net_channel_read_status[request->handle].state = -1;
    net_channel_read_status[request->handle].handle = request->handle;
    if ((result = channel_queue_header(request->handle, &list, request->callback, request->async)) < 0)
        return result;
    if (request->callback != 0)
        return -1;
    else {
        sync_restore_counter_value();
        while (net_channel_read_status[request->handle].state == -1)
            sync_sleep_one_frame();
        sync_save_counter_value();
        return net_channel_read_status[request->handle].result;
    }
}

int net_channel_read_callback(int endpoint, void *flag, int value)
{
    if (flag != 0) {
        flag = (void *)net_invoke_read_callback(endpoint, (int)flag, value);
        channel_set_option_d0(endpoint, (int)flag);
    } else {
        ReadStatus *slot = (ReadStatus *)net_channel_read_status + endpoint;
        slot->result = value;
        slot->state = endpoint;
    }
    return 0;
}

int net_channel_send_block(SendRequest *request)
{
    Buffer descriptor;
    short result, length;

    access_os_set_vptr_external(&descriptor, request->data);
    length = request->length;
    net_channel_send_status[request->endpoint].status = -1;
    if ((result = channel_append_block(request->endpoint, &descriptor, length, request->mode, request->push)) < 0)
        return result;
    if (request->mode != 0)
        return -1;
    else {
        sync_restore_counter_value();
        while (net_channel_send_status[request->endpoint].status == -1)
            sync_sleep_one_frame();
        sync_save_counter_value();
        return net_channel_send_status[request->endpoint].result;
    }
}

int net_channel_send_callback(int endpoint, void *flag, int value, void *extra)
{
    if (flag != 0) {
        net_invoke_send_callback(endpoint, (int)flag, value, *(int *)extra);
    } else {
        SendResult *slot = (SendResult *)net_channel_send_status + endpoint;
        slot->result = value;
        slot->status = endpoint;
    }
    return 0;
}
