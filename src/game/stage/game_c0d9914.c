/* @unit 0c0d9914-0c0d9a04 @fill 00 */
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
    Model *models[1];
} Object;

extern signed char stage_area;
extern int stage_layout_player_count, stage_layout_player_target;
extern void object_destroy_and_unlink(Object *);
void stage_gate_timed_swing_tick(Object *o)
{
    if (stage_area > 1) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->active = 1;
        o->timer = 3075;
        o->state++;
        /* fall through */
    case 1:
        if (--o->timer == 0) {
            o->timer = 45;
            o->state++;
        }
        break;
    case 2:
        if (o->kind)
            o->models[0]->rotation.y -= 364;
        else
            o->models[0]->rotation.y += 364;
        if (--o->timer == 0)
            o->state++;
        break;
    case 3:
        if (stage_layout_player_count >= stage_layout_player_target) {
            o->timer = 30;
            o->state++;
        }
        break;
    case 4:
        if (--o->timer == 0) {
            o->timer = 10;
            o->state++;
        }
        break;
    case 5:
        if (o->kind)
            o->models[0]->rotation.y += 1638;
        else
            o->models[0]->rotation.y -= 1638;
        if (--o->timer == 0)
            o->state++;
        break;
    }
}
