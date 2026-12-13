/* @unit 0c1535b0-0c15363c @fill 00 */
#include "ps2_math.h"
typedef struct Object {
    unsigned char flags;
    signed char id;
    unsigned char index, pad3;
    void (*update)(struct Object *);
    char pad8[32];
    Vec3i position;
    char pad34[4];
    int angle;
    char pad3c[109];
    unsigned char type;
    char padaa[2];
    short timer;
    char padae[22];
    void *model;
} Object;
Object *object_create_with_initializer(int, int, int);
int model_bank_bind_part_origin(void *, int, int, int);
void hud_tick_radial_scale_envelope(Object *);
extern int effect_model_bank;
void hud_spawn_radial_scale_envelope(int index, Object *parent)
{
    Object *p;
    if ((p = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_part_origin(p->model, index, 38, effect_model_bank);
        p->id = -1;
        p->update = hud_tick_radial_scale_envelope;
        p->timer = 31;
        p->type = 33;
        p->index = index;
        p->position = parent->position;
        p->angle = parent->angle;
    }
}
void hud_spawn_radial_scale_pair(Object *p)
{
    hud_spawn_radial_scale_envelope(0, p);
    hud_spawn_radial_scale_envelope(1, p);
}
