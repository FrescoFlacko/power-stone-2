/* @unit 0c01a024-0c01a2a0 @bss 0c20df7c-0c20df7e @fill 00 -extra=a=400 */
#include "ps2_effect.h"
typedef struct {
    char pad0[12];
    int count;
} SampleBank;
extern void debug_text_set_cursor(int, int);
extern int debug_text_printf(const char *, ...);
extern void resource_scene_bank_dispatch(int);
extern EffectObject *menu_sprite_spawn_with_callback(int id, void (*callback)(void));
extern signed char menu_adjust_value_with_sound(short *value, short limit, int mode);
extern short menu_buttons_pressed(int mask);
extern void audio_play_player_sound(int bank, int sound);
extern void menu_sprite_release(EffectObject *object);
extern void menu_sprite_idle_color_pulse(void *object);
extern signed char menu_tick_sprite_scale_pulse(void *object);
extern const char debug_voice_load_no_format[], debug_voice_obj_no_format[];
extern short debug_voice_bank_index;
extern const short debug_voice_bank_ids[];
extern unsigned char net_menu_timers[];
extern EffectObject *debug_voice_sprite;
extern short debug_voice_max_index;
extern int common_model_bank;
#define common_model_bank ((SampleBank *)common_model_bank) /* this unit's view */
extern unsigned int screen_clear_colors[3];
extern signed char net_lobby_confirm_choice, net_lobby_confirm_timed_out, net_lobby_confirm_active;

void debug_voice_sprite_idle_callback(void);

void debug_voice_bank_browser_tick(void)
{
    static short value; /* @bss data_0c20df7c */
    int bank_id;

    debug_text_set_cursor(3, 15);
    debug_text_printf(debug_voice_load_no_format, debug_voice_bank_index);
    debug_text_printf(debug_voice_obj_no_format, value);
    switch (net_menu_timers[5]) {
    case 0:
        net_menu_timers[5]++;
        bank_id = debug_voice_bank_ids[debug_voice_bank_index];
        resource_scene_bank_dispatch(bank_id);
        debug_voice_max_index = common_model_bank->count - 1;
        if (value > debug_voice_max_index)
            value = 0;
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0xff222266;
        break;
    case 1:
        net_menu_timers[5]++;
        debug_voice_sprite =
            menu_sprite_spawn_with_callback(value, debug_voice_sprite_idle_callback);
        break;
    case 2:
        if (menu_adjust_value_with_sound(&value, debug_voice_max_index, 0)) {
            net_menu_timers[5]++;
            break;
        }
        if (menu_buttons_pressed(0x101)) {
            net_menu_timers[5] += 2;
            if (debug_voice_bank_index == 2)
                debug_voice_bank_index = 0;
            else
                debug_voice_bank_index++;
            audio_play_player_sound(0, 6);
        }
        break;
    case 3:
        menu_sprite_release(debug_voice_sprite);
        net_menu_timers[5] = 1;
        break;
    default:
        menu_sprite_release(debug_voice_sprite);
        net_menu_timers[5] = 0;
        break;
    }
}

void debug_voice_sprite_idle_callback(void)
{
}

void menu_side_confirm_marker_tick(EffectObject *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 1;
        p->flags |= 16;
        p->scale.x = 1.3f;
        p->scale.y = p->scale.z = 1.0f;
        p->position.y = -145.0f;
        p->position.z = 2.0f;
    case 1:
        if (!net_lobby_confirm_choice)
            p->position.x = -113.0f;
        else
            p->position.x = 113.0f;
        menu_sprite_idle_color_pulse(p);
        if (menu_buttons_pressed(0x101) && net_lobby_confirm_active) {
            p->phase++;
            p->pad18[3] = 0;
            p->delay = 0;
        }
        if (net_lobby_confirm_timed_out) {
            p->phase++;
            p->pad18[3] = 0;
            p->delay = 0;
            p->position.x = 113.0f;
        }
        break;
    case 2:
        if (menu_tick_sprite_scale_pulse(p))
            p->phase++;
        break;
    default:
        menu_sprite_release(p);
        break;
    }
}
