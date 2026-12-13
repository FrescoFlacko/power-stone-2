/* @unit 0c0140e0-0c014204 @fill 00 */
#include "ps2_lobby.h"
#include "ps2_types.h"
typedef struct Object {
    char pad0[3];
    signed char id;
    char pad4[17];
    signed char phase;
    char pad16[6];
    short timer;
    short angle;
    char pad20[8];
    float x, y;
    char pad30[120];
    unsigned char visible;
    char pada9[3];
    unsigned short flags;
    char padae[2];
    float alpha, sx, sy, sz;
} Object;
extern MenuCurrencyPanel *menu_currency_panel;
extern float math_sin_angle16(int);
void menu_currency_choice_sprite_tick(Object *p)
{
    p->visible = (p->id == menu_currency_panel->selection) ? 1 : 0;
    if (menu_currency_panel->state > 2)
        return;
    switch (p->phase) {
    case 0:
        if (!p->id) {
            p->x = -120.0f;
            p->y = -94.0f;
        } else {
            p->x = 140.0f;
            p->y = -190.0f;
        }
        p->flags |= 512;
        p->sx = p->sy = p->sz = 0.5f;
        p->angle = 0;
        ++p->phase;
    case 1:
        ++p->angle;
        p->alpha = 0.5f + 0.5f * math_sin_angle16(p->angle * 2048);
        if (--p->timer <= 0) {
            p->flags &= 0xfbff;
            p->timer = 60;
            ++p->phase;
        }
        break;
    case 2:
    default:
        ++p->angle;
        p->sx = p->sy = p->sz = 0.5f + 0.5f * math_sin_angle16(p->angle * 2048);
        break;
    }
}
