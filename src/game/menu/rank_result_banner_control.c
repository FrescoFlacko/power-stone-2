/* @unit 0c01c2e0-0c01c5a8 @fill 00 -extra=a=400 */
extern char net_opponent_message[];
extern short net_profile_wins;
extern short net_profile_losses;
#include "ps2_effect.h"
typedef struct {
    unsigned char pad0[6];
    char f6;
    unsigned char f7;
    unsigned char pad1[10];
    short f12;
    unsigned char pad2[2];
    short f16;
} MenuState;
typedef struct {
    unsigned char pad0[65];
    signed char f65[1];
    unsigned char pad1[358 - 66];
    signed char f358;
} GameState;
extern signed char net_profile_rank;
extern signed char rank_result_banner_state;
extern const short result_rank_icon_glyphs[][2];
extern signed char net_entry_kind;
extern GameState game_state;
extern MenuState net_menu_timers;
extern char net_profile_name[];
extern char net_entered_peer_id[];
extern char net_peer_name[];
extern signed char net_peer_rank;
extern unsigned short net_peer_wins;
extern unsigned short net_peer_losses;
#define net_peer_losses (*(short *)&net_peer_losses) /* this unit's view */
extern signed char net_remote_option_flag;
extern signed char net_local_option_flag;
extern signed char net_local_player_index;
extern const char rank_preview_sample_profile_name[];
extern const char rank_preview_sample_peer_id[];
extern const char rank_preview_sample_peer_name[];
extern const char rank_preview_sample_message[];
extern void sound_load_primary_voice_banks(int, int, int, int, int);
extern void menu_spawn_diagonal_sprites(void);
extern EffectObject *menu_sprite_spawn_with_callback(int id, void (*callback)(EffectObject *));
extern void rank_result_panel_effect_tick(EffectObject *e);
extern void rank_result_banner_pop_tick(EffectObject *p);
extern void debug_text_set_cursor(int, int);
extern void resource_scene_bank_dispatch(int);
extern void opponent_message_scene_start(void);
extern void menu_dialog_open_with_cursor(int, char *);
extern int menu_adjust_value_with_sound(char *, int, int);
extern short menu_buttons_pressed(int);
extern void game_reset_flags_and_state(void);
extern char *strcpy(char *, const char *);
void rank_result_banner_trigger(int a4)
{
    signed char a;
    signed char b;
    EffectObject *e;
    a = (signed char)a4;
    b = net_profile_rank;
    if (a > 36)
        a = 36;
    if (b > 36)
        b = 36;
    if (a == b)
        return;
    sound_load_primary_voice_banks(12, -1, -1, -1, -1);
    menu_spawn_diagonal_sprites();
    e = menu_sprite_spawn_with_callback(8, rank_result_panel_effect_tick);
    e->counter = a;
    e->delay = b;
    e = menu_sprite_spawn_with_callback(result_rank_icon_glyphs[a][0], rank_result_banner_pop_tick);
    e->kind = 0;
    if (result_rank_icon_glyphs[a][1]) {
        e = menu_sprite_spawn_with_callback(result_rank_icon_glyphs[a][1],
                                            rank_result_banner_pop_tick);
        if (result_rank_icon_glyphs[a][1] == 41)
            e->kind = 1;
        else
            e->kind = 2;
    }
    rank_result_banner_state = 1;
}

void rank_result_banner_mark_done(void)
{
    rank_result_banner_state = 2;
}

void rank_result_preview_state_update(void)
{
    unsigned char *p;
    debug_text_set_cursor(3, 3);
    switch (*(p = &net_menu_timers.f7)) {
    case 0:
        *p = *p + 1;
        resource_scene_bank_dispatch(32);
        net_profile_rank = 36;
        net_peer_rank = 17;
        strcpy(net_profile_name, rank_preview_sample_profile_name);
        strcpy(net_entered_peer_id, rank_preview_sample_peer_id);
        strcpy(net_peer_name, rank_preview_sample_peer_name);
        strcpy(net_opponent_message, rank_preview_sample_message);
        net_profile_wins = 10;
        net_profile_losses = 5;
        net_peer_wins = 8;
        net_peer_losses = 5;
        net_menu_timers.f16 = 0;
        net_entry_kind = 2;
        net_local_option_flag = net_remote_option_flag = 0;
        game_state.f358 = 1;
        game_state.f65[0] = 12;
        break;
    case 1:
        *p = *p + 1;
        opponent_message_scene_start();
        break;
    case 2:
        menu_adjust_value_with_sound(&net_menu_timers.f6, 1, 3);
        if (menu_buttons_pressed(128))
            menu_dialog_open_with_cursor(32, &net_menu_timers.f6);
        if (menu_buttons_pressed(4096)) {
            net_entry_kind++;
            net_entry_kind &= 3;
            if (net_entry_kind == 3) {
                net_menu_timers.f12++;
                net_menu_timers.f12 &= 3;
                net_local_option_flag = net_menu_timers.f12 & 1;
                net_remote_option_flag = (net_menu_timers.f12 & 2) >> 1;
            }
            net_menu_timers.f16++;
            net_menu_timers.f16 &= 31;
            game_state.f65[0] = 12;
            if (net_menu_timers.f16 < 16)
                net_local_player_index = 0;
            else
                net_local_player_index = 1;
            if (!net_menu_timers.f16) {
                if (++game_state.f358 == 3)
                    game_state.f358 = 0;
            }
            game_reset_flags_and_state();
            net_menu_timers.f7 = 1;
        }
        break;
    }
}
