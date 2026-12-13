/* @unit 0c184000-0c1842e8 @fill 00 */
/* custom\tcp_disp.c (Access TCP/IP dispatcher, older PS2 revision of SA2's
 * sdk/access/tcp_disp.c with DEBUG trace calls): AT_apiCall, INI_AllocateBuffer,
 * TcpIntervalTimerTaskFunc, AT_init and AT_disp. */
typedef int (*dispatch_handler)(void *input, void *output);
typedef struct {
    int ready;
    int interface_number;
    int length;
    unsigned char frame[1];
} QueuedFrame;

extern const char tcp_disp_debug_format[];
extern char tcp_disp_source_file[];
extern dispatch_handler tcp_disp_command_table[];
extern char *channel_data_0c8a73c0, *access_udp_ucbs, *net_ipv4_listeners;
extern char *access_memory_pools, *access_memory_pool_buffer;
extern char tcp_disp_tcp_connections[], tcp_disp_udp_sockets[], tcp_disp_ip_sockets[];
extern char tcp_disp_memory_pools[], tcp_disp_stream_buffers[];
extern unsigned char access_channel_count, access_udp_socket_count, net_ipv4_listener_count, access_memory_pool_page_count;
extern int tcp_disp_timer_task_running, tcp_disp_timer_task_stop;
extern unsigned int tcp_disp_last_arp_update, tcp_disp_last_tcp_update, tcp_disp_last_ip_update;
typedef struct { int read, write, count; } PacketQueue;
extern PacketQueue tcp_disp_frame_queue;

void access_debug_trace_noop(int, const char *, ...);
void sync_save_counter_value(void);
void sync_restore_counter_value(void);
void sync_pump_single_step(void);
int sync_get_scaled_count(void);
void sync_start_and_wait_flag_one(void);
void sync_request_and_wait_flag_zero(void);
void request_ring_init(void *p);
void *request_ring_consumer_slot(void *p);
void request_ring_pop(void *p);
int request_ring_is_empty(void *p);
int access_dl_recv(unsigned char *packet, int length, int interface_number);
void net_ipv4_fragment_expire_tick(void);
void access_tcp_slow_timer(void);
void net_arp_update_table(void);
int network_subsystem_initialize(int);

short tcp_disp_api_call(unsigned short code, void *input, void *output)
{
    unsigned short index;
    short result;
    sync_save_counter_value();
    if ((code & 0xff00) != 0x4100) {
        sync_restore_counter_value();
        return -1;
    }
    index = code & 0xff;
    if (index >= 64) {
        sync_restore_counter_value();
        return -1;
    }
    result = tcp_disp_command_table[index](input, output);
    sync_restore_counter_value();
    return result;
}

void tcp_disp_allocate_buffers(void)
{
    channel_data_0c8a73c0 = tcp_disp_tcp_connections;
    access_udp_ucbs = tcp_disp_udp_sockets;
    net_ipv4_listeners = tcp_disp_ip_sockets;
    access_memory_pools = tcp_disp_memory_pools;
    access_memory_pool_buffer = tcp_disp_stream_buffers;
    access_channel_count = 4;
    access_udp_socket_count = 4;
    net_ipv4_listener_count = 1;
    access_memory_pool_page_count = 35;
}

void tcp_disp_interval_timer_task(void)
{
    QueuedFrame *slot;
    unsigned int now;
    tcp_disp_timer_task_running++;
    sync_save_counter_value();
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 706);
    now = sync_get_scaled_count();
    tcp_disp_last_arp_update = now;
    tcp_disp_last_tcp_update = now;
    tcp_disp_last_ip_update = now;
    request_ring_init(&tcp_disp_frame_queue);
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 721);
    sync_restore_counter_value();
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 723);
    while (!tcp_disp_timer_task_stop) {
        sync_pump_single_step();
        sync_save_counter_value();
        while (!request_ring_is_empty(&tcp_disp_frame_queue)) {
            slot = request_ring_consumer_slot(&tcp_disp_frame_queue);
            if (slot->ready == 1) {
                access_dl_recv(slot->frame, slot->length, slot->interface_number);
                sync_restore_counter_value();
                sync_pump_single_step();
                sync_save_counter_value();
            }
            request_ring_pop(&tcp_disp_frame_queue);
        }
        sync_restore_counter_value();
        now = sync_get_scaled_count();
        if (now - tcp_disp_last_ip_update >= 1000) {
            tcp_disp_last_ip_update = now;
            sync_save_counter_value();
            net_ipv4_fragment_expire_tick();
            sync_restore_counter_value();
        }
        if (now - tcp_disp_last_tcp_update >= 500) {
            tcp_disp_last_tcp_update = now;
            sync_save_counter_value();
            access_tcp_slow_timer();
            sync_restore_counter_value();
        }
        if (now - tcp_disp_last_arp_update >= 60000) {
            tcp_disp_last_arp_update = now;
            sync_save_counter_value();
            net_arp_update_table();
            sync_restore_counter_value();
        }
    }
    tcp_disp_timer_task_running--;
    for (;;) {
        sync_pump_single_step();
    }
}

short tcp_disp_init(void)
{
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 845);
    tcp_disp_allocate_buffers();
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 852);
    sync_start_and_wait_flag_one();
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 854);
    network_subsystem_initialize(0);
    access_debug_trace_noop(1, tcp_disp_debug_format, tcp_disp_source_file, 858);
    return 0;
}

short tcp_disp_shutdown(void)
{
    sync_request_and_wait_flag_zero();
    return 0;
}
