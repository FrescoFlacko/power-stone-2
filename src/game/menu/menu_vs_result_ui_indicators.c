/* @unit 0c01b248-0c01bba8 @fill 00 -extra=a=400 */
#include "ps2_types.h"
#include "ps2_effect.h"
extern void menu_sprite_idle_color_pulse(void *object);
extern signed char menu_tick_sprite_scale_pulse(void *object);
extern void font_text_set_palette(int color);
extern int runtime_sprintf(char *destination, const char *format, ...);
extern void font_ascii_to_sjis_string(const char *source, char *destination);
extern void font_text_queue_append_string(float x, float y, float z, char *text);
extern float math_sin_angle16(int angle);
extern signed char net_local_player_index;
extern signed char modem_vs_rematch_choice[], modem_vs_rematch_state[];
extern int modem_rematch_timer;
extern const char menu_timer_minutes_format[];
extern const float menu_timer_display_y_positions[], menu_timer_display_x_positions[][2];

void menu_timer_display_tick(EffectObject *p)
{
    char shown[8];
    char text[8];
    struct {
        char *p;
    } text_buffer, shown_buffer;
    int time;

    switch (p->phase) {
    case 0:
        ++p->phase;
        p->subphase = 0;
        p->position.y = menu_timer_display_y_positions[p->variant];
        p->position.z = 3.0f;
        p->flags |= 16;
        p->scale.x = 0.8f;
        p->scale.y = 1.0f;
        p->scale.z = 1.0f;
    case 1:
        if (p->subphase == 0) {
            if (p->kind == net_local_player_index) {
                time = modem_rematch_timer;
                if ((short)time < 0)
                    time = 0;
                font_text_set_palette(3);
                runtime_sprintf(text_buffer.p = text, menu_timer_minutes_format,
                                (unsigned short)((short)time / 60));
                font_ascii_to_sjis_string(text_buffer.p, shown_buffer.p = shown);
                font_text_queue_append_string(96.0f * (float)net_local_player_index + 248.0f, 86.0f,
                                              637.0f, shown_buffer.p);
            }
            if (modem_vs_rematch_state[p->kind] == 0) {
                p->position.x =
                    menu_timer_display_x_positions[p->variant][modem_vs_rematch_choice[p->kind]];
                menu_sprite_idle_color_pulse(p);
                break;
            }
            ++p->subphase;
            p->position.x =
                menu_timer_display_x_positions[p->variant][modem_vs_rematch_state[p->kind] - 1];
            p->pad18[3] = 0;
            p->delay = 0;
        } else {
            if (menu_tick_sprite_scale_pulse(p) == 0)
                break;
            ++p->phase;
            p->visible = 1;
            p->scale.x = 0.5f;
            p->scale.y = 0.7f;
            p->scale.z = 1.0f;
            p->color.z = 0.5f;
            p->color.y = 0.5f;
            p->color.x = 0.5f;
            p->delay = 0;
        }
        break;
    case 2:
        ++p->delay;
        p->color.x = p->color.y = p->color.z = 0.5f * math_sin_angle16(p->delay << 9) + 0.5f;
        break;
    }
}

typedef Vec2 ButtonPosition;
typedef struct {
    int enabled;
    char rest[36];
} ControllerSlot;
extern ControllerSlot request_settings[];
extern const ButtonPosition menu_controller_indicator_positions[];

void menu_controller_indicator_tick(EffectObject *object)
{
    ControllerSlot *slot;

    switch (object->phase) {
    case 0: {
        const ButtonPosition *positions = menu_controller_indicator_positions;
        ++object->phase;
        object->position.x = positions[object->variant].x;
        object->position.y = positions[object->variant].y;
    }
        /* fall through */
    case 1:
        slot = &request_settings[net_local_player_index * 2];
        ++slot;
        switch (object->kind) {
        case 0:
            goto done;
        case 1:
            if (slot->enabled)
                goto visible;
            break;
        case 2:
            if (!slot->enabled)
                goto visible;
            break;
        default:
            goto done;
        }
        object->visible = 0;
        goto done;
    visible:
        object->visible = 1;
    done:
        break;
    }
}

extern char net_profile_name[];
extern char net_peer_name[];
extern short net_profile_wins;
extern unsigned short net_peer_wins;
extern short net_profile_losses;
extern unsigned short net_peer_losses;
extern short net_profile_draws;
extern unsigned short net_peer_draws;
extern signed char net_local_option_flag, net_remote_option_flag;
extern signed char boss_battle_kind;
extern signed char net_entry_kind;
extern short net_report_matches;
extern char vs_score_card_record_format[];
extern char result_side_suffix_text[];
extern char vs_score_card_second_player_label[];
extern char vs_score_card_cpu_label[];
extern char vs_score_card_no_entry_label[];
extern char vs_score_card_boss_label[];
extern char vs_score_card_pharaoh_walker_label[];
extern char vs_score_card_dr_erode_label[];
extern const float result_score_card_sprite_positions[][2];
extern signed char vs_score_card_kinds[][4];
extern short vs_result_score_card_sprites[][4];
extern const float result_score_cpu_label_positions[][2];
extern const float result_score_card_positions[][2];
extern const float result_score_no_entry_label_positions[][2];
extern float vs_score_card_name_positions[][2];
extern float vs_score_card_label_positions[][2];
extern float vs_score_card_text_positions[][2];
extern void result_sprite_noop_tick(EffectObject *);
extern void result_winner_marker_tick(EffectObject *);
extern unsigned int strlen(const char *);
extern int round_stage_slot_low_nibble(void);
extern void *menu_sprite_spawn_with_callback(int id, void *callback);
extern void result_decoration_pulse_tick(EffectObject *);
extern void menu_spawn_diagonal_sprites(void);
typedef struct {
    char pad0[2];
    signed char kind;
    signed char slot;
    char pad4[16];
    signed char state;
    char pad15[4];
    signed char layout;
    char pad1a[14];
    float x;
    float y;
} ScoreObj;
void menu_vs_score_card_tick(ScoreObj *p);
void menu_vs_result_screen_spawn(void);

void menu_vs_score_card_tick(ScoreObj *p)
{
    char *names[2];
    unsigned short score[2], extra[2], total[2], bonus[2];
    char text[40];
    signed char enabled[2];
    signed char i;
    int id;
    unsigned short len;
    char *q;

    if (net_local_player_index == 0) {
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
    switch (p->state) {
    case 0:
        p->state++;
        p->x = result_score_card_sprite_positions[p->slot][0];
        p->y = result_score_card_sprite_positions[p->slot][1];
        p->kind = vs_score_card_kinds[p->layout][p->slot];
        if (p->kind != 7) {
            if (round_stage_slot_low_nibble() & (1 << p->slot) & 15)
                id = 13;
            else
                id = 14;
            q = menu_sprite_spawn_with_callback(id, result_decoration_pulse_tick);
            ((ScoreObj *)q)->slot = p->slot;
            ((ScoreObj *)q)->kind = id;
        }
    case 1:
        break;
    default:
        return;
    }
    switch (p->kind) {
    case 0:
    case 1:
        len = strlen(names[p->kind]);
        font_text_set_palette(12);
        font_text_queue_append_string(
            vs_score_card_name_positions[p->slot][0] - (float)(len / 2 * 24 / 2),
            vs_score_card_name_positions[p->slot][1], 637.0f, names[p->kind]);
        runtime_sprintf(text, vs_score_card_record_format, total[p->kind], score[p->kind],
                        extra[p->kind]);
        font_text_queue_append_string(vs_score_card_text_positions[p->slot][0],
                                      vs_score_card_text_positions[p->slot][1], 637.0f, text);
        break;
    case 2:
    case 3:
        len = strlen(names[p->kind - 2]);
        font_text_set_palette(12);
        font_text_queue_append_string(
            result_score_card_positions[p->slot][0] - (float)(len / 2 * 24 / 2),
            result_score_card_positions[p->slot][1], 637.0f, names[p->kind - 2]);
        font_text_set_palette(0);
        font_text_queue_append_string(result_score_card_positions[p->slot][0] + -48.0f,
                                      result_score_card_positions[p->slot][1] + 36.0f, 637.0f,
                                      result_side_suffix_text);
        font_text_queue_append_string(result_score_card_positions[p->slot][0] + -108.0f,
                                      result_score_card_positions[p->slot][1] + 72.0f, 637.0f,
                                      vs_score_card_second_player_label);
        break;
    case 4:
    case 5:
        if (enabled[p->kind - 4]) {
            len = strlen(names[p->kind - 4]);
            font_text_set_palette(12);
            font_text_queue_append_string(
                result_score_card_positions[p->slot][0] - (float)(len / 2 * 24 / 2),
                result_score_card_positions[p->slot][1], 637.0f, names[p->kind - 4]);
            font_text_set_palette(0);
            font_text_queue_append_string(result_score_card_positions[p->slot][0] + -48.0f,
                                          result_score_card_positions[p->slot][1] + 36.0f, 637.0f,
                                          result_side_suffix_text);
            font_text_queue_append_string(result_score_card_positions[p->slot][0] + -108.0f,
                                          result_score_card_positions[p->slot][1] + 72.0f, 637.0f,
                                          vs_score_card_second_player_label);
            break;
        }
    case 6:
        font_text_set_palette(0);
        font_text_queue_append_string(result_score_cpu_label_positions[p->slot][0],
                                      result_score_cpu_label_positions[p->slot][1], 637.0f,
                                      vs_score_card_cpu_label);
        break;
    case 7:
        font_text_set_palette(0);
        font_text_queue_append_string(result_score_no_entry_label_positions[p->slot][0],
                                      result_score_no_entry_label_positions[p->slot][1], 637.0f,
                                      vs_score_card_no_entry_label);
        break;
    default:
        font_text_set_palette(0);
        font_text_queue_append_string(vs_score_card_label_positions[p->slot][0] + 36.0f,
                                      vs_score_card_label_positions[p->slot][1] + -48.0f, 637.0f,
                                      vs_score_card_boss_label);
        font_text_set_palette(9);
        if (boss_battle_kind == 1)
            font_text_queue_append_string(vs_score_card_label_positions[p->slot][0],
                                          vs_score_card_label_positions[p->slot][1], 637.0f,
                                          vs_score_card_pharaoh_walker_label);
        else
            font_text_queue_append_string(vs_score_card_label_positions[p->slot][0],
                                          vs_score_card_label_positions[p->slot][1], 637.0f,
                                          vs_score_card_dr_erode_label);
        break;
    }
}

void menu_vs_result_screen_spawn(void)
{
    ScoreObj *object;
    signed char layout;
    unsigned char i;

    menu_spawn_diagonal_sprites();
    menu_sprite_spawn_with_callback(12, result_sprite_noop_tick);
    menu_sprite_spawn_with_callback(15, result_sprite_noop_tick);
    menu_sprite_spawn_with_callback(46, result_winner_marker_tick);
    if (!net_entry_kind && boss_battle_kind) {
        layout = 4;
    } else {
        layout = net_entry_kind;
    }
    for (i = 0; i < 4; i++) {
        object = menu_sprite_spawn_with_callback(vs_result_score_card_sprites[(u8)layout][i],
                                                 menu_vs_score_card_tick);
        object->slot = i;
        object->layout = layout;
    }
    if (net_report_matches < 10) {
        switch (net_entry_kind) {
        case 0:
        case 1:
            object = menu_sprite_spawn_with_callback(42, menu_controller_indicator_tick);
            object->slot = 0;
            object->kind = 0;
            object = menu_sprite_spawn_with_callback(42, menu_controller_indicator_tick);
            object->slot = 2;
            object->kind = 0;
            break;
        case 2:
            object = menu_sprite_spawn_with_callback(42, menu_controller_indicator_tick);
            object->slot = 0;
            if (net_local_player_index) {
                object->kind = 0;
            } else {
                object->kind = 1;
            }
            object = menu_sprite_spawn_with_callback(42, menu_controller_indicator_tick);
            object->slot = 2;
            if (net_local_player_index == 0) {
                object->kind = 0;
            } else {
                object->kind = 1;
            }
            object = menu_sprite_spawn_with_callback(45, menu_controller_indicator_tick);
            object->kind = 2;
            if (net_local_player_index == 0) {
                object->slot = 0;
            } else {
                object->slot = 2;
            }
            break;
        default:
            object = menu_sprite_spawn_with_callback(42, menu_controller_indicator_tick);
            object->slot = 0;
            object->kind = 0;
            if (!net_local_player_index & net_local_option_flag) {
                object->kind = 1;
            }
            object = menu_sprite_spawn_with_callback(42, menu_controller_indicator_tick);
            object->slot = 2;
            object->kind = 0;
            if (net_local_player_index & net_local_option_flag) {
                object->kind = 1;
            }
            if (net_local_option_flag) {
                object = menu_sprite_spawn_with_callback(45, menu_controller_indicator_tick);
                object->kind = 2;
                if (net_local_player_index == 0) {
                    object->slot = 0;
                } else {
                    object->slot = 2;
                }
            }
            break;
        }
    } else {
        object = menu_sprite_spawn_with_callback(45, menu_controller_indicator_tick);
        object->slot = 0;
        object->kind = 0;
        object = menu_sprite_spawn_with_callback(45, menu_controller_indicator_tick);
        object->slot = 2;
        object->kind = 0;
    }
    object = menu_sprite_spawn_with_callback(26, menu_timer_display_tick);
    object->slot = 0;
    object->kind = 0;
    object = menu_sprite_spawn_with_callback(26, menu_timer_display_tick);
    object->slot = 2;
    object->kind = 1;
}
