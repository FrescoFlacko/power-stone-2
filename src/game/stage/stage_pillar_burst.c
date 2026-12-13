/* @unit 0c0df784-0c0df91c @fill 00:EE */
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
    char pad15[0x1b - 0x15];
    signed char root; /* 0x1b */
    short timer; /* 0x1c */
    char pad1e[0x28 - 0x1e];
    Vec3 position; /* 0x28 */
    Ang3 rotation; /* 0x34 */
    char pad40[0x4c - 0x40];
    Vec3 velocity; /* 0x4c */
    char pad58[0x64 - 0x58];
    float matrix[16]; /* 0x64 */
    float *anchor; /* 0xa4 */
    signed char enabled; /* 0xa8 */
    char padA9[3];
    short flags; /* 0xac */
    char padAE[0xc0 - 0xae];
    int part_count; /* 0xc0 */
    Part *parts[16]; /* 0xc4 */
    char pad104[0x128 - 0x104];
    short glow; /* 0x128 */
};
extern signed char stage_area;
extern StageRoot *stage_anchor_objects[];
extern void object_destroy_and_unlink(StageObj *);
extern void actor_build_axis_flags(short *, Ang3 *);
extern int round_is_active_stage_three(void);
extern int collision_regions_contains_object(StageObj *, StageRoot *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float);
extern void stage_falling_spin_spawn(Vec3 *);

/* Destructible stage pillar: placed by variant, waits for a hit against the stage root, then bursts into a column of sparks. */
void stage_pillar_burst_tick(StageObj *e)
{
    Vec3 at;
    int i;
    if (stage_area != 1) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        if (!round_is_active_stage_three()) {
            e->enabled = 0;
            return;
        }
        e->phase++;
        e->enabled = 1;
        e->glow = 64;
        e->position.x = -3600.0f + 2400.0f * (float)e->variant;
        actor_build_axis_flags(&e->flags, &e->rotation);
        for (i = 0; i < e->part_count; i++) {
            actor_build_axis_flags(&e->parts[i]->flags, &e->parts[i]->rotation);
        }
    case 1:
        if (collision_regions_contains_object(e, stage_anchor_objects[0])) {
            e->phase = 2;
            audio_send_indexed_command_pair(69, &e->position);
        }
        break;
    case 2:
        at = e->position;
        at.y -= 400.0f;
        for (i = 0; i < 10; i++) {
            smoke_puff_spawn_rgb_single(&at, 0.9f, 0.83f, 0.63f, 4.0f);
            at.y += 80.0f;
        }
        stage_falling_spin_spawn(&e->position);
        (&stage_anchor_objects[1])[e->variant] = 0;
        object_destroy_and_unlink(e);
        break;
    }
}
