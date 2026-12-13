/* @unit 0c18cbc8-0c18cf5c @fill 00 @poolalign 8 */

extern int channel_set_user_value(int command, int value);
extern int net_ipv4_listener_set_flags(int command, int value);
extern int access_udp_set_asr(int command, int value);
extern int access_ip_set_netmask(int value, int saved);
extern int access_open_interface(int a, int b, int c, int command);
extern void network_initialize_configuration(void);
extern int kmContinuePass(int pass);
extern int access_tcp_socket(void);
extern int access_tcp_bind(int handle, int mode, int data, int size);
extern int access_tcp_close(int handle);
extern int access_tcp_init_sockopt(int handle, int a, int b, int c, short position, int offset, int callback);
extern int access_tcp_connect(int handle, int data, int size);
extern int access_tcp_get_errcode(int handle);
extern int access_tcp_listen(int handle, int data, int size);
extern int access_tcp_accept(int endpoint, int mode, int value);
extern void sync_restore_counter_value(void);
extern void sync_sleep_one_frame(void);
extern void sync_save_counter_value(void);
extern int access_tcp_accept_now(int peer);
extern int net_invoke_accept_callback(int endpoint, int flag, int peer, int address, short port, short length);
extern int access_tcp_accept_end_notify(int endpoint, int result);

typedef struct {
    short command;
    int a;
    int b;
    int c;
} SetupCommand;

typedef struct {
    int data;
    short size;
    short mode;
    unsigned char gap;
    signed char a;
    signed char b;
    signed char c;
    short position;
    short gap2;
    int offset;
    int callback;
} OpenRequest;

typedef struct {
    short endpoint;
    int mode;
    int value;
} AcceptRequest;

typedef struct {
    int status;
    int peer;
    int reserved;
    int address;
    short port;
    short length;
} AcceptResult;

extern int net_channel_configured;
extern volatile AcceptResult net_channel_accept_results[];
extern int access_ip_addr;
extern int access_ip_netmask;
extern int access_ip_broadcast;

int net_channel_dispatch_command(SetupCommand *command)
{
    switch (command->command & 0xc0) {
    case 0x80:
        return access_udp_set_asr(command->command & 0x3f, command->a);
    case 0xc0:
        return net_ipv4_listener_set_flags(command->command & 0x3f, command->a);
    default:
        return channel_set_user_value(command->command, command->a);
    }
}

int net_channel_configure_and_init(SetupCommand *command)
{
    int result;
    if (command->command == 0) {
        access_ip_addr = command->a;
        access_ip_netmask = command->b;
        access_ip_netmask = access_ip_set_netmask(access_ip_netmask, access_ip_addr);
        access_ip_broadcast = command->c;
        net_channel_configured = 1;
    }
    if (command->command == 0) {
        result = access_open_interface(access_ip_addr, access_ip_netmask, access_ip_broadcast, command->command);
    } else {
        result = access_open_interface(command->a, command->b, command->c, command->command);
    }
    network_initialize_configuration();
    return result ? 0xfff0 : 0;
}

int net_channel_continue_pass(const short *pass)
{
    if (*pass == 0)
        net_channel_configured = 0;
    return kmContinuePass(*pass);
}

int net_channel_open_with_callback(OpenRequest *request)
{
    int handle;
    int error;
    if ((handle = access_tcp_socket()) < 0)
        return -2;
    if (access_tcp_bind(handle, request->mode, request->data, request->size) < 0) {
        access_tcp_close(handle);
        return -3;
    }
    request->position = 0;
    request->offset = 0;
    access_tcp_init_sockopt(handle, request->a, request->b, request->c, request->position, request->offset, request->callback);
    if (access_tcp_connect(handle, request->data, request->size) < 0) {
        error = access_tcp_get_errcode(handle);
        access_tcp_close(handle);
        if (error == 6)
            return -7;
        return -6;
    }
    return handle;
}

int net_channel_open_sync(OpenRequest *request)
{
    int handle;
    if ((handle = access_tcp_socket()) < 0)
        return -2;
    if (access_tcp_bind(handle, request->mode, request->data, request->size) < 0) {
        access_tcp_close(handle);
        return -3;
    }
    access_tcp_init_sockopt(handle, request->a, request->b, request->c, request->position, request->offset, 0);
    if (access_tcp_listen(handle, request->data, request->size) < 0) {
        access_tcp_close(handle);
        return -7;
    }
    return handle;
}

int net_channel_accept_wait(AcceptRequest *request, int *address, short *port, short *length)
{
    net_channel_accept_results[request->endpoint].status = -1;
    if (access_tcp_accept(request->endpoint, request->mode, request->value) == -1)
        return -4;
    if (request->mode)
        return -1;
    else {
        sync_restore_counter_value();
        while (net_channel_accept_results[request->endpoint].status == -1)
            sync_sleep_one_frame();
        sync_save_counter_value();
        access_tcp_accept_now(net_channel_accept_results[request->endpoint].peer);
        *address = net_channel_accept_results[request->endpoint].address;
        *port = net_channel_accept_results[request->endpoint].port;
        *length = net_channel_accept_results[request->endpoint].length;
        return net_channel_accept_results[request->endpoint].peer;
    }
}

int net_channel_accept_callback(int endpoint, int flag, int peer, int address, short port, short length)
{
        int result;
    if (flag != 0) {
        access_tcp_accept_now(peer);
        result = net_invoke_accept_callback(endpoint, flag, peer, address, (short)port, (short)length);
        access_tcp_accept_end_notify(endpoint, result);
    } else {
        net_channel_accept_results[endpoint].peer = peer;
        net_channel_accept_results[endpoint].reserved = 1;
        net_channel_accept_results[endpoint].address = address;
        net_channel_accept_results[endpoint].port = (short)port;
        net_channel_accept_results[endpoint].length = (short)length;
        net_channel_accept_results[endpoint].status = endpoint;
    }
    return 0;
}
