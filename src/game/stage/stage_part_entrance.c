/* @unit 0c0e6754-0c0e694c @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Stage part entrance: per-variant start position, glide to the end position over 120 frames once the stage
   phase reaches 18, then wait for phase 20 and the gate before replacing itself with the next part. */
typedef struct Obj {
    signed char active, owner, variant;
    char pad3;
    void (*update)(struct Obj *);
    char pad8[0x14 - 8];
    signed char phase, step;
    char pad16[0x1c - 0x16];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    char pad34[0x40 - 0x34];
    Vec3 scale;
    Vec3 velocity;
    char pad58[0xa8 - 0x58];
    signed char hidden;
    char pada9[3];
    short kind;
    char padae[0x12e - 0xae];
    short facing;
} Obj;
extern signed char stage_control_subphase;
extern float stage_part_entrance_start_z[2];
extern float stage_part_entrance_end_z[2];
extern float stage_part_entrance_start_x[2];
extern float stage_part_entrance_end_x[2];
extern int stage_entrance_riser_spawn(void);
extern void object_destroy_and_unlink(Obj *);
extern Obj *object_list_insert_end(int, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
Obj *stage_part_entrance_spawn(void);

void stage_part_entrance_tick(Obj *p)
{
    int stage;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->step = 0;
        p->hidden = 0;
        p->scale.x = p->scale.z = 1.0f;
        if (p->variant == 0) {
            p->position.z = stage_part_entrance_start_z[0];
            p->position.x = stage_part_entrance_start_x[0];
            p->position.y = 0.0f;
        } else if (p->variant == 1) {
            p->position.z = stage_part_entrance_start_z[1];
            p->position.x = stage_part_entrance_start_x[1];
            p->position.y = 0.0f;
        } else {
            p->position.z = stage_part_entrance_start_z[0];
            p->position.x = stage_part_entrance_start_x[0];
            p->position.y = 0.0f;
            p->step = 99;
        }
        p->facing = 0xc0f;
        p->kind = 1;
    case 1:
        stage = stage_control_subphase;
        switch (p->step) {
        case 0:
            if (stage >= 18) {
                p->step++;
                p->timer = 120;
                p->velocity.x = (stage_part_entrance_end_x[p->variant] -
                                 stage_part_entrance_start_x[p->variant]) /
                                p->timer;
                p->velocity.z = (stage_part_entrance_end_z[p->variant] -
                                 stage_part_entrance_start_z[p->variant]) /
                                p->timer;
            }
            break;
        case 1:
            p->timer--;
            p->position.x += p->velocity.x;
            p->position.z += p->velocity.z;
            if (p->timer <= 0) {
                if (p->variant == 0)
                    p->step++;
                else
                    p->step = 99;
            }
            break;
        case 2:
            if (stage >= 20) {
                if (stage_entrance_riser_spawn())
                    p->step++;
            }
            break;
        case 3:
            if (stage_part_entrance_spawn())
                object_destroy_and_unlink(p);
            break;
        }
        break;
    }
}

Obj *stage_part_entrance_spawn(void)
{
    Obj *o = object_list_insert_end(2, 0);
    if (o) {
        o->kind = 15;
        o->update = stage_part_entrance_tick;
        o->variant = 2;
        o->owner = -1;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        collision_body_config_set(o, 2, 23, 1, 16, 0, 0, -17);
    }
    return o;
}
