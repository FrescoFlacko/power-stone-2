/* @unit 0c01ea00-0c01faa0 @fill 00 -extra=a=400 */
#include "ps2_net.h"
typedef struct {
    char pad[8];
    short countdown[1];
} MenuTiming;

struct link_a {
    short a0, a2, a4, a6, a8;
    int a12, a16;
};
struct link_b {
    short b0, b2, b4, b6, b8;
    void *b12;
    int b16, b20;
};
struct link_c {
    int c0;
    short c4, c6, c8, c10;
    int c12;
    short c16, c18, c20;
    int c24, c28;
};
struct link_cfg {
    struct link_a *a;
    struct link_b *b;
    struct link_c *c;
    void *s12, *s16, *s20, *s24, *s28;
    int x32, z36, z40;
};

typedef struct {
    char pad[8];
    short state;
    char pad2[8];
    short error;
} LinkStatus;

extern NetMenuTimers net_menu_timers;
#define net_menu_timers (*(MenuTiming *)&net_menu_timers) /* this unit's view */
extern short net_menu_countdown[1];
extern signed char net_lobby_state, net_lobby_mode, net_lobby_phase, net_lobby_step;
extern unsigned char scene_state_mode1[];
extern signed char vmu_disconnect_poll_enabled;
extern signed char net_service_threads_active;
extern struct link_cfg network_link_config;
extern struct link_a network_link_config_a;
extern struct link_b network_link_config_b;
extern struct link_c network_link_config_c;
extern char modem_init_script[], modem_dial_script[], modem_dial_prefix[];
extern char network_link_host[];
extern char net_individual_id_hex[];
extern char modem_pulse_dial;
typedef struct {
    int flags;
    int pad4;
    char id[28];
    char name[16];
    char host[120];
    int v172, v176;
    char misc[48];
    char pad228[136];
    char id2[28];
    char name2[16];
    char host2[120];
    int v528, v532;
} UserRecord;
extern char *network_user_record;
#define network_user_record ((UserRecord *)network_user_record) /* this unit's view */
extern int network_dns_primary, network_dns_secondary;
extern char network_user_misc_text[];
extern char network_link_host_suffix[];
extern char network_user_dial_prefix[];
extern int net_session_active;
extern int network_access_session;
extern short net_lobby_wait_frames;
extern int network_link_wait_frames;
extern LinkStatus network_link_status;
extern signed char network_link_error_code;
extern void (*const network_setup_step_table[])(void);

extern void net_boot_request_exit(void);
extern void text_entry_session_open(int, int, void *, int, int);
extern int text_entry_session_tick(void);
extern void menu_dialog_open_message(int);
extern void menu_dialog_open_with_cursor(int, void *);
extern void menu_dialog_request_close(int);
extern void menu_spawn_diagonal_sprites(void);
extern short menu_buttons_held(int);
extern int menu_adjust_value_with_sound(unsigned char *, unsigned char, unsigned char);
extern short menu_buttons_pressed(int);
extern void vmu_poll_slot_disconnect(void);
extern void game_reset_flags_and_state(void);
extern void render_execute_frame_pass(void);
extern void font_text_queue_flush_draw(int);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(int, int, int);
extern void audio_play_player_sound(int, int);
extern void render_scene_pass_cycle_with_hooks(void);
extern void tcp_service_threads_start(void *);
extern void tcp_disp_init(int);
extern void tcp_disp_shutdown(int);
extern int access_session_initialize(void);
extern void access_session_set_pending_config(int, int, int, int, int, int);
extern short access_session_request_open(void *);
extern void access_session_request_kind2(void *);
extern char *strcpy(char *, const char *);
extern char *strncpy(char *, const char *, unsigned int);
extern unsigned int strlen(const char *);

extern unsigned char net_confirm_dialog_choice;
#define CHOICE net_confirm_dialog_choice
extern unsigned char network_link_user_name[18];

void network_setup_dispatch_step(void);

extern const char network_empty_text[];
extern const char network_id_dial_separator[];
extern const char network_id_dial_number[];
extern const char network_server_host_name[];
extern char network_dns_domain[];
extern unsigned int isp_user_field;
extern unsigned int isp_key_field;
extern unsigned int isp_nameserver_primary;
extern unsigned int isp_nameserver_backup;
extern unsigned int isp_line_field;
extern unsigned int isp_option_field;
extern void (*const network_dns_step_handlers[])(void);
extern void (*const network_id_dial_step_handlers[])(void);
extern unsigned char net_console_id[6];
#define net_console_id ((char *)net_console_id) /* this unit's view */
extern int net_lobby_socket;
extern short net_lobby_timeout_frames;
extern short net_lobby_keepalive_count;
extern signed char net_local_player_index;
extern signed char data_0c3054c4;
extern signed char net_lobby_result_code;
extern char *strcat(char *, const char *);
extern void access_session_read_active_config(void *, void *, void *, void *, void *, void *);
extern void net_dns_initialize(char *, unsigned int, unsigned int);
extern int syCfgGetIndividualID(char *);
extern void access_session_request_close(int);
extern void system_noop(void);
extern void access_session_wait_clear(void);
extern void tcp_service_threads_stop(void);
extern int network_socket_open(int, int, int);
extern void network_buffer_zero_bytes(void *, int);
extern short network_reverse_halfword_bytes(int);
extern struct hostent *access_stream_open_and_configure(const char *);
extern int network_socket_connect(int, void *, int);
extern int network_socket_close(int);
extern void vmu_save_flow_reset_state(void);
extern void save_profile_pack_buffer(void);
extern int vmu_save_flow_load_update(void);
extern void modem_serial_open_session(void);
extern void adxt_ramp_current_to_preset_zero(int, int);

struct hostent {
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};
struct sockaddr_in {
    short sin_family;
    unsigned short sin_port;
    char sin_addr[4];
    char sin_zero[8];
};

#define DNS_HOST_ORDER(v)                                                        \
    ((((v)&0xff00u) << 8) | (((v)&0xff0000u) >> 8) | (((v)&0xff000000u) >> 24) | \
     (((v)&0xffu) << 24))

void network_setup_render_frame(void)
{
    if (scene_state_mode1[0] != 99) {
        if (vmu_disconnect_poll_enabled)
            vmu_poll_slot_disconnect();
        render_execute_frame_pass();
        font_text_queue_flush_draw(1);
    }
    render_scene_pass_cycle_with_hooks();
}

void network_setup_tcp_disp_init(void)
{
    tcp_disp_init(0);
}

void network_setup_tcp_disp_shutdown(void)
{
    tcp_disp_shutdown(0);
}

void network_setup_start_service_threads(void)
{
    tcp_service_threads_start(network_setup_render_frame);
    net_lobby_mode++;
    net_lobby_phase = net_lobby_step = 0;
    net_service_threads_active = 1;
    network_setup_dispatch_step();
}

void network_setup_build_link_config(void)
{
    int i, j, n;

    network_link_config.a = &network_link_config_a;
    network_link_config.b = &network_link_config_b;
    network_link_config.c = &network_link_config_c;
    network_link_config.s12 = modem_init_script;
    network_link_config.s16 = modem_dial_script;
    network_link_config.s20 = network_link_host;
    network_link_config.s24 = net_individual_id_hex;
    network_link_config.s28 = network_link_user_name;
    network_link_config.z36 = 0;
    network_link_config.z40 = 0;
    network_link_config.a->a0 = 4;
    network_link_config.a->a2 = 0;
    network_link_config.a->a4 = 2;
    network_link_config.a->a8 = 0;
    network_link_config.a->a6 = 0;
    network_link_config.a->a12 = 0;
    network_link_config.a->a16 = 0;
    network_link_config.b->b2 = 0;
    network_link_config.b->b4 = 120;
    network_link_config.b->b6 = 0;
    network_link_config.b->b8 = 30;
    network_link_config.b->b12 = modem_dial_prefix;
    network_link_config.b->b16 = 0;
    network_link_config.b->b20 = 0;
    network_link_config.c->c10 = 1500;
    network_link_config.c->c12 = 0x12345678;
    network_link_config.c->c16 = 0;
    network_link_config.c->c18 = 0;
    network_link_config.c->c20 = 0;
    network_link_config.c->c8 = 4;
    network_link_config.c->c24 = 0;
    network_link_config.c->c28 = 0;
    if (network_user_record->flags & 0x100)
        network_link_config.b->b0 = modem_pulse_dial = 1;
    else
        network_link_config.b->b0 = modem_pulse_dial = 0;

    if (!(network_user_record->flags & 1)) {
        strcpy(network_link_host, network_user_record->host);
        strncpy(net_individual_id_hex, network_user_record->id, 28);
        net_individual_id_hex[28] = net_individual_id_hex[29] = 0;
        strncpy((char *)network_link_user_name, network_user_record->name, 16);
        network_link_user_name[16] = 0;
        network_dns_primary = network_user_record->v172;
        network_dns_secondary = network_user_record->v176;
    } else {
        strcpy(network_link_host, network_user_record->host2);
        strncpy(net_individual_id_hex, network_user_record->id2, 28);
        net_individual_id_hex[28] = net_individual_id_hex[29] = 0;
        strncpy((char *)network_link_user_name, network_user_record->name2, 16);
        network_link_user_name[16] = 0;
        network_dns_primary = network_user_record->v528;
        network_dns_secondary = network_user_record->v532;
    }
    strncpy(network_user_misc_text, network_user_record->misc, 48);

    n = strlen(network_link_host) - 1;
    while (n > 0) {
        if (network_link_host[n] == ',' || network_link_host[n] == ' ') {
            n++;
            break;
        }
        n--;
    }
    strcpy(network_link_host_suffix, network_link_host + n);

    network_user_dial_prefix[0] = 0;
    for (i = 0; i < 5; i++) {
        if ((unsigned char)network_user_record->host[i] == ',') {
            for (j = 0; j < i; j++)
                network_user_dial_prefix[j] = network_user_record->host[j];
            network_user_dial_prefix[i] = 0;
            break;
        }
    }
    net_lobby_phase++;
}

void network_setup_prompt_player_name(void)
{
    if (network_link_user_name[0] == 0) {
        menu_dialog_open_message(55);
        menu_spawn_diagonal_sprites();
        net_menu_countdown[0] = 20;
        screen_fade_in_start(0xff000000, 0, 20);
        text_entry_session_open(260, 276, network_link_user_name, 16, 130);
        net_lobby_phase++;
        net_lobby_step = 0;
    } else {
        net_lobby_phase = 5;
    }
}

void network_setup_poll_name_entry(void)
{
    short *countdown = net_menu_timers.countdown;
    if (*countdown) {
        *countdown = *countdown - 1;
        return;
    }
    if (text_entry_session_tick() == 1) {
        if (network_link_user_name[0]) {
            net_lobby_phase = 4;
            net_menu_timers.countdown[0] = 0;
            screen_fade_out_start(0xff000000, 0, 20);
            audio_play_player_sound(0, 3);
            return;
        }
    } else if (text_entry_session_tick() >= 0) {
        return;
    }
    net_lobby_phase++;
    net_lobby_step = 0;
    net_menu_timers.countdown[0] = 20;
    menu_dialog_request_close(55);
    net_menu_timers.countdown[0] = 12;
}

void menu_update_confirmation_flow(void)
{
    short *countdown = net_menu_timers.countdown;
    unsigned char *name;
    unsigned char *p;
    unsigned char *end;
    switch (net_lobby_step) {
    case 0:
        if (--*countdown > 0)
            break;
        net_lobby_step++;
        CHOICE = 0;
    case 1:
        menu_dialog_open_with_cursor(59, &CHOICE);
        net_menu_timers.countdown[0] = 32;
        net_lobby_step++;
        break;
    case 2:
        if (--*countdown > 0)
            break;
        net_lobby_step++;
    case 3:
        menu_adjust_value_with_sound(&CHOICE, 1, 2);
        if (menu_buttons_pressed(64)) {
            audio_play_player_sound(0, 4);
            net_lobby_step = 7;
            break;
        }
        if (!menu_buttons_pressed(257))
            break;
        net_menu_timers.countdown[0] = 16;
        if (CHOICE == 0)
            net_lobby_step = 6;
        else
            net_lobby_step = 4;
        audio_play_player_sound(0, 3);
        break;
    case 4:
        if (--*countdown > 0)
            break;
        net_menu_timers.countdown[0] = 12;
        menu_dialog_request_close(59);
        net_lobby_step++;
        break;
    case 5:
        if (--*countdown > 0)
            break;
        name = network_link_user_name;
        text_entry_session_open(260, 276, name, 16, 130);
        p = name;
        end = name + sizeof(network_link_user_name);
        goto check_name_end;
        do {
            *p = 0;
            p++;
        check_name_end:;
        } while (p < end);
        menu_dialog_open_message(55);
        net_menu_timers.countdown[0] = 30;
        net_lobby_phase = 2;
        net_lobby_step = 0;
        break;
    case 6:
        if (--*countdown > 0)
            break;
        net_lobby_step++;
    case 7:
        net_menu_timers.countdown[0] = 20;
        screen_fade_out_start(-1, 0, 20);
        net_lobby_step++;
    case 8:
        if (--net_menu_timers.countdown[0] > 0)
            break;
        net_lobby_step = 0;
        net_lobby_state = 0;
        net_lobby_mode = 0;
        net_lobby_phase = 0;
        net_lobby_step = 0;
        net_boot_request_exit();
        break;
    }
}

void menu_advance_after_confirmation_delay(void)
{
    if (20 > ++net_menu_countdown[0])
        return;
    ++net_lobby_phase;
}

void network_setup_open_access_session(void)
{
    net_session_active = 1;
    access_session_initialize();
    network_setup_tcp_disp_init();
    access_session_set_pending_config(0, 0, 0, 0, 0, 0);
    network_access_session = access_session_request_open(&network_link_config);
    net_lobby_mode++;
    net_lobby_phase = 0;
    net_lobby_step = 0;
    net_lobby_wait_frames = 100;
    game_reset_flags_and_state();
    menu_dialog_open_message(24);
    menu_spawn_diagonal_sprites();
    network_link_wait_frames = 0;
    net_menu_countdown[0] = 20;
    screen_fade_in_start(0xff000000, 0, 20);
}

void network_setup_dispatch_step(void)
{
    network_setup_step_table[net_lobby_phase]();
}

void network_setup_poll_open_timeout(void)
{
    net_session_active = 1;
    if (menu_buttons_held(0x8000))
        network_link_wait_frames++;
    else
        network_link_wait_frames = 0;
    if (network_link_wait_frames > 60)
        net_lobby_wait_frames = 0;
    if (--net_lobby_wait_frames < 0)
        net_lobby_mode++;
    else
        access_session_request_kind2(&network_link_status);
}

void network_setup_handle_link_status(void)
{
    net_session_active = 1;
    network_link_error_code = -8;
    if (network_link_status.state == 4) {
        net_lobby_mode++;
    } else {
        if (menu_buttons_held(0x8000))
            network_link_wait_frames++;
        else
            network_link_wait_frames = 0;
        if (network_link_wait_frames > 60)
            goto fail;
        if (network_link_status.state == 8 || network_link_status.state == 5) {
            switch (network_link_status.error) {
            case 2:
                network_link_error_code = -12;
                break;
            case 3:
                network_link_error_code = -14;
                break;
            case 6:
                network_link_error_code = -13;
                break;
            case 1:
            case 4:
            case 5:
            case 7:
            case 8:
            case 0:
            default:
                network_link_error_code = -8;
                break;
            }
        fail:
            net_lobby_state = 5;
            net_lobby_mode = 0;
        } else {
            net_lobby_mode = 2;
            net_lobby_wait_frames = 100;
        }
    }
}

void network_menu_prepare_dns(void)
{
    unsigned int value;

    net_session_active = 1;
    strcpy(network_dns_domain, network_empty_text);
    access_session_read_active_config(&isp_user_field, &isp_key_field, &isp_nameserver_primary,
                                      &isp_nameserver_backup, &isp_line_field, &isp_option_field);
    if ((value = isp_nameserver_primary) != 0)
        network_dns_primary = DNS_HOST_ORDER(value);
    if ((value = isp_nameserver_backup) != 0)
        network_dns_secondary = DNS_HOST_ORDER(value);
    net_dns_initialize(network_dns_domain, network_dns_primary, network_dns_secondary);
    net_lobby_state++;
    net_lobby_mode = 0;
    net_lobby_phase = 0;
    net_lobby_step = 0;
}

void network_menu_dispatch_dns_step(void)
{
    network_dns_step_handlers[net_lobby_mode]();
}

void network_menu_open_id_dial_session(void);

void network_menu_start_id_dial_flow(void)
{
    tcp_service_threads_start(network_setup_render_frame);
    game_reset_flags_and_state();
    menu_dialog_open_message(2);
    menu_spawn_diagonal_sprites();
    screen_fade_in_start(0xff000000, 0, 20);
    network_link_wait_frames = 0;
    net_lobby_mode++;
    net_service_threads_active = 1;
    network_menu_open_id_dial_session();
}

void network_menu_open_id_dial_session(void)
{
    struct link_a a;
    struct link_b b;
    struct link_c c;
    struct link_cfg cfg;
    int i, j;
    char id, hi, lo;

    cfg.a = &a;
    cfg.b = &b;
    cfg.c = &c;
    cfg.s12 = modem_init_script;
    cfg.s16 = modem_dial_script;
    cfg.s20 = network_link_host;
    cfg.s24 = net_individual_id_hex;
    cfg.s28 = network_link_user_name;
    cfg.z36 = 0;
    cfg.z40 = 0;
    cfg.a->a0 = 4;
    cfg.a->a2 = 0;
    cfg.a->a4 = 2;
    cfg.a->a8 = 0;
    cfg.a->a6 = 0;
    cfg.a->a12 = 0;
    cfg.a->a16 = 0;
    cfg.b->b2 = 0;
    cfg.b->b4 = 120;
    cfg.b->b6 = 0;
    cfg.b->b8 = 30;
    cfg.b->b12 = modem_dial_prefix;
    cfg.b->b16 = 0;
    cfg.b->b20 = 0;
    cfg.c->c10 = 1500;
    cfg.c->c12 = 0x12345678;
    cfg.c->c16 = 0;
    cfg.c->c18 = 0;
    cfg.c->c20 = 0;
    cfg.c->c8 = 4;
    cfg.c->c24 = 0;
    cfg.c->c28 = 0;
    if (network_user_record->flags & 0x100)
        cfg.b->b0 = 1;
    else
        cfg.b->b0 = 0;

    network_user_dial_prefix[0] = 0;
    for (i = 0; i < 5; i++) {
        if ((unsigned char)network_user_record->host[i] == ',') {
            for (j = 0; j < i; j++)
                network_user_dial_prefix[j] = network_user_record->host[j];
            network_user_dial_prefix[i] = 0;
            break;
        }
    }
    if (network_user_dial_prefix[0]) {
        strcpy(network_link_host, network_user_dial_prefix);
        strcat(network_link_host, network_id_dial_separator);
        strcat(network_link_host, network_id_dial_number);
    } else
        strcpy(network_link_host, network_id_dial_number);

    syCfgGetIndividualID(net_console_id);
    for (i = 0; i < 6; i++) {
        hi = ((id = net_console_id[i]) & 0xf0) >> 4;
        lo = id & 0x0f;
        if (hi < 10)
            hi += '0';
        else
            hi += 'A' - 10;
        net_individual_id_hex[i * 2] = hi;
        if (lo < 10)
            lo += '0';
        else
            lo += 'A' - 10;
        (&net_individual_id_hex[i * 2])[1] = lo;
    }
    net_individual_id_hex[i * 2] = 0;
    strcpy((char *)network_link_user_name, network_empty_text);

    access_session_initialize();
    network_setup_tcp_disp_init();
    access_session_set_pending_config(0, 0, 0, 0, 0, 0);
    network_access_session = access_session_request_open(&cfg);
    net_lobby_mode++;
    net_lobby_wait_frames = 100;
}

void network_menu_poll_id_dial_timeout(void)
{
    if (menu_buttons_held(0x8000))
        network_link_wait_frames++;
    else
        network_link_wait_frames = 0;
    if (network_link_wait_frames > 60)
        net_lobby_wait_frames = 0;
    if (--net_lobby_wait_frames < 0)
        net_lobby_mode++;
    else
        access_session_request_kind2(&network_link_status);
}

void network_menu_handle_id_dial_status(void)
{
    int state;

    network_link_error_code = -15;
    if (network_link_status.state == 4)
        goto fail;
    if (menu_buttons_held(0x8000))
        network_link_wait_frames++;
    else
        network_link_wait_frames = 0;
    if (network_link_wait_frames > 60)
        goto fail;
    state = network_link_status.state;
    if (state == 8 || state == 5) {
        if (network_link_status.error == 6) {
            net_lobby_mode++;
            net_lobby_step = 0;
            net_lobby_wait_frames = 60;
            screen_fade_out_start(0xff000000, 0, 20);
        } else {
        fail:
            net_lobby_state = 5;
            net_lobby_mode = 0;
        }
    } else {
        net_lobby_mode = 2;
        net_lobby_wait_frames = 100;
    }
}

int network_menu_teardown_session_step(void);

void network_menu_wait_id_dial_teardown(void)
{
    if (--net_lobby_wait_frames < 0) {
        if (network_menu_teardown_session_step()) {
            game_reset_flags_and_state();
            net_lobby_state = 1;
            net_lobby_mode = 0;
            net_lobby_phase = 0;
            net_lobby_step = 0;
        }
    }
}

void network_menu_dispatch_id_dial_step(void)
{
    net_session_active = 1;
    network_id_dial_step_handlers[net_lobby_mode]();
}

int network_menu_teardown_session_step(void)
{
    register int done = 0;

    net_session_active = 1;
    switch (net_lobby_step) {
    case 0:
        access_session_request_close(network_access_session);
        net_lobby_wait_frames = 100;
        net_lobby_step++;
        break;
    case 1:
        if (--net_lobby_wait_frames < 0)
            net_lobby_step++;
        break;
    case 2:
        access_session_request_kind2(&network_link_status);
        if (network_link_status.state == 0)
            net_lobby_step++;
        else {
            net_lobby_step = 1;
            net_lobby_wait_frames = 100;
        }
        break;
    case 3:
        system_noop();
        network_setup_tcp_disp_shutdown();
        access_session_wait_clear();
        tcp_service_threads_stop();
        done = 1;
        net_service_threads_active = 0;
        net_lobby_step = 0;
        break;
    }
    return done;
}

int network_menu_connect_server_socket(void)
{
    struct sockaddr_in addr;
    struct hostent *host;
    char *src, *dst;
    int n;

    if ((net_lobby_socket = network_socket_open(2, 1, 0)) < 0)
        return -1;
    network_buffer_zero_bytes(&addr, 16);
    addr.sin_family = 2;
    addr.sin_port = network_reverse_halfword_bytes(8888);
    if ((host = access_stream_open_and_configure(network_server_host_name)) == 0) {
        network_socket_close(net_lobby_socket);
        return -1;
    }
    src = host->h_addr_list[0];
    dst = addr.sin_addr;
    for (n = 4; n; n--)
        *dst++ = *src++;
    if (network_socket_connect(net_lobby_socket, &addr, 16) < 0) {
        network_socket_close(net_lobby_socket);
        return -1;
    }
    return 0;
}

void network_menu_dispatch_dns_thunk(void)
{
    network_menu_dispatch_dns_step();
}

void network_menu_connect_and_advance(void)
{
    if (network_menu_connect_server_socket() == -1)
        net_lobby_state = 5;
    else {
        net_lobby_state++;
        net_lobby_mode = 0;
        net_lobby_timeout_frames = 7200;
        net_lobby_keepalive_count = 1;
    }
}

void network_menu_dispatch_id_dial_thunk(void)
{
    network_menu_dispatch_id_dial_step();
}

void network_menu_update_reconnect_flow(void)
{
    int result;

    net_session_active = 1;
    switch (net_lobby_mode) {
    case 0:
        network_socket_close(net_lobby_socket);
        net_lobby_mode++;
        net_lobby_step = 0;
        net_lobby_wait_frames = 60;
        break;
    case 1:
        if (--net_lobby_wait_frames < 0)
            net_lobby_mode++;
        break;
    case 2:
        if (network_menu_teardown_session_step()) {
            net_lobby_mode++;
            net_lobby_phase = 0;
            net_lobby_step = 0;
            vmu_save_flow_reset_state();
            save_profile_pack_buffer();
        }
        break;
    case 3:
        result = vmu_save_flow_load_update();
        if (result) {
            if (result == 1) {
                net_lobby_mode++;
                menu_dialog_open_message(16);
                net_menu_countdown[0] = 32;
                break;
            }
            net_boot_request_exit();
            break;
        }
        break;
    case 4:
        if (--net_menu_countdown[0] <= 0)
            net_lobby_mode++;
        break;
    case 5:
        net_lobby_state = 8;
        net_lobby_step = 0;
        net_lobby_phase = 0;
        net_lobby_mode = 0;
        if (net_local_player_index)
            data_0c3054c4 = 1;
        else
            data_0c3054c4 = 0;
        modem_serial_open_session();
        adxt_ramp_current_to_preset_zero(30, 0);
        break;
    }
}

void network_menu_update_error_teardown(void)
{
    signed char step = net_lobby_mode;

    if (!step) {
        network_socket_close(net_lobby_socket);
        net_lobby_wait_frames = 60;
        net_lobby_mode++;
        net_lobby_step = 0;
    } else if (step == 1) {
        if (--net_lobby_wait_frames < 0)
            net_lobby_mode++;
    } else if (network_menu_teardown_session_step()) {
        net_lobby_state = 15;
        net_lobby_result_code = network_link_error_code;
    }
}
