/* @unit 0c104520-0c104650 @fill 00 */
#include "ps2_math.h"
typedef struct {
    char pad0[0x14];
    signed char phase, state;
    char pad16[0x22 - 0x16];
    short wobble;
    char pad24[0x40 - 0x24];
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char visible;
    char padA9[3];
    unsigned short flags;
    char padAE[2];
    float alpha;
} MenuFade;
typedef struct {
    char pad0[3];
    signed char busy, locked;
} MenuState;
extern void object_destroy_and_unlink(MenuFade *);
extern float math_sin_angle16(int);

/* Menu element that wobbles in size while it fades in, holds and fades out. */
extern MenuState scene_state_mode4;

void menu_wobble_fade_tick(MenuFade *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->state = 0;
        e->wobble = 0;
        e->scale.z = 1.0f;
    }
    e->wobble++;
    e->scale.y = e->scale.x = 0.1f * math_sin_angle16(e->wobble << 11) +
                              0.07f * math_sin_angle16(e->wobble << 12) + 0.83f;
    switch (e->state) {
    case 0:
        e->visible = 1;
        e->flags |= 0x400;
        e->alpha = 0.0f;
        e->state++;
    case 1:
        e->alpha += 0.1f;
        if (e->alpha > 1.0f) {
            e->flags &= ~0x400;
            e->state++;
        }
        break;
    case 2:
        if (scene_state_mode4.busy == 0 && scene_state_mode4.locked == 0) {
            e->flags |= 0x400;
            e->alpha = 1.0f;
            e->state++;
        }
        break;
    default:
        e->alpha -= 0.1f;
        if (e->alpha < 0.0f) {
            object_destroy_and_unlink(e);
        }
        break;
    }
}
