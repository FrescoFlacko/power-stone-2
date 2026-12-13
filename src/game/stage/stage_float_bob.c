/* @unit 0c0dd1b0-0c0dd3dc @fill 00 -extra=a=400 */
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
    char pad16[0x1b - 0x16];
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
    char pad104[0x128 - 0x104];
    short glow; /* 0x128 */
};
extern signed char stage_area;
extern StageObj stage_control;
extern signed char round_entry_phase;
#define stage_flag_542235 round_entry_phase
extern void object_destroy_and_unlink(StageObj *);
extern void actor_build_axis_flags(short *, Ang3 *);
extern int round_is_active_stage_three(void);
extern float math_cos_angle16(int);
extern void audio_send_indexed_command_pair(int, Vec3 *);

/* Stage float: rises with the stage steps 4-5, bobs with a growing swing, then sinks; variant 8 advances the stage to step 6. */
void stage_float_bob_update(StageObj *e)
{
    int i;
    if (stage_area) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->enabled = 1;
        e->origin = e->position;
        e->timer = 0;
        actor_build_axis_flags(&e->flags, &e->rotation);
        for (i = 0; i < e->part_count; i++) {
            actor_build_axis_flags(&e->parts[i]->flags, &e->parts[i]->rotation);
        }
    case 1:
        if (!round_is_active_stage_three()) {
            break;
        }
        switch (e->subphase) {
        case 0:
            e->position.y = e->origin.y;
            e->subphase++;
        case 1:
            if (stage_control.subphase == 4) {
                e->timer = e->variant;
                e->swing = 0;
                e->subphase++;
            }
            break;
        case 2:
            e->timer++;
            e->swing++;
            if (e->swing > 40) {
                e->swing = 40;
            }
            e->position.y =
                e->origin.y + math_cos_angle16(e->timer << 13) * ((float)e->swing / 4.0f);
            if (stage_control.subphase == 5) {
                e->delay = e->variant * 15;
                e->subphase++;
            }
            break;
        case 3:
            e->timer++;
            e->delay--;
            e->position.y =
                e->origin.y + math_cos_angle16(e->timer << 13) * ((float)e->swing / 4.0f);
            if (e->delay <= 0) {
                e->subphase++;
                if (e->variant % 3 == 0) {
                    audio_send_indexed_command_pair(66, &e->position);
                }
                if (e->variant == 8 && stage_control.subphase == 5) {
                    stage_control.subphase = 6;
                    stage_flag_542235 = 0;
                }
            }
            break;
        case 4:
            e->position.y -= 15.0f;
            if (stage_control.subphase >= 8) {
                e->subphase = 0;
            }
            break;
        }
        break;
    }
}
