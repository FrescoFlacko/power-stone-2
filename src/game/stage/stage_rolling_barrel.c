/* @unit 0c0d14e4-0c0d1754 @fill 00 */
#include "ps2_math.h"
#include "ps2_stage.h"
/* StageControl-1 rolling barrel: spins at the speed of the scene controller's progress (four steps, then timed),
   and when its anchor breaks it is knocked off the stage, fading out as it falls. */
typedef struct Anchor {
    char pad0[0x14];
    signed char phase, state;
    char pad16[100 - 0x16];
    char position[1];
} Anchor;
typedef struct Obj Obj;
struct Obj {
    signed char active, player, side;
    char pad3[17];
    signed char phase, pad15, step;
    char pad17[4];
    signed char index;
    short timer, pad1e, hit_timer;
    char pad22[0x28 - 0x22];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale, velocity;
    char pad58[0xa4 - 0x58];
    char *anchor;
    signed char visible;
    char pada9[3];
    unsigned short flags;
    char padae[2];
    float alpha;
    char padb4[298 - 0xb4];
    short link;
    char pad12c[310 - 300];
    signed char hit;
};
extern StageControl stage_control;
extern signed char stage_area;
extern void object_destroy_and_unlink(Obj *);
extern void actor_select_stage_animation(Obj *, int);
extern float vector3_add(Vec3 *, Vec3 *, Vec3 *);
typedef int SpinRow[2];
extern SpinRow stage_rolling_barrel_spin_steps[];
#define SPIN stage_rolling_barrel_spin_steps

void stage_rolling_barrel_tick(Obj *e)
{
    int progress;
    if (stage_area) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->step = 0;
        e->visible = 1;
        e->link = -1;
        e->hit = 0;
        e->hit_timer = 0;
        actor_select_stage_animation(e, 1);
        if (e->index >= 0)
            e->anchor = ((Anchor *)stage_control.controllers[e->index])->position;
        /* fall through */
    case 1:
        progress = stage_control.subphase;
        switch (e->step) {
        case 0:
            if (progress >= 4)
                ++e->step;
            break;
        case 1:
            if (progress >= 6)
                ++e->step;
            break;
        case 2:
            if (progress >= 7) {
                ++e->step;
                e->timer = 420;
            }
            break;
        case 3:
            if (--e->timer < 0) {
                ++e->step;
                e->timer = 240;
            }
            break;
        case 4:
            if (--e->timer < 0)
                ++e->step;
            break;
        case 5:
            break;
        }
        e->rotation.z += SPIN[e->step][e->side];
        if (++e->hit_timer >= 60) {
            e->hit = 0;
            e->hit_timer = 0;
        }
        if (((Anchor *)stage_control.controllers[e->index])->phase == 2) {
            e->phase = 2;
            e->anchor = 0;
            e->flags |= 1024;
            e->alpha = 1.0f;
            e->velocity.y = 5.0f;
            e->velocity.z = 5.0f;
            if (e->side == 0)
                e->velocity.x = 5.0f;
            else
                e->velocity.x = -5.0f;
            e->timer = 600;
            e->link = 0;
        }
        break;
    case 2:
        e->velocity.y -= 0.3f;
        e->velocity.z -= 0.7f;
        vector3_add(&e->position, &e->position, &e->velocity);
        if (e->side == 1)
            e->rotation.x += 182;
        if (e->position.y < -1500.0f) {
            e->alpha = (e->position.y + 2300.0f) / 800.0f;
            if (e->alpha < 0.0f)
                e->alpha = 0.0f;
        }
        if (--e->timer <= 0)
            e->phase = 3;
        break;
    case 3:
        object_destroy_and_unlink(e);
    }
}
