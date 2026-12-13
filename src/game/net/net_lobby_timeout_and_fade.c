/* @unit 0c028494-0c028600 @fill 00 -extra=a=400 */
#include "ps2_net.h"
typedef NetMenuTimers FadeState;
extern FadeState net_menu_timers;
extern signed char net_lobby_state, net_lobby_mode, net_lobby_phase, net_lobby_step;
extern int net_lobby_socket;
extern int net_match_phase;
extern short net_lobby_wait_frames;
extern signed char profile_flag_0c30efa5;
extern short net_report_matches, net_report_wins, net_report_losses;
extern signed char net_report_draws;
#define net_report_draws (*(short *)&net_report_draws) /* this unit's view */
extern int net_report_score;
extern char net_report_details[10];
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *, signed char *, signed char *);
extern void network_profile_command_handle(signed char *, signed char *, signed char *);
extern void adxt_ramp_current_to_preset_zero(int, int);
extern int network_socket_write(int, const signed char *, int);
extern void save_profile_copy_records_out(void);
extern void screen_fade_out_start(unsigned int, int, int);

void net_lobby_countdown_disconnect(void)
{
    signed char command;
    signed char size;
    signed char type;
    signed char packet[128];
    char *base;
    char *message;
    char *end;
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &size, &type);
        network_profile_command_handle(&command, &size, &type);
    }
    {
        register short *timer = &net_lobby_wait_frames;
        if ((*timer -= 1) >= 0)
            return;
        if (net_match_phase)
            net_match_phase = 0;
        adxt_ramp_current_to_preset_zero(30, 0);
        profile_flag_0c30efa5 = 0;
        net_lobby_state = 4;
        net_lobby_mode = net_lobby_phase = net_lobby_step = 0;
        packet[0] = 127;
        packet[1] = 3;
        packet[2] = 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_report_matches = (net_report_wins = (net_report_losses = (net_report_draws = 0)));
        net_report_score = 0;
        base = net_report_details;
        message = base;
        end = base + 10;
        do {
            *message = 0;
            message++;
        } while (message < end);
        save_profile_copy_records_out();
    }
}

void net_lobby_fade_transition_tick(void)
{
    char pad[128];
    FadeState *fade = &net_menu_timers;
    if ((++fade->timer) == 16)
        screen_fade_out_start(0xff000000, 0, 20);
    if (!(fade->timer >= ((short)36)))
        return;
    net_lobby_mode = 1;
    net_lobby_phase = 0;
    net_lobby_step = 0;
    fade->timer = 0;
}
