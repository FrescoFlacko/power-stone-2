/* @unit 0c01a3a4-0c01b248 @fill 00 -extra=a=400 */
#include "ps2_effect.h"
#include "ps2_math.h"
typedef struct {
    int enabled;
    char rest[36];
} ControllerSlot;
typedef void (*EffectCallback)(EffectObject *);

extern short menu_buttons_pressed(int mask);
extern void menu_sprite_release(EffectObject *object);
extern EffectObject *menu_sprite_spawn_with_callback(int id, void *callback);
extern float math_sin_angle16(int angle);
extern float math_cos_angle16(int angle);
extern void audio_play_player_sound(int bank, int sound);
extern void adxt_ramp_current_to_preset_zero(int, int);
extern void adxt_ramp_preset_zero_to_one(int, int);
extern unsigned int strlen(const char *);
extern char *strncpy(char *, const char *, unsigned int);
extern void font_text_set_palette(int color);
extern void font_text_queue_append_string(float x, float y, float z, char *text);
extern int runtime_sprintf(char *destination, const char *format, ...);
extern void game_reset_flags_and_state(void);
extern void screen_fade_clear(void);
extern void menu_spawn_diagonal_sprites(void);
extern void play_time_overlay_spawn(void);
extern void resource_scene_bank_dispatch(int);
extern void net_result_banner_sprite_tick(EffectObject *p);
extern void menu_side_confirm_marker_tick(EffectObject *p);

extern signed char net_remote_entry_kind, net_remote_option_flag;
extern signed char net_lobby_confirm_choice, net_lobby_confirm_timed_out, net_lobby_confirm_active;
extern ControllerSlot request_settings[];
extern signed char profile_flag_0c30efa5;
extern char net_peer_name[], net_opponent_message[], net_profile_name[];
extern signed char menu_choice_panel_active;
extern short menu_choice_panel_result;
extern signed char menu_dialog_close_request, menu_dialog_open, text_entry_session_active;
extern signed char net_entry_kind, net_local_option_flag, net_local_player_index;
extern signed char net_peer_rank, net_profile_rank;
extern short net_profile_wins;
extern short net_profile_losses;
extern short net_profile_draws;
extern unsigned short net_peer_wins, net_peer_losses, net_peer_draws;
extern const float result_score_card_sprite_positions[][2], result_rank_icon_positions[][2],
    result_score_name_positions[][2];
extern const float result_score_rank_label_positions[][2], result_score_text_positions[][2],
    result_score_cpu_label_positions[][2];
extern const float result_score_card_positions[][2], result_score_no_entry_label_positions[][2],
    result_decoration_positions[][2];
extern const signed char result_score_panel_kinds[][4];
extern const short result_rank_icon_glyphs[][2];
extern const short result_screen_panel_sprites[][4];
extern const char result_rank_label_text[];
extern char vs_score_card_record_format[];
extern char result_side_suffix_text[];
extern char vs_score_card_second_player_label[];
extern char vs_score_card_cpu_label[];
extern char vs_score_card_no_entry_label[];

void opponent_message_prompt_tick(EffectObject *p);
void opponent_message_window_tick(EffectObject *p);
void opponent_message_scene_start(void);
void result_sprite_noop_tick(void);
void result_winner_marker_tick(EffectObject *p);
void result_rank_icon_tick(EffectObject *p);
void result_rank_icons_spawn(signed char side);
void result_score_panel_tick(EffectObject *p);
void result_screen_spawn(void);
void result_decoration_pulse_tick(EffectObject *p);

void opponent_message_prompt_tick(EffectObject *p)
{
    switch (p->phase) {
    case 0:
        if (net_remote_entry_kind == 2) {
            if (request_settings[1].enabled)
                p->visible = 0;
            else
                p->visible = 1;
        }
        if (menu_buttons_pressed(0x101) && net_lobby_confirm_active) {
            if (!net_lobby_confirm_choice && net_remote_entry_kind != 3) {
                ++p->phase;
                p->mode = 1;
                return;
            }
        } else if (!net_lobby_confirm_timed_out)
            return;
        ++p->phase;
        p->mode = 0;
        p->frame = 16;
        break;
    case 1:
        if (net_remote_entry_kind == 2) {
            if (request_settings[1].enabled)
                p->visible = 0;
            else
                p->visible = 1;
        }
        if (p->mode)
            break;
        if (--p->frame)
            break;
        ++p->phase;
        p->flags |= 16;
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
        p->frame = 8;
    case 4:
        if (net_remote_entry_kind == 2) {
            if (request_settings[1].enabled)
                p->visible = 1;
            else
                p->visible = 0;
        }
        --p->frame;
        p->scale.x = -math_cos_angle16(p->frame << 11) + 1.0f;
        if (p->frame)
            break;
        ++p->phase;
    default:
        menu_sprite_release(p);
        break;
    }
}

void opponent_message_window_tick(EffectObject *p)
{
    EffectObject *child;
    char line[40];

    switch (p->phase) {
    case 0:
        ++p->phase;
        p->flags |= 0x210;
        p->scale.x = p->scale.y = 0.02f;
        p->color.z = 0.0f;
        p->color.y = 0.0f;
        p->color.x = 0.0f;
        p->frame = 92;
        adxt_ramp_current_to_preset_zero(1, 0);
        profile_flag_0c30efa5 = 0;
    case 1:
        --p->frame;
        p->scale.x = -math_sin_angle16(p->frame * 534) + 1.0f;
        p->scale.y = -math_sin_angle16(p->frame * 534) + 1.0f;
        p->color.x = p->color.y = p->color.z = -math_sin_angle16(p->frame * 534) + 1.0f;
        p->rotation_z = p->frame * 6144;
        if (p->frame)
            break;
        ++p->phase;
        p->flags &= 0xfdef;
        audio_play_player_sound(0, 34);
        child = menu_sprite_spawn_with_callback(net_remote_entry_kind + 22,
                                                net_result_banner_sprite_tick);
        child->position.x = 0.0f;
        child->position.y = -68.0f;
        child->position.z = 5.0f;
        menu_sprite_spawn_with_callback(27, menu_side_confirm_marker_tick);
        if (net_remote_entry_kind == 2) {
            child = menu_sprite_spawn_with_callback(21, net_result_banner_sprite_tick);
            child->position.x = 0.0f;
            child->position.y = -98.0f;
            menu_sprite_spawn_with_callback(62, opponent_message_prompt_tick);
        }
    case 2:
        if (net_remote_entry_kind == 2) {
            if (request_settings[1].enabled)
                p->visible = 1;
            else
                p->visible = 0;
        }
        if (menu_buttons_pressed(0x101) && net_lobby_confirm_active) {
            if (!net_lobby_confirm_choice && net_remote_entry_kind != 3) {
                ++p->phase;
                p->mode = 1;
                adxt_ramp_preset_zero_to_one(30, 1);
                profile_flag_0c30efa5 = 1;
            } else {
                ++p->phase;
                p->mode = 0;
                p->frame = 16;
                adxt_ramp_preset_zero_to_one(30, 1);
            }
        } else if (net_lobby_confirm_timed_out) {
            ++p->phase;
            p->mode = 0;
            p->frame = 16;
        }
        {
            unsigned char length;
            unsigned char count;
            unsigned char i;
            char *src;
            int y;

            length = strlen(net_peer_name);
            font_text_set_palette(12);
            font_text_queue_append_string(320 - length * 24 / 2 / 2, 140.0f, 2.0f, net_peer_name);
            font_text_set_palette(0);
            count = strlen(net_opponent_message);
            if (count > 48)
                count = 48;
            for (i = 0, y = 204, src = net_opponent_message; i * 24 < count;
                 i++, y = y + 24, src += 24) {
                strncpy(line, src, 24);
                line[24] = 0;
                font_text_queue_append_string(176.0f, y, 2.0f, line);
            }
        }
        break;
    case 3:
        if (net_remote_entry_kind == 2) {
            if (request_settings[1].enabled)
                p->visible = 1;
            else
                p->visible = 0;
        }
        {
            unsigned char length;
            unsigned char count;
            unsigned char i;
            char *src;
            int y;

            length = strlen(net_peer_name);
            font_text_set_palette(12);
            font_text_queue_append_string(320 - length * 24 / 2 / 2, 140.0f, 2.0f, net_peer_name);
            font_text_set_palette(0);
            count = strlen(net_opponent_message);
            if (count > 48)
                count = 48;
            for (i = 0, y = 204, src = net_opponent_message; i * 24 < count;
                 i++, y = y + 24, src = src + 24) {
                strncpy(line, src, 24);
                line[24] = 0;
                font_text_queue_append_string(176.0f, y, 2.0f, line);
            }
        }
        if (p->mode)
            break;
        if (--p->frame)
            break;
        ++p->phase;
        p->flags |= 16;
        p->scale.y = p->scale.z = 1.0f;
        p->scale.x = 1.0f;
        p->frame = 8;
        profile_flag_0c30efa5 = 1;
    case 4:
        if (net_remote_entry_kind == 2) {
            if (request_settings[1].enabled)
                p->visible = 1;
            else
                p->visible = 0;
        }
        --p->frame;
        p->scale.x = -math_cos_angle16(p->frame << 11) + 1.0f;
        if (p->frame)
            break;
        ++p->phase;
    default:
        menu_sprite_release(p);
        break;
    }
}

void opponent_message_scene_start(void)
{
    game_reset_flags_and_state();
    screen_fade_clear();
    menu_choice_panel_active = 0;
    menu_choice_panel_result = 0;
    menu_dialog_close_request = -1;
    text_entry_session_active = 0;
    menu_dialog_open = 0;
    net_lobby_confirm_active = 0;
    menu_sprite_spawn_with_callback(20, opponent_message_window_tick);
    menu_spawn_diagonal_sprites();
    play_time_overlay_spawn();
}

void result_sprite_noop_tick(void)
{
}

void result_winner_marker_tick(EffectObject *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
        if (net_entry_kind < 2 || ((net_entry_kind == 3) & !net_local_option_flag)) {
            p->flags |= 0x410;
            p->scale.x = p->scale.z = 1.0f;
            p->scale.y = 0.47f;
            p->position.y = 84.0f;
        } else {
            p->flags |= 0x400;
            p->position.y = -2.0f;
        }
    case 1:
        p->position.x = !net_local_player_index ? -155.0f : 155.0f;
        ++p->frame;
        p->opacity = 0.5f * math_sin_angle16(p->frame << 11) + 0.5f;
        break;
    }
}

void result_rank_icon_tick(EffectObject *p)
{
    signed char n;

    if (!net_local_player_index) {
        if (!p->variant)
            n = net_profile_rank;
        else
            n = net_peer_rank;
    } else {
        if (!p->variant)
            n = net_peer_rank;
        else
            n = net_profile_rank;
    }
    if (p->pad18[2] != n) {
        if (!p->kind)
            result_rank_icons_spawn(p->variant);
        menu_sprite_release(p);
    }
}

void result_rank_icons_spawn(signed char side)
{
    EffectObject *child;
    signed char n;

    if (!net_local_player_index) {
        if (!side)
            n = net_profile_rank;
        else
            n = net_peer_rank;
    } else {
        if (!side)
            n = net_peer_rank;
        else
            n = net_profile_rank;
    }
    if (n > 36)
        n = 36;
    child = menu_sprite_spawn_with_callback(result_rank_icon_glyphs[n][0], result_rank_icon_tick);
    child->position.x = result_rank_icon_positions[side][0];
    child->position.y = result_rank_icon_positions[side][1];
    child->variant = side;
    child->kind = 0;
    child->pad18[2] = n;
    if (result_rank_icon_glyphs[n][1]) {
        child =
            menu_sprite_spawn_with_callback(result_rank_icon_glyphs[n][1], result_rank_icon_tick);
        child->position.x = result_rank_icon_positions[side][0] + 40.0f;
        child->variant = side;
        child->kind = 1;
        child->pad18[2] = n;
        if (result_rank_icon_glyphs[n][1] == 41)
            child->position.y = result_rank_icon_positions[side][1] + 10.0f;
        else
            child->position.y = result_rank_icon_positions[side][1] + -10.0f;
    }
}

void result_score_panel_tick(EffectObject *p)
{
    char *names[2];
    unsigned short score[2], extra[2], total[2], bonus[2];
    char text[40];
    signed char enabled[2];
    signed char i;
    unsigned short len;

    if (!net_local_player_index) {
        names[0] = net_profile_name;
        names[1] = net_peer_name;
        score[0] = net_profile_wins;
        score[1] = net_peer_wins;
        extra[0] = net_profile_losses;
        extra[1] = net_peer_losses;
        bonus[0] = net_profile_draws;
        bonus[1] = net_peer_draws;
        enabled[0] = net_local_option_flag;
        enabled[1] = net_remote_option_flag;
    } else {
        names[1] = net_profile_name;
        names[0] = net_peer_name;
        score[1] = net_profile_wins;
        score[0] = net_peer_wins;
        extra[1] = net_profile_losses;
        extra[0] = net_peer_losses;
        bonus[1] = net_profile_draws;
        bonus[0] = net_peer_draws;
        enabled[1] = net_local_option_flag;
        enabled[0] = net_remote_option_flag;
    }
    for (i = 0; i < 2; i++) {
        total[i] = score[i] + extra[i] + bonus[i];
        if (total[i] > 9999)
            total[i] = 9999;
        if (score[i] > 9999)
            score[i] = 9999;
        if (extra[i] > 9999)
            extra[i] = 9999;
    }
    switch (p->phase) {
    case 0:
        ++p->phase;
        p->position.x = result_score_card_sprite_positions[p->variant][0];
        p->position.y = result_score_card_sprite_positions[p->variant][1];
        p->kind = result_score_panel_kinds[net_entry_kind][p->variant];
    case 1:
        switch (p->kind) {
        case 0:
        case 1:
            len = strlen(names[p->kind]);
            font_text_set_palette(12);
            font_text_queue_append_string(
                result_score_name_positions[p->variant][0] - len / 2 * 24 / 2,
                result_score_name_positions[p->variant][1], 637.0f, names[p->kind]);
            font_text_set_palette(0);
            font_text_queue_append_string(result_score_rank_label_positions[p->variant][0],
                                          result_score_rank_label_positions[p->variant][1], 637.0f,
                                          (char *)result_rank_label_text);
            runtime_sprintf(text, vs_score_card_record_format, total[p->kind], score[p->kind],
                            extra[p->kind]);
            font_text_queue_append_string(result_score_text_positions[p->variant][0],
                                          result_score_text_positions[p->variant][1], 637.0f, text);
            break;
        case 2:
        case 3:
            len = strlen(names[p->kind - 2]);
            font_text_set_palette(12);
            font_text_queue_append_string(
                result_score_card_positions[p->variant][0] - len / 2 * 24 / 2,
                result_score_card_positions[p->variant][1], 637.0f, names[p->kind - 2]);
            font_text_set_palette(0);
            font_text_queue_append_string(result_score_card_positions[p->variant][0] + -48.0f,
                                          result_score_card_positions[p->variant][1] + 36.0f,
                                          637.0f, (char *)result_side_suffix_text);
            font_text_queue_append_string(result_score_card_positions[p->variant][0] + -108.0f,
                                          result_score_card_positions[p->variant][1] + 72.0f,
                                          637.0f, (char *)vs_score_card_second_player_label);
            break;
        case 4:
        case 5:
            if (enabled[p->kind - 4]) {
                len = strlen(names[p->kind - 4]);
                font_text_set_palette(12);
                font_text_queue_append_string(
                    result_score_card_positions[p->variant][0] - len / 2 * 24 / 2,
                    result_score_card_positions[p->variant][1], 637.0f, names[p->kind - 4]);
                font_text_set_palette(0);
                font_text_queue_append_string(result_score_card_positions[p->variant][0] + -48.0f,
                                              result_score_card_positions[p->variant][1] + 36.0f,
                                              637.0f, (char *)result_side_suffix_text);
                font_text_queue_append_string(result_score_card_positions[p->variant][0] + -108.0f,
                                              result_score_card_positions[p->variant][1] + 72.0f,
                                              637.0f, (char *)vs_score_card_second_player_label);
                break;
            }
        case 6:
            font_text_set_palette(0);
            font_text_queue_append_string(result_score_cpu_label_positions[p->variant][0],
                                          result_score_cpu_label_positions[p->variant][1], 637.0f,
                                          (char *)vs_score_card_cpu_label);
            break;
        default:
            font_text_set_palette(0);
            font_text_queue_append_string(result_score_no_entry_label_positions[p->variant][0],
                                          result_score_no_entry_label_positions[p->variant][1],
                                          637.0f, (char *)vs_score_card_no_entry_label);
            break;
        }
        break;
    }
}

void result_screen_spawn(void)
{
    unsigned char i;
    EffectObject *o;

    resource_scene_bank_dispatch(33);
    menu_spawn_diagonal_sprites();
    menu_sprite_spawn_with_callback(12, result_sprite_noop_tick);
    menu_sprite_spawn_with_callback(net_entry_kind + 4, result_sprite_noop_tick);
    for (i = 0; i < 4; i++) {
        o = menu_sprite_spawn_with_callback(result_screen_panel_sprites[net_entry_kind][i],
                                            result_score_panel_tick);
        o->variant = i;
    }
    result_rank_icons_spawn(0);
    result_rank_icons_spawn(2);
    menu_sprite_spawn_with_callback(46, result_winner_marker_tick);
}

void result_decoration_pulse_tick(EffectObject *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
        p->subphase = 0;
        p->position.x = result_decoration_positions[p->variant][0];
        p->position.y = result_decoration_positions[p->variant][1];
        p->flags |= 16;
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
    case 1:
        ++p->frame;
        if (p->kind == 13) {
            p->scale.x = 0.2f * math_sin_angle16(p->frame << 11) + 1.2f;
            p->scale.y = 0.5f * math_sin_angle16(p->frame << 12) + 1.0f;
        }
        break;
    }
}
