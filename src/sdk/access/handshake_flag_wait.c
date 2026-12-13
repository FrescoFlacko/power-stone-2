/* @unit 0c191cf4-0c191e30 @fill 00 */
extern int network_pp_timer_task_running;
extern int network_pp_timer_task_stop;
extern char emb_misc_debug_format[];
extern char emb_misc_source_file[];
extern void network_vs_start_ppp_daemon(void);
extern void network_vs_wait_v_sync(int frames);
extern void modem_link_close(void);
extern int network_vs_enter_critical_section(void);
extern void network_vs_leave_critical_section(int value);
extern void network_vs_pause_ppp_daemon(void);
extern int network_vs_get_tick_count(void);
extern void access_debug_trace_noop(int mode, char *site, ...);

#define SLOT (*(int *)0x0c8aa20c)

void handshake_wait_ready(void)
{
    network_pp_timer_task_running = 0;
    network_pp_timer_task_stop = 0;
    network_vs_start_ppp_daemon();
    access_debug_trace_noop(1, emb_misc_debug_format, emb_misc_source_file, 125);
    while (network_pp_timer_task_running != 1)
        network_vs_wait_v_sync(1);
    access_debug_trace_noop(1, emb_misc_debug_format, emb_misc_source_file, 129);
}

void handshake_wait_clear(void)
{
    network_pp_timer_task_stop = 1;
    access_debug_trace_noop(1, emb_misc_debug_format, emb_misc_source_file, 154);
    while (network_pp_timer_task_running != 0)
        network_vs_wait_v_sync(1);
    modem_link_close();
    access_debug_trace_noop(1, emb_misc_debug_format, emb_misc_source_file, 161);
    network_pp_timer_task_stop = 0;
}

void handshake_store_slot(void)
{
    SLOT = network_vs_enter_critical_section();
}

void handshake_jump_slot(void)
{
    network_vs_leave_critical_section(SLOT);
}

void handshake_jump_step(int incoming, int hole, int kept6, int kept7)
{
    network_vs_pause_ppp_daemon();
}

void handshake_skip_nonnegative(int limit, int hole, int kept6, int kept7)
{
    int step;
    void (*stepper)(void);
    stepper = network_vs_pause_ppp_daemon;
    step = 0;
    if (limit >= 0)
        return;
    do {
        stepper();
        step += 16;
    } while (step > limit);
}

int handshake_shift_count(void)
{
    return network_vs_get_tick_count() << 4;
}

void handshake_empty_return(void)
{
}
