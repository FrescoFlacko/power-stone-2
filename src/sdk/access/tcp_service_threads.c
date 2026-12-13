/* @unit 0c182ffc-0c183140 @fill 00 */
typedef struct { int words[20]; } WaitQueue;
extern void (*network_vs_vsync_callback)(void);
extern int network_vs_ppp_daemon_enabled;
extern int network_vs_tcpip_daemon_enabled;
extern int network_vs_tick_count;
extern WaitQueue network_vs_main_context;
extern WaitQueue network_vs_ppp_daemon_context;
extern WaitQueue network_vs_tcpip_daemon_context;
extern int tcp_service_chain_handle;
extern unsigned char network_vs_ppp_daemon_stack[0x4000];
extern unsigned char network_vs_tcpip_daemon_stack[0x4000];
extern int tcp_service_slices_per_tick;
extern void network_pp_timer_task(void);
extern void tcp_disp_interval_timer_task(void);
extern void thread_context_switch(WaitQueue *, WaitQueue *);
extern void modem_dte_timer_tick(void);
extern void thread_context_initialize(WaitQueue *queue, void (*entry)(void), void *stack_top);
extern void *memset(void *, int, unsigned int);
extern int syChainAddHandler(int event, void (*handler)(void), int priority, void *argument);
extern void syChainDeleteHandler(int handle);
void tcp_service_handshake_thread(void);
void tcp_service_dispatch_thread(void);
void tcp_service_threads_tick(void);
void tcp_service_threads_start(void (*callback)(void));
void tcp_service_threads_stop(void);

void tcp_service_handshake_thread(void)
{
    for (;;) {
        if (network_vs_ppp_daemon_enabled) network_pp_timer_task();
        thread_context_switch(&network_vs_main_context, &network_vs_ppp_daemon_context);
    }
}

void tcp_service_dispatch_thread(void)
{
    for (;;) {
        if (network_vs_tcpip_daemon_enabled) tcp_disp_interval_timer_task();
        thread_context_switch(&network_vs_main_context, &network_vs_tcpip_daemon_context);
    }
}

void tcp_service_threads_tick(void)
{
    int i;
    network_vs_tick_count++;
    modem_dte_timer_tick();
    for (i = 0; i < tcp_service_slices_per_tick; i++) {
        thread_context_switch(&network_vs_tcpip_daemon_context, &network_vs_main_context);
        thread_context_switch(&network_vs_ppp_daemon_context, &network_vs_main_context);
    }
    modem_dte_timer_tick();
}

void tcp_service_threads_start(void (*callback)(void))
{
    network_vs_vsync_callback = callback;
    tcp_service_slices_per_tick = 128;
    memset(network_vs_ppp_daemon_stack, 0xaa, 0x4000);
    thread_context_initialize(&network_vs_ppp_daemon_context, tcp_service_handshake_thread, &network_vs_ppp_daemon_stack[0x3ffc]);
    memset(network_vs_tcpip_daemon_stack, 0xaa, 0x4000);
    thread_context_initialize(&network_vs_tcpip_daemon_context, tcp_service_dispatch_thread, &network_vs_tcpip_daemon_stack[0x3ffc]);
    tcp_service_chain_handle = syChainAddHandler(0x900, tcp_service_threads_tick, 76, 0);
}

void tcp_service_threads_stop(void)
{
    network_vs_tcpip_daemon_enabled = 0;
    network_vs_ppp_daemon_enabled = 0;
    syChainDeleteHandler(tcp_service_chain_handle);
}
