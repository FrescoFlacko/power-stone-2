/* @unit 0c0e6580-0c0e6754 @fill 00 -extra=a=400 */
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
    char pad1e[0x28 - 0x1e];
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
extern StageObj stage_control;
extern void actor_build_axis_flags(short *, Ang3 *);
extern int round_is_active_stage_three(void);
extern float math_cos_angle16(int);

/* Stage prop that slides in as the stage controller advances through sub-states 18-20, then bobs and settles. */
void stage_cued_prop_tick(StageObj *e)
{
    int i;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 0;
        e->position.x += 1300.0f;
        e->origin = e->position;
        if (!round_is_active_stage_three()) {
            e->subphase = 4;
            e->enabled = 1;
        }
        actor_build_axis_flags(&e->flags, &e->rotation);
        for (i = 0; i < e->part_count; i++) {
            actor_build_axis_flags(&e->parts[i]->flags, &e->parts[i]->rotation);
        }
    case 1:
        switch (e->subphase) {
        case 0:
            if (stage_control.subphase == 18) {
                e->subphase++;
                e->enabled = 1;
                e->position.z -= -((float)stage_control.timer * 5.0f);
            }
            break;
        case 1:
            e->position.z += -5.0f;
            if (stage_control.subphase == 19) {
                e->subphase++;
                e->timer = 0;
            }
            break;
        case 2:
            e->position.z += -5.0f;
            e->position.y = e->origin.y + math_cos_angle16(e->timer << 13) * 8.0f;
            e->timer++;
            if (stage_control.subphase == 20) {
                e->subphase++;
                e->timer = 32;
            }
            break;
        case 3:
            e->position.y =
                e->origin.y + math_cos_angle16(e->timer << 13) * ((float)e->timer / 4.0f);
            e->timer--;
            if (e->timer <= 0) {
                e->subphase++;
                e->position.y = e->origin.y;
            }
            break;
        case 4:
            break;
        }
        break;
    case 2:
        break;
    }
}
