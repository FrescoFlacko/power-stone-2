/* @unit 0c15fe00-0c15ffcc @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Ang3 Angles;
typedef struct Model {
    signed char active;
    char pad1[5];
    unsigned short flags;
    char pad8[12];
    float alpha;
    char pad24[16];
    Vec3 position;
    char pad52[52];
    Vec3 *anchor;
    Vec3 motion;
    Angles rotation;
    Vec3 scale;
} Model;
typedef struct Effect {
    signed char pad0, player, subtype, pad3;
    void (*update)(struct Effect *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[6];
    short frame, timer, counter, delay;
    char pad36[4];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[88];
    int arg;
    signed char visible, type;
    char pad170[2];
    short kind;
    char pad174[22];
    Model *part[7];
} Effect;
extern int effect_model_bank;
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Effect *);
void effect_seven_part_construct_tick(Effect *e)
{
    unsigned int i;
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->visible = 1;
        e->timer = 4;
        e->counter = 1;
        e->delay = 30;
    case 1:
        switch (e->subphase) {
        case 0:
            ++e->subphase;
            e->part[1]->active = 1;
            e->part[1]->flags |= 0x410;
            e->part[1]->alpha = 0.0f;
            e->part[1]->scale.x = e->part[1]->scale.y = e->part[1]->scale.z = 5.0f;
        case 1:
            e->part[1]->scale.z -= 1.0f / 12.0f;
            if (!(e->part[1]->scale.z > 1.0f))
                e->part[1]->scale.z = 1.0f;
            e->part[1]->scale.x = e->part[1]->scale.y = e->part[1]->scale.z;
            e->part[1]->alpha += 1.0f / 60.0f;
            if (1.0f > e->part[1]->alpha)
                return;
            e->part[1]->alpha = 1.0f;
            ++e->subphase;
            e->part[2]->active = 1;
            e->part[3]->active = 1;
            e->part[4]->active = 1;
            e->part[5]->active = 1;
            e->part[6]->active = 1;
            break;
        case 2:
            if (--e->frame <= 0)
                ++e->phase;
            if (--e->timer <= 0) {
                e->timer = 4;
                if (++e->counter > 4)
                    e->counter = 1;
                for (i = 12;;) {
                    model_bank_bind_part_origin(*(Model **)((char *)&e->part[0] + i), e->counter,
                                                59, effect_model_bank);
                    if ((i += 4) >= 28)
                        break;
                }
            }
            if (--e->delay <= 0) {
                e->delay = 30;
                e->part[2]->active ^= 1;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
