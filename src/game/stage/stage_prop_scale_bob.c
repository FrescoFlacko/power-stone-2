/* @unit 0c0e46fc-0c0e4828 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Vec3i Int3;
typedef struct Model {
    char pad0[6];
    short flags;
    int handle;
    char pad12[108];
    Int3 rotation;
    Vec3 scale;
} Model;
typedef struct Object {
    char pad0[20];
    signed char state;
    signed char step;
    char pad22[6];
    short timer;
    char pad30[22];
    Int3 rotation;
    char pad64[104];
    signed char active;
    char pad169[3];
    short mask;
    char pad174[18];
    int count;
    Model *models[1];
    char pad200[94];
    signed char field294;
} Object;
extern void actor_build_axis_flags(short *, Int3 *);
extern float math_cos_angle16(int);
extern void mesh_shift_uv_with_wrap(int, void *);
extern signed char stage_control_subphase;
extern char stage_prop_scale_bob_uv_scroll[];
extern char stage_prop_scale_bob_slow_uv_scroll[];

void stage_prop_scale_bob(register Object *p)
{
    int i;
    Model *c;
    switch (p->state) {
    case 0:
        p->state++;
        p->step = 0;
        p->active = 1;
        p->models[0]->flags = 31;
        c = p->models[0];
        c->scale.x = c->scale.y = c->scale.z = 1.0f;
        p->timer = 0;
        p->field294 = 2;
        actor_build_axis_flags(&p->mask, &p->rotation);
        for (i = 0; i < p->count; i++) {
            c = p->models[i];
            actor_build_axis_flags(&c->flags, &c->rotation);
        }
    case 1:
        p->timer++;
        p->models[0]->scale.y = 0.29999998211860657f + 0.7f * math_cos_angle16(p->timer * 512);
        switch (p->step) {
        case 0:
            mesh_shift_uv_with_wrap(p->models[0]->handle, stage_prop_scale_bob_uv_scroll);
            if (stage_control_subphase >= 20)
                p->step++;
            break;
        default:
            mesh_shift_uv_with_wrap(p->models[0]->handle, stage_prop_scale_bob_slow_uv_scroll);
            break;
        }
        break;
    }
}
