/* @unit 0c024208-0c024484 @fill 00 -extra=a=400 */
#include "ps2_net.h"
extern signed char net_lobby_step, net_lobby_phase, net_entry_kind;
extern signed char net_lobby_mode[];
extern int net_lobby_socket;
extern short net_menu_countdown[];
#define SUMMARY_TICKS net_menu_countdown[0]
extern NetMenuTimers net_menu_timers;

int net_control_socket_poll_ready(void);
void net_control_packet_dispatch(signed char *, unsigned char *, signed char *);
void network_profile_command_handle(signed char *, unsigned char *, signed char *);
void menu_dialog_open_message(int);
void play_time_overlay_spawn(void);
void menu_spawn_diagonal_sprites(void);
void game_reset_flags_and_state(void);
void screen_fade_in_start(unsigned, int, int);
void screen_fade_out_start(unsigned, int, int);
int pad_confirm_pressed_alt(void);
int pad_cancel_pressed_alt(void);
void audio_play_player_sound(int, int);
int network_socket_write(int, void *, int);
void menu_currency_secondary_sprites_init(void);
void menu_currency_summary_draw(void);

#define POLL_COMMAND()                                                \
    do {                                                              \
        if (net_control_socket_poll_ready()) {                        \
            net_control_packet_dispatch(&command, &length, &type);    \
            network_profile_command_handle(&command, &length, &type); \
        }                                                             \
    } while (0)

void net_lobby_confirm_prompt_tick(void)
{
    signed char packet[128];
    signed char *packet_length;
    signed char command, type;
    unsigned char length;
    NetMenuTimers *timer;
    short *count;
    signed char *phase;
    int sound;

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        network_profile_command_handle(&command, &length, &type);
    }
    timer = &net_menu_timers;
    phase = &net_lobby_step;
    if (0U)
        *phase = 0;
    count = &timer->timer;
    if (0U)
        count = 0;
    switch (*phase) {
    case 0:
        ++(*phase);
        menu_dialog_open_message(77);
        menu_spawn_diagonal_sprites();
        timer->timer = 0;
        screen_fade_in_start(0xff000000, 0, 20);
        break;
    case 1:
        if (++*count < 52)
            return;
        ++(*phase);
        timer->timer = 300;
        break;
    case 2:
        if (--timer->timer < 0 || pad_confirm_pressed_alt()) {
            ++(*phase);
            timer->timer = 0;
            sound = 3;
        } else if (pad_cancel_pressed_alt()) {
            (*phase) = 5;
            timer->timer = 20;
            sound = 4;
        } else {
            break;
        }
        audio_play_player_sound(0, sound);
        screen_fade_out_start(0xff000000, 0, 20);
        break;
    case 3:
        if (++*count < 20)
            return;
        game_reset_flags_and_state();
        packet[0] = 'p';
        *(packet_length = &packet[1]) = 4;
        packet[2] = 5;
        packet[3] = net_entry_kind + 1;
        network_socket_write(net_lobby_socket, packet, *packet_length);
        net_lobby_phase = 6;
        (*phase) = 0;
        break;
    case 5:
        if (--*count > 0)
            return;
        net_lobby_mode[0] = 13;
        net_lobby_phase = 0;
        (*phase) = 0;
        break;
    }
    if (0U) {
        *phase = *phase;
        *phase = *phase + 1;
    }
}

void net_lobby_advance_and_refresh(void)
{
    net_lobby_phase++;
    play_time_overlay_spawn();
}

void net_lobby_currency_transition_begin(void)
{
    signed char command, type;
    unsigned char length;
    net_lobby_phase++;
    game_reset_flags_and_state();
    screen_fade_in_start(0xff000000, 0, 20);
    SUMMARY_TICKS = 22;
    menu_currency_secondary_sprites_init();
    POLL_COMMAND();
}

void net_lobby_currency_transition_tick(void)
{
    signed char command, type;
    unsigned char length;
    menu_currency_summary_draw();
    if (--SUMMARY_TICKS < 2)
        net_lobby_phase++;
    POLL_COMMAND();
}
