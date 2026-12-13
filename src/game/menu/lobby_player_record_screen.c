/* @unit 0c029fac-0c02a6b8 @fill 00 -extra=a=400 */
#include "ps2_types.h"
#include "ps2_net.h"
typedef struct {
    char pad0[20];
    signed char state;
    char pad21[6];
    signed char flag27;
    short timer;
    char pad30[4];
    short val34;
    char pad36[4];
    float x;
    float y;
} PanelTask;

extern void font_text_set_palette(int);
extern void font_text_queue_append_string(float, float, float, char *);
extern void font_ascii_to_sjis_string(char *, char *);
extern int runtime_sprintf(char *, const char *, ...);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);
extern void menu_sprite_idle_color_pulse(PanelTask *);
extern short menu_buttons_pressed(int);
extern signed char menu_tick_sprite_scale_pulse(PanelTask *);
extern void game_reset_flags_and_state(void);
extern void *menu_sprite_spawn_with_callback(int, void *);
extern void menu_spawn_glyph_pair(signed char, float, float);
extern void menu_spawn_diagonal_sprites(void);
extern void screen_fade_in_start(int, int, int);
extern void play_time_overlay_spawn(void);
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *, unsigned char *, signed char *);
extern void network_profile_command_handle(signed char *, unsigned char *, signed char *);

extern char net_profile_name[];
extern char net_profile_code[];
extern unsigned int net_ranking_position;
extern short net_profile_wins, net_profile_losses, net_profile_draws;
extern short net_session_wins, net_session_losses, net_session_draws;
extern int net_money_monthly_usage, net_money_monthly_limit;
extern unsigned int net_profile_play_time;
extern signed char net_profile_rank;
extern signed char net_lobby_phase, net_lobby_step;
extern signed char menu_choice_panel_active, menu_dialog_open;
extern short net_menu_countdown[1];
extern NetMenuTimers net_menu_timers;
extern char lobby_record_number_format[];
extern char lobby_record_rank_label[], lobby_record_players_label[], lobby_record_battle_label[],
    lobby_record_max_count_text[];
extern char lobby_record_win_label[], lobby_record_loss_label[];
extern const char lobby_record_max_score_text[], lobby_record_score_format[];
extern char lobby_record_yen_slash_label[], lobby_record_yen_label[];
extern const char lobby_record_minutes_format[];
extern char lobby_record_minutes_label[];
extern const char lobby_record_seconds_format[];
extern char lobby_record_seconds_label[], lobby_record_max_minutes_text[],
    lobby_record_max_seconds_text[];

void lobby_player_record_draw(void)
{
    char converted[32];
    char raw[32];
    register char *rp;
    char *cp;
    register unsigned int width;
    register unsigned int minutes;
    register float y;
    int *mine;
    register int *theirs;
    int score;
    char *str;
    float x0, x1, x2;

    font_text_set_palette(12);
    width = strlen(net_profile_name);
    y = 115.0f;
    font_text_queue_append_string((float)(195 - width * 12 / 2), y, 639.0f, net_profile_name);
    font_text_set_palette(12);
    cp = converted;
    font_ascii_to_sjis_string(net_profile_code, cp);
    font_text_queue_append_string(405.0f, y, 639.0f, cp);

    font_text_set_palette(9);
    runtime_sprintf(rp = raw, lobby_record_number_format, (unsigned short)net_ranking_position);
    font_ascii_to_sjis_string(rp, cp);
    font_text_queue_append_string(55.0f, 198.0f, 639.0f, cp);
    font_text_set_palette(0);
    font_text_queue_append_string(175.0f, 198.0f, 639.0f, lobby_record_rank_label);
    runtime_sprintf(rp, lobby_record_number_format,
                    (unsigned short)((int)net_ranking_position >> 16));
    font_ascii_to_sjis_string(rp, cp);
    font_text_queue_append_string(223.0f, 198.0f, 639.0f, cp);
    font_text_queue_append_string(343.0f, 198.0f, 639.0f, lobby_record_players_label);

    font_text_set_palette(9);
    if ((unsigned int)(net_profile_wins + net_profile_losses + net_profile_draws) < 100000) {
        runtime_sprintf(rp, lobby_record_number_format,
                        (unsigned int)(net_profile_wins + net_profile_losses + net_profile_draws));
        font_ascii_to_sjis_string(rp, cp);
        font_text_queue_append_string(135.0f, 238.0f, 639.0f, cp);
        font_text_set_palette(0);
        font_text_queue_append_string(255.0f, 238.0f, 639.0f, lobby_record_battle_label);
    } else {
        font_text_queue_append_string(135.0f, 238.0f, 639.0f, lobby_record_max_count_text);
        font_text_set_palette(0);
        font_text_queue_append_string(255.0f, 238.0f, 639.0f, lobby_record_battle_label);
    }
    font_text_set_palette(9);
    runtime_sprintf(rp, lobby_record_number_format, (unsigned short)net_profile_wins);
    font_ascii_to_sjis_string(rp, cp);
    font_text_queue_append_string(288.0f, 238.0f, 639.0f, cp);
    font_text_set_palette(0);
    font_text_queue_append_string(408.0f, 238.0f, 639.0f, lobby_record_win_label);
    font_text_set_palette(9);
    runtime_sprintf(rp, lobby_record_number_format, (unsigned short)net_profile_losses);
    font_ascii_to_sjis_string(rp, cp);
    font_text_queue_append_string(441.0f, 238.0f, 639.0f, cp);
    font_text_set_palette(0);
    font_text_queue_append_string(561.0f, 238.0f, 639.0f, lobby_record_loss_label);

    font_text_set_palette(9);
    if ((unsigned int)(net_session_wins + net_session_losses + net_session_draws) < 100000) {
        runtime_sprintf(rp, lobby_record_number_format,
                        (unsigned int)(net_session_wins + net_session_losses + net_session_draws));
        font_ascii_to_sjis_string(rp, cp);
        font_text_queue_append_string(135.0f, 278.0f, 639.0f, cp);
        font_text_set_palette(0);
        font_text_queue_append_string(255.0f, 278.0f, 639.0f, lobby_record_battle_label);
    } else {
        font_text_queue_append_string(135.0f, 278.0f, 639.0f, lobby_record_max_count_text);
        font_text_set_palette(0);
        font_text_queue_append_string(255.0f, 278.0f, 639.0f, lobby_record_battle_label);
    }
    font_text_set_palette(9);
    runtime_sprintf(rp, lobby_record_number_format, (unsigned short)net_session_wins);
    font_ascii_to_sjis_string(rp, cp);
    font_text_queue_append_string(288.0f, 278.0f, 639.0f, cp);
    font_text_set_palette(0);
    font_text_queue_append_string(408.0f, 278.0f, 639.0f, lobby_record_win_label);
    font_text_set_palette(9);
    runtime_sprintf(rp, lobby_record_number_format, (unsigned short)net_session_losses);
    font_ascii_to_sjis_string(rp, cp);
    font_text_queue_append_string(441.0f, 278.0f, 639.0f, cp);
    font_text_set_palette(0);
    font_text_queue_append_string(561.0f, 278.0f, 639.0f, lobby_record_loss_label);

    mine = &net_money_monthly_usage;
    theirs = &net_money_monthly_limit;
    font_text_set_palette(*mine < *theirs ? 12 : 9);
    score = *mine;
    if (score > 99999999)
        strcpy(rp, lobby_record_max_score_text);
    else
        runtime_sprintf(rp, lobby_record_score_format, (unsigned int)score);
    y = 358.0f;
    font_text_queue_append_string(103.0f, y, 639.0f, rp);
    font_text_set_palette(*mine < *theirs ? 0 : 9);
    font_text_queue_append_string(199.0f, y, 639.0f, lobby_record_yen_slash_label);
    if (*theirs > 99999999)
        strcpy(rp, lobby_record_max_score_text);
    else
        runtime_sprintf(rp, lobby_record_score_format, *theirs);
    font_text_queue_append_string(247.0f, y, 639.0f, rp);
    font_text_queue_append_string(343.0f, y, 639.0f, lobby_record_yen_label);

    minutes = net_profile_play_time / 60;
    x0 = 415.0f;
    x1 = 487.0f;
    x2 = 511.0f;
    if (minutes < 100000) {
        runtime_sprintf(cp, lobby_record_minutes_format, minutes);
        font_text_queue_append_string(x0, y, 639.0f, cp);
        font_text_queue_append_string(x1, y, 639.0f, lobby_record_minutes_label);
        runtime_sprintf(cp, lobby_record_seconds_format, net_profile_play_time % 60);
        str = cp;
        font_text_queue_append_string(x2, y, 639.0f, str);
        font_text_queue_append_string(535.0f, y, 639.0f, lobby_record_seconds_label);
    } else {
        font_text_queue_append_string(x0, y, 639.0f, lobby_record_max_minutes_text);
        font_text_queue_append_string(x1, y, 639.0f, lobby_record_minutes_label);
        str = lobby_record_max_seconds_text;
        font_text_queue_append_string(x2, y, 639.0f, str);
        font_text_queue_append_string(535.0f, y, 639.0f, lobby_record_seconds_label);
    }
}
void lobby_player_record_panel_update(PanelTask *task)
{
    switch (task->state) {
    case 0:
        task->state++;
        task->x = 140.0f;
        task->y = -190.0f;
        task->timer = 22;
        break;
    case 1:
        menu_sprite_idle_color_pulse(task);
        if (--task->timer != 0)
            break;
        task->state++;
        break;
    case 2:
        menu_sprite_idle_color_pulse(task);
        if (menu_buttons_pressed(257) && !menu_choice_panel_active && !menu_dialog_open) {
            task->state++;
            task->flag27 = 0;
            task->val34 = 0;
        }
        break;
    case 3:
        if (menu_tick_sprite_scale_pulse(task))
            task->state++;
        break;
    }
}

void lobby_player_record_enter(void)
{
    net_lobby_phase++;
    game_reset_flags_and_state();
    menu_sprite_spawn_with_callback(19, lobby_player_record_draw);
    menu_sprite_spawn_with_callback(26, lobby_player_record_panel_update);
    menu_spawn_glyph_pair(net_profile_rank, 200.0f, 45.0f);
    menu_spawn_diagonal_sprites();
    screen_fade_in_start(0xff000000, 0, 20);
    net_menu_countdown[0] = 20;
    play_time_overlay_spawn();
}

void lobby_player_record_tick(void)
{
    signed char command;
    unsigned char length;
    signed char type;

    if (--net_menu_timers.timer < 0) {
        net_menu_timers.timer = 0;
        net_lobby_phase++;
        net_lobby_step = 0;
    }
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        network_profile_command_handle(&command, &length, &type);
    }
}
