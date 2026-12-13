/* @unit 0c018b28-0c018e44 @fill 00 -extra=a=400 */
#include "ps2_effect.h"
extern const float menu_choice_marker_x_positions[];
extern short menu_buttons_pressed(int mask);
extern void audio_play_player_sound(int bank, int sound);
extern int menu_adjust_value_with_sound(unsigned char *, unsigned char, unsigned char);
extern void menu_sprite_release(EffectObject *object);
extern void menu_sprite_idle_color_pulse(void *object);
extern signed char menu_tick_sprite_scale_pulse(void *object);
extern void screen_fade_out_start(unsigned int, unsigned int, int);
extern signed char net_lobby_mode;
extern signed char menu_choice_panel_active;
extern short menu_choice_panel_result;
extern int net_match_phase;

void menu_choice_panel_tick(EffectObject *p);

void menu_choice_marker_tick(EffectObject *p);

void menu_choice_panel_tick(EffectObject *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
        p->position.x = 0.0f;
        p->position.y = -60.0f;
        p->position.z = 3.0f;
        p->velocity.y = 6.0f;
        if (net_lobby_mode == 13) {
            p->kind = 2;
        } else {
            p->kind = 0;
        }
        return;
    case 1:
        switch (p->subphase) {
        case 0:
            if (!(0.0f > (p->position.y += p->velocity.y))) {
                ++p->subphase;
                p->position.y = 0.0f;
                return;
            }
            if (menu_buttons_pressed(0x240))
                goto cancel_first;
            if (!net_match_phase)
                return;
        cancel_first:
            p->subphase = 3;
            audio_play_player_sound(0, 4);
            return;
        case 1:
            if (menu_buttons_pressed(0x101)) {
                if (0U)
                    p->subphase = 1;
                ++p->subphase;
                p->frame = 16;
                audio_play_player_sound(0, 3);
                menu_choice_panel_result = p->kind + 1;
            } else if (menu_buttons_pressed(0x240) || net_match_phase) {
                p->subphase = 3;
                audio_play_player_sound(0, 4);
            }
            if (net_lobby_mode == 13) {
                p->kind = 2;
            } else {
                menu_adjust_value_with_sound((unsigned char *)&p->kind, 2, 3);
            }
            return;
        case 2:
            if (--p->frame)
                break;
            ++p->subphase;
        case 3:
            if ((p->position.y -= p->velocity.y) > -60.0f)
                return;
            ++p->phase;
            ++p->subphase;
            p->position.y = -60.0f;
            menu_choice_panel_active = 0;
            break;
        default:;
        }
        break;
    case 2:
        menu_sprite_release(p);
        return;
    }
}

void menu_choice_marker_tick(EffectObject *p)
{
    signed char (*pulse)(void *);
    EffectObject *owner = p->owner;

    switch (p->phase) {
    case 0:
        p->position.x = menu_choice_marker_x_positions[owner->kind];
        ++p->phase;
        p->position.y = -260.0f;
        p->position.z = 3.0f;
        p->velocity.y = 6.0f;
        return;
    case 1:
        p->position.x = menu_choice_marker_x_positions[owner->kind];
        switch (p->subphase) {
        case 0:
            menu_sprite_idle_color_pulse(p);
            if (!(-200.0f > (p->position.y += p->velocity.y))) {
                ++p->subphase;
                p->position.y = -200.0f;
                return;
            }
            goto check_cancel;
        case 1:
            menu_sprite_idle_color_pulse(p);
            if (0U)
                p->subphase = 1;
            if (menu_buttons_pressed(0x101)) {
                ++p->subphase;
                p->pad18[3] = 0;
                p->delay = 0;
                return;
            } else {
            check_cancel:
                if (menu_buttons_pressed(0x240))
                    goto cancel_second;
                if (*(const int *)&net_match_phase) {
                cancel_second:
                    p->subphase = 3;
                }
                return;
            }
        case 2:
            if (0U)
                p->phase = 1;
            if ((pulse = menu_tick_sprite_scale_pulse)(p))
                ++p->phase;
            return;
        case 3:
            menu_sprite_idle_color_pulse(p);
            if ((p->position.y -= p->velocity.y) > -260.0f)
                return;
            ++p->phase;
            p->position.y = -260.0f;
        default:;
        }
        break;
    case 2:
        menu_sprite_release(p);
        return;
    }
}
