/* @unit 0c0dd3dc-0c0dd674 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_stage.h"
typedef ModelPart Part;
typedef StageRootView StageRoot;
typedef struct StageObj StageObj;
struct StageObj {
    char pad0[2];
    signed char variant; /* 0x02 */
    char pad3[0x14 - 3];
    signed char phase; /* 0x14 */
    signed char subphase; /* 0x15 */
    signed char step; /* 0x16 */
    char pad17[0x1b - 0x17];
    signed char root; /* 0x1b */
    short timer; /* 0x1c */
    short swing; /* 0x1e */
    short delay; /* 0x20 */
    char pad22[0x28 - 0x22];
    Vec3 position; /* 0x28 */
    Ang3 rotation; /* 0x34 */
    char pad40[0x4c - 0x40];
    Vec3 velocity; /* 0x4c */
    Vec3 origin; /* 0x58 */
    float matrix[16]; /* 0x64 */
    float *anchor; /* 0xa4 */
    signed char enabled; /* 0xa8 */
    char padA9[3];
    short flags; /* 0xac */
    char padAE[0xc0 - 0xae];
    int part_count; /* 0xc0 */
    Part *parts[16]; /* 0xc4 */
    char pad104[0x12c - 0x104];
    short hit_timer; /* 0x12c */
    char pad12e[0x131 - 0x12e];
    signed char hit; /* 0x131 */
    signed char hit_pending; /* 0x132 */
    char pad133[0x160 - 0x133];
    float damage; /* 0x160 */
};
extern signed char stage_area;
extern Vec3 stage_breakable_block_positions[];
extern void object_destroy_and_unlink(StageObj *);
extern void actor_build_axis_flags(short *, Ang3 *);
extern float math_sin_angle16(int);
extern void round_request_push(StageObj *, Vec3);

void stage_breakable_block_reset_damage(StageObj *e)
{
    e->hit_timer = -1;
    e->damage = 50.0f;
}

int stage_breakable_block_consume_hit(StageObj *e)
{
    if (e->hit_pending) {
        if (e->damage) {
            e->subphase = 1;
        } else {
            e->subphase = 2;
            e->hit_timer = 0;
        }
        e->hit_pending = 0;
        e->hit = 0;
        e->step = 0;
        return 1;
    }
    return 0;
}

/* Stage block placed by variant: registers for hits, shakes on a hit (harder when destroyed) and resets. */
void stage_breakable_block_tick(StageObj *e)
{
    int i;
    Part *part;
    if (stage_area) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->enabled = 1;
        e->position = stage_breakable_block_positions[e->variant];
        stage_breakable_block_reset_damage(e);
        actor_build_axis_flags(&e->flags, &e->rotation);
        for (i = 0; i < e->part_count; i++) {
            part = e->parts[i];
            actor_build_axis_flags(&part->flags, &part->rotation);
        }
    case 1:
        switch (e->subphase) {
        case 0:
            stage_breakable_block_consume_hit(e);
            if (!e->subphase) {
                round_request_push(e, e->position);
            }
            break;
        case 1:
            switch (e->step) {
            case 0:
                e->step++;
                e->timer = 60;
            case 1:
                e->position.z = stage_breakable_block_positions[e->variant].z +
                                math_sin_angle16(e->timer << 13) * ((float)e->timer / 10.0f);
                e->timer--;
                if (e->timer <= 0) {
                    e->subphase = 0;
                    e->step = 0;
                    e->position.z = stage_breakable_block_positions[e->variant].z;
                }
                break;
            }
            stage_breakable_block_consume_hit(e);
            break;
        case 2:
            switch (e->step) {
            case 0:
                e->step++;
                e->timer = 60;
            case 1:
                e->position.z = stage_breakable_block_positions[e->variant].z +
                                math_sin_angle16(e->timer << 13) * ((float)e->timer / 2.5f);
                e->timer--;
                if (e->timer <= 0) {
                    e->subphase = 0;
                    e->step = 0;
                    e->position.z = stage_breakable_block_positions[e->variant].z;
                    stage_breakable_block_reset_damage(e);
                    return;
                }
                break;
            }
            break;
        }
        break;
    }
}
