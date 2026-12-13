/* @unit 0c013b9c-0c0140e0 @fill 00 -extra=a=400 */
#include "ps2_lobby.h"
#include "ps2_types.h"

#define CLAMP_99M(x) ((x) > 99999999 ? 99999999 : (x))

typedef MenuCurrencyCursor SpriteObj;

typedef MenuCurrencyPanel CurrencyPanel;

typedef struct {
    unsigned short year;
    unsigned char month, day;
} Date;

extern void font_text_set_palette(int);
extern void font_text_queue_append_string(float, float, float, char *);
extern int runtime_sprintf(char *, const char *, ...);
extern int runtime_sscanf(char *, const char *, ...);
extern void menu_spawn_diagonal_sprites(void);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(int, int, int);
extern void audio_play_player_sound(int, int);
extern int syRtcGetDate(Date *);
extern SpriteObj *menu_sprite_spawn_with_callback(int, void (*)(void));
extern short menu_input_cancel_requested(void);
extern short menu_input_confirm_requested(void);
extern signed char menu_tick_sprite_scale_pulse(SpriteObj *);
extern int text_entry_session_tick(void);
extern void text_entry_session_open(int, int, char *, int, int);
extern int menu_adjust_keyboard_value(unsigned char *, unsigned char, unsigned char);
extern void menu_currency_choice_sprite_tick(void);
extern void menu_primary_cursor_sprite_update(void);
extern void menu_currency_notice_sprite_place(void);
extern void menu_currency_primary_marker_update(void);
extern void menu_secondary_cursor_sprite_update(void);
extern void menu_footer_sprite_init_position(void);
extern void menu_currency_limit_warning_update(void);
extern void menu_currency_limit_badge_update(void);
extern void play_time_overlay_spawn(void);
extern void menu_spawn_glyph_pair(int, float, float);

extern CurrencyPanel *menu_currency_panel;
extern Date menu_currency_transfer_date;
extern char menu_currency_transfer_text[];
extern char net_profile_name[];
extern signed char net_profile_rank;
extern signed char net_menu_choice[];
extern unsigned int net_ranking_position;
extern int net_money_monthly_usage, data_0c309bd8, net_money_monthly_limit;
extern const char menu_currency_date_format[];
extern const char menu_currency_yen_format[];
extern const char menu_currency_monthly_format[];
extern const char menu_currency_value_format[];
extern const char menu_currency_rank_format[];
extern const char menu_currency_pair_format[];

void menu_sprite_noop_callback(void);

int menu_currency_transfer_update(CurrencyPanel *panel)
{
    char text[32];
    int result = 0, val;
    SpriteObj *object;
    menu_currency_panel = panel;
    if (menu_currency_panel->state == 0)
        syRtcGetDate(&menu_currency_transfer_date);
    font_text_set_palette(7);
    runtime_sprintf(text, menu_currency_date_format, menu_currency_transfer_date.year,
                    menu_currency_transfer_date.month, menu_currency_transfer_date.day);
    font_text_queue_append_string(220.0f, 96.0f, 638.0f, text);
    font_text_set_palette(0);
    val = CLAMP_99M(data_0c309bd8);
    runtime_sprintf(text, menu_currency_yen_format, val);
    font_text_queue_append_string(270.0f, 183.0f, 638.0f, text);
    font_text_set_palette(net_money_monthly_usage > net_money_monthly_limit ? 9 : 0);
    val = CLAMP_99M(net_money_monthly_usage);
    runtime_sprintf(text, menu_currency_yen_format, val);
    font_text_queue_append_string(270.0f, 268.0f, 638.0f, text);
    font_text_set_palette(0);
    val = CLAMP_99M(net_money_monthly_limit);
    runtime_sprintf(text, menu_currency_monthly_format, val);
    font_text_queue_append_string(220.0f, 353.0f, 638.0f, text);
    {
        void (*play_sfx)(int, int) = audio_play_player_sound;
        switch (menu_currency_panel->state) {
        case 0:
            ++menu_currency_panel->state;
            menu_currency_panel->result = 0;
            break;
        case 1:
            ++menu_currency_panel->state;
            menu_spawn_diagonal_sprites();
            menu_sprite_spawn_with_callback(19, menu_sprite_noop_callback);
            if ((object = menu_sprite_spawn_with_callback(20, menu_currency_choice_sprite_tick)) !=
                0)
                object->flag3 = 0;
            if ((menu_currency_panel->cursor_object = object =
                     menu_sprite_spawn_with_callback(21, menu_currency_choice_sprite_tick)) != 0)
                object->flag3 = 1;
            screen_fade_in_start(0xff000000, 0, 20);
            break;
        case 2:
            if (menu_input_cancel_requested()) {
                menu_currency_panel->state = 4;
                menu_currency_panel->result = 2;
                menu_currency_panel->fade_timer = 20;
                screen_fade_out_start(0xff000000, 0, menu_currency_panel->fade_timer);
                play_sfx(0, 4);
            } else if (menu_input_confirm_requested()) {
                play_sfx(0, 3);
                if (menu_currency_panel->selection) {
                    ++menu_currency_panel->state;
                    menu_currency_panel->result = 1;
                    menu_currency_panel->cursor_object->flag27 = 0;
                    menu_currency_panel->cursor_object->val34 = 0;
                } else {
                    runtime_sprintf(menu_currency_transfer_text, menu_currency_value_format,
                                    net_money_monthly_limit);
                    text_entry_session_open(0, 0, menu_currency_transfer_text, 8, 4);
                    menu_currency_panel->state = 5;
                }
            }
            menu_adjust_keyboard_value(&menu_currency_panel->selection, 1, 0);
            break;
        case 3:
            if (menu_tick_sprite_scale_pulse(menu_currency_panel->cursor_object)) {
                ++menu_currency_panel->state;
                menu_currency_panel->fade_timer = 20;
                screen_fade_out_start(0xff000000, 0, menu_currency_panel->fade_timer);
            }
            break;
        case 4:
            if (!menu_currency_panel->fade_timer)
                result = menu_currency_panel->result;
            --menu_currency_panel->fade_timer;
            break;
        default:
            if (text_entry_session_tick()) {
                menu_currency_panel->state = 2;
                runtime_sscanf(menu_currency_transfer_text, menu_currency_value_format,
                               &net_money_monthly_limit);
                if (net_money_monthly_limit > 99999999)
                    net_money_monthly_limit = 99999999;
                play_sfx(0, 3);
            }
            break;
        }
    }
    return result;
}

int menu_currency_primary_sprites_init(void)
{
    menu_spawn_diagonal_sprites();
    menu_sprite_spawn_with_callback(12, menu_sprite_noop_callback);
    menu_sprite_spawn_with_callback(13, menu_sprite_noop_callback);
    menu_sprite_spawn_with_callback(15, menu_sprite_noop_callback);
    menu_sprite_spawn_with_callback(26, menu_primary_cursor_sprite_update);
    menu_spawn_glyph_pair(net_profile_rank, 216.0f, 192.0f);
    menu_sprite_spawn_with_callback(57, menu_currency_notice_sprite_place);
    menu_sprite_spawn_with_callback(57, menu_currency_primary_marker_update);
    play_time_overlay_spawn();
    return 0;
}

int menu_currency_summary_draw(void)
{
    char text[32];
    int a, b;
    font_text_set_palette(7);
    font_text_queue_append_string(310.0f, 46.0f, 640.0f, net_profile_name);
    font_text_set_palette(7);
    runtime_sprintf(text, menu_currency_rank_format, (unsigned short)net_ranking_position,
                    (short)(net_ranking_position >> 16));
    font_text_queue_append_string(310.0f, 74.0f, 640.0f, text);
    font_text_set_palette(net_money_monthly_usage > net_money_monthly_limit ? 1 : 7);
    a = CLAMP_99M(net_money_monthly_usage);
    b = CLAMP_99M(net_money_monthly_limit);
    runtime_sprintf(text, menu_currency_pair_format, a, b);
    font_text_queue_append_string(300.0f, 398.0f, 640.0f, text);
    return 0;
}

int menu_currency_secondary_sprites_init(void)
{
    menu_spawn_diagonal_sprites();
    menu_sprite_spawn_with_callback(12, menu_sprite_noop_callback);
    menu_sprite_spawn_with_callback(14, menu_sprite_noop_callback);
    menu_sprite_spawn_with_callback(15, menu_sprite_noop_callback);
    menu_sprite_spawn_with_callback(26, menu_secondary_cursor_sprite_update);
    menu_spawn_glyph_pair(net_profile_rank, 216.0f, 192.0f);
    menu_sprite_spawn_with_callback(net_menu_choice[0] + 22, menu_footer_sprite_init_position);
    menu_sprite_spawn_with_callback(57, menu_currency_limit_warning_update);
    menu_sprite_spawn_with_callback(57, menu_currency_limit_badge_update);
    play_time_overlay_spawn();
    return 0;
}

void menu_sprite_noop_callback(void)
{
}
