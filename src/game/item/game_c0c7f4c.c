/* @unit 0c0c7f4c-0c0c8030 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object {
    signed char flags, id, kind;
    char pad3[17];
    signed char state, substate;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    Int3 rotation;
    Vec3 scale, velocity, acceleration;
    char pad100[68];
    signed char active, attribute, field170, field171;
    short mask;
    char pad174[18];
    int count;
    Model *models[2];
    char pad204[848];
    unsigned char definition;
} Object;

extern void particle_effect_spawn_by_kind(Object *, Vec3 *, int);
extern void player_sfx_play(int, int);
void item_idle_flap_puff_tick(Object *p)
{
    int timer;
    Vec3 pos;
    if (p->definition == 114)
        return;
    if (++p->timer > 100)
        p->timer = 0;
    timer = p->timer;
    if ((timer > 60 && timer < 70) || (timer > 80 && timer < 90)) {
        p->models[0]->rotation.x += -1820;
        p->models[1]->rotation.x += 3640;
    }
    timer = p->timer;
    if ((timer > 70 && timer < 80) || (timer > 90 && timer < 100)) {
        p->models[0]->rotation.x += 1820;
        p->models[1]->rotation.x += -3640;
    }
    switch (p->timer) {
    case 70:
    case 90:
        pos = p->position;
        particle_effect_spawn_by_kind(p, &pos, 10);
        player_sfx_play(p->id, 94);
        break;
    }
}
