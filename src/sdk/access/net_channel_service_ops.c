/* @unit 0c18d320-0c18d60c @fill 00 @poolalign 8 */
typedef struct {
    short channel, command;
    unsigned int value, callback;
} ServiceRequest;

typedef struct {
    int state, result, completion, channel;
} ServiceStatus;

typedef struct {
    short channel, mode, count;
    unsigned int argument;
} ServiceParameters;

typedef struct {
    int handle;
    short mode, length;
    signed char kind, first, second, third;
    short flags;
    int value, limit, offset;
} ServiceOpenRequest;

typedef struct {
    int handle;
    short mode;
    int length, offset;
} ServiceAttachRequest;

typedef struct {
    short length;
    unsigned int value;
} SourceItem;

typedef struct {
    short kind;
    int handle;
    short flags;
    signed char count;
    SourceItem items[1];
} ServiceBatch;

typedef struct {
    short length;
    unsigned int descriptor[2];
} PacketItem;

typedef struct {
    int count, length;
    PacketItem items[1];
} ServicePacket;

extern volatile ServiceStatus net_service_status[];
extern void access_os_set_vptr_external(void *, unsigned int);
extern int channel_submit(int, unsigned int *, int, unsigned int);
extern void sync_restore_counter_value(void);
extern void sync_sleep_one_frame(void);
extern void sync_save_counter_value(void);
extern int net_invoke_complete_callback(int, int, int, int);
extern short channel_set_option_d4(int, int);
extern int channel_clear_handlers(int, int);
extern int access_tcp_set_sockopt(int, int, unsigned int, int);
extern int access_tcp_get_sockopt(int, int, unsigned int, int *);
extern int access_udp_open(int, short, short, signed char, signed char, signed char, signed char, short, int, int, int);
extern ServicePacket *access_os_alloc_buffs(void);
extern int access_udp_send(ServicePacket *, int, int, int);
extern void access_os_free_buffs(ServicePacket *);
extern int net_ipv4_listener_open(int, int, int, int);

int net_service_submit_and_wait(ServiceRequest *request, short *completion)
{
    unsigned int descriptor[2];
    int result;

    access_os_set_vptr_external(descriptor, request->value);
    net_service_status[request->channel].state = -1;
    net_service_status[request->channel].channel = request->channel;
    if ((result = channel_submit(request->channel, descriptor, request->command, request->callback)) < 0)
        return result;
    if (request->callback)
        return -1;
    else {
        sync_restore_counter_value();
        while (net_service_status[request->channel].state == -1)
            sync_sleep_one_frame();
        sync_save_counter_value();
        *completion = (short)net_service_status[request->channel].completion;
        if (!net_service_status[request->channel].result)
            return -8;
        return net_service_status[request->channel].result;
    }
}

int net_service_complete_callback(int channel, void *callback, int result, int completion)
{
    if (callback != 0) {
        callback = (void *)net_invoke_complete_callback(channel, (int)callback, result == 0 ? -8 : result, completion);
        channel_set_option_d4(channel, (int)callback);
    } else {
        ServiceStatus *status = (ServiceStatus *)net_service_status + channel;
        status->result = result;
        status->completion = completion;
        status->state = channel;
    }
    return 0;
}

int net_service_return_unsupported(void)
{
    return 0xfff0;
}

int net_service_clear_handlers(ServiceParameters *params)
{
    return channel_clear_handlers(params->channel, params->mode);
}

int net_service_write_param(ServiceParameters *params)
{
    int result;

    if ((result = access_tcp_set_sockopt(params->channel, params->mode, params->argument, params->count)) < 0)
        return result;
    return 0;
}

int net_service_read_param(ServiceParameters *params)
{
    int result, count = params->count;

    if ((result = access_tcp_get_sockopt(params->channel, params->mode, params->argument, &count)) < 0)
        return result;
    return count;
}

int net_service_open_channel(ServiceOpenRequest *request)
{
    int result;

    result = access_udp_open(request->handle, request->mode, request->length,
                          request->kind, request->first, request->second, request->third,
                          request->flags, request->value, request->limit, request->offset);
    if (result < 0)
        return result;
    return 128 | result;
}

int net_service_send_batch(ServiceBatch *source)
{
    ServicePacket *packet = access_os_alloc_buffs();
    unsigned int i, j;
    int result;

    packet->count = i = source->count;
    packet->length = 0;
    j = 0;
    while (i > 0) {
        i--;
        access_os_set_vptr_external(packet->items[j].descriptor, source->items[i].value);
        packet->items[j].length = source->items[i].length;
        packet->length += packet->items[j].length;
        j++;
    }
    result = access_udp_send(packet, source->handle, source->flags, source->kind & 127);
    access_os_free_buffs(packet);
    return result ? 0xfff0 : 0;
}

int net_service_attach_channel(ServiceAttachRequest *request)
{
    int result = net_ipv4_listener_open(request->handle, request->mode, request->length, request->offset);

    if (result < 0)
        return result;
    return 192 | result;
}
