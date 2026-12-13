/* @unit 0c18df5c-0c18e064 @fill 00 */
extern char access_os_debug_format[];
extern char access_os_source_file[];
extern volatile int tcp_disp_timer_task_running;
extern volatile int tcp_disp_timer_task_stop;
extern int sync_saved_critical_state;
extern void access_debug_trace_noop(int mode, char *site, ...);
extern void network_vs_start_tcpip_daemon(void);
extern void network_vs_wait_v_sync(int frames);
extern int network_vs_enter_critical_section(void);
extern void network_vs_leave_critical_section(int value);
extern void network_vs_pause_tcpip_daemon(void);
extern int network_vs_get_tick_count(void);

void sync_sleep_one_frame(void);

void sync_start_and_wait_flag_one(void)
{
    access_debug_trace_noop(1, access_os_debug_format, access_os_source_file, 0x1ec);
    network_vs_start_tcpip_daemon();
    access_debug_trace_noop(1, access_os_debug_format, access_os_source_file, 0x1ef);
    while (tcp_disp_timer_task_running != 1)
        sync_sleep_one_frame();
    access_debug_trace_noop(1, access_os_debug_format, access_os_source_file, 0x1f3);
}

void sync_request_and_wait_flag_zero(void)
{
    tcp_disp_timer_task_stop = 1;
    while (tcp_disp_timer_task_running != 0)
        sync_sleep_one_frame();
    tcp_disp_timer_task_stop = 0;
}

void sync_sleep_one_frame(void)
{
    network_vs_wait_v_sync(1);
}

void sync_save_counter_value(void)
{
    sync_saved_critical_state = network_vs_enter_critical_section();
}

void sync_restore_counter_value(void)
{
    network_vs_leave_critical_section(sync_saved_critical_state);
}

void sync_pump_every_sixteen(int count)
{
    int i;

    for (i = 0; i < count; i += 16)
        network_vs_pause_tcpip_daemon();
}

void sync_noop_hook(void)
{
}

void sync_pump_single_step(void)
{
    network_vs_pause_tcpip_daemon();
}

int sync_get_scaled_count(void)
{
    return network_vs_get_tick_count() << 4;
}
