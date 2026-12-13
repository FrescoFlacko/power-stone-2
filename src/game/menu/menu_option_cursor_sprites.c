/* @unit 0c014204-0c014500 @fill 00 -extra=a=400 */
#include "ps2_menu.h"

extern signed char net_menu_choice[];
extern signed char net_menu_secondary_choice[];
extern const float menu_primary_cursor_y_positions[];
extern const float menu_secondary_cursor_y_positions[];
extern signed char menu_choice_panel_active;
extern signed char menu_dialog_open;
extern short net_menu_countdown[];

extern int menu_tick_sprite_scale_pulse(MenuCursorSprite *sprite);
extern int menu_buttons_pressed(int mask);
extern float math_sin_angle16(int angle);

void menu_primary_cursor_sprite_update(MenuCursorSprite *sprite)
{
    sprite->y = menu_primary_cursor_y_positions[net_menu_choice[0]];
    sprite->x = -154.0f;
    if (menu_choice_panel_active == 0 && menu_dialog_open == 0) {
        if (sprite->step < 3 && (short)menu_buttons_pressed(0x101) != 0 && !net_menu_countdown[0]) {
            sprite->step = 3;
            sprite->transition = 0;
            sprite->transition_timer = 0;
        }
    }
    switch (sprite->step) {
    case 0:
        sprite->x = -154.0f;
        sprite->flags |= 0x200;
        sprite->red = sprite->green = sprite->blue = 0.5f;
        sprite->phase = 0;
        ++sprite->step;
        /* fall through */
    case 1:
        ++sprite->phase;
        sprite->alpha = 0.5f + 0.5f * math_sin_angle16((int)sprite->phase * 2048);
        if (--sprite->delay <= 0) {
            sprite->flags &= 0xfbff;
            sprite->delay = 60;
            ++sprite->step;
        }
        break;
    case 2:
        ++sprite->phase;
        sprite->red = sprite->green = sprite->blue =
            0.5f + 0.5f * math_sin_angle16((int)sprite->phase * 2048);
        break;
    case 3:
        if ((signed char)menu_tick_sprite_scale_pulse(sprite))
            ++sprite->state;
        break;
    }
}

void menu_secondary_cursor_sprite_update(MenuCursorSprite *sprite)
{
    sprite->y = menu_secondary_cursor_y_positions[net_menu_secondary_choice[0]];
    sprite->x = -154.0f;
    if (menu_choice_panel_active == 0 && menu_dialog_open == 0) {
        if (sprite->step < 3 && (short)menu_buttons_pressed(0x101) != 0 && !net_menu_countdown[0]) {
            sprite->step = 3;
            sprite->transition = 0;
            sprite->transition_timer = 0;
        }
    }
    switch (sprite->step) {
    case 0:
        sprite->x = -154.0f;
        sprite->flags |= 0x200;
        sprite->red = sprite->green = sprite->blue = 0.5f;
        sprite->phase = 0;
        ++sprite->step;
        /* fall through */
    case 1:
        ++sprite->phase;
        sprite->alpha = 0.5f + 0.5f * math_sin_angle16((int)sprite->phase * 2048);
        if (--sprite->delay <= 0) {
            sprite->flags &= 0xfbff;
            sprite->delay = 60;
            ++sprite->step;
        }
        break;
    case 2:
        ++sprite->phase;
        sprite->red = sprite->green = sprite->blue =
            0.5f + 0.5f * math_sin_angle16((int)sprite->phase * 2048);
        break;
    case 3:
        if ((signed char)menu_tick_sprite_scale_pulse(sprite))
            ++sprite->step;
        break;
    }
}

void menu_footer_sprite_init_position(MenuCursorSprite *sprite)
{
    switch (sprite->step) {
    case 0:
        sprite->x = 0.0f;
        sprite->y = 208.0f;
        ++sprite->step;
        break;
    }
}
