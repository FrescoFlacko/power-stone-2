/* @unit 0c183140-0c183234 @fill 00 */
typedef unsigned int Uint32;
typedef int Sint32;
typedef Sint32 Bool;
typedef struct {
    Uint32 id;
    Uint32 r0, r1, r2, r3, r4, r5, r6, r7;
    Uint32 r8, r9, r10, r11, r12, r13, r14, r15;
    Uint32 pr, sr, dummy;
} CM_CONTEXT;
extern void thread_context_switch(CM_CONTEXT *next, CM_CONTEXT *previous);
extern void render_scene_pass_cycle_with_hooks(void);
extern Uint32 network_vs_tick_count;
extern Bool network_vs_ppp_daemon_enabled;
extern Bool network_vs_tcpip_daemon_enabled;
extern void (*network_vs_vsync_callback)(void);
extern CM_CONTEXT network_vs_main_context, network_vs_ppp_daemon_context, network_vs_tcpip_daemon_context;
void network_vs_wait_v_sync(int count);
void network_vs_start_ppp_daemon(void);
void network_vs_stop_ppp_daemon(void);
void network_vs_start_tcpip_daemon(void);
void network_vs_stop_tcpip_daemon(void);
int network_vs_enter_critical_section(void);
void network_vs_leave_critical_section(int savedLevel);
void network_vs_pause_ppp_daemon(void);
void network_vs_pause_tcpip_daemon(void);
int network_vs_get_tick_count(void);

void network_vs_wait_v_sync(int count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (network_vs_vsync_callback) {
            network_vs_vsync_callback();
        } else {
            render_scene_pass_cycle_with_hooks();
        }
    }
}

void network_vs_start_ppp_daemon(void)
{
    network_vs_ppp_daemon_enabled = (1);
}

void network_vs_stop_ppp_daemon(void)
{
    network_vs_ppp_daemon_enabled = (0);
}

void network_vs_start_tcpip_daemon(void)
{
    network_vs_tcpip_daemon_enabled = (1);
}

void network_vs_stop_tcpip_daemon(void)
{
    network_vs_tcpip_daemon_enabled = (0);
}

int network_vs_enter_critical_section(void)
{
    int level = _builtin_get_imask();
    if (level < 6) {
        _builtin_set_imask(6);
    }
    return level;
}

void network_vs_leave_critical_section(int savedLevel)
{
    _builtin_set_imask(savedLevel);
}

void network_vs_pause_ppp_daemon(void)
{
    int level = _builtin_get_imask();
    if (!level) {
        network_vs_wait_v_sync(1);
    } else {
        thread_context_switch(&network_vs_main_context, &network_vs_ppp_daemon_context);
    }
}

void network_vs_pause_tcpip_daemon(void)
{
    int level = _builtin_get_imask();
    if (!level) {
        network_vs_wait_v_sync(1);
    } else {
        thread_context_switch(&network_vs_main_context, &network_vs_tcpip_daemon_context);
    }
}

int network_vs_get_tick_count(void)
{
    return (int)network_vs_tick_count;
}
