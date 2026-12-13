/* @unit 0c0147d4-0c014930 @fill 00 */
#include "ps2_menu.h"
typedef MenuCursorSprite MenuSprite;

extern signed char name_entry_row, name_entry_state;
extern int data_0c5426ec[1];
extern float math_sin_angle16(int angle);
extern void menu_sprite_release(void *object);

void name_entry_row_highlight_tick(MenuSprite *sprite)
{
    sprite->x = 170.0f;
    sprite->y = 5.0f - (float)name_entry_row * 59.0f;
    if (sprite->step < 3 && !name_entry_state)
        sprite->step = 3;
    switch (sprite->step) {
    case 0:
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
    default:
        menu_sprite_release(sprite);
        break;
    }
}

int menu_currency_notice_sprite_place(MenuSprite *sprite)
{
    sprite->x = -154.0f;
    sprite->y = -25.0f;
    sprite->visible = data_0c5426ec[0] != 1 ? 1 : 0;
    return 168;
}
