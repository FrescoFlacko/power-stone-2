/* @unit 0c132d28-0c13303c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase, step;
    char pad23[5];
    short timer, count, frame_timer, frame;
    char pad36[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 accel;
    char pad100[68];
    signed char visible;
    char pad169[27];
    Model *parts[25];
    char pad296[2];
    short masks[2];
};
extern int player_effect_model_banks[];
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);

void effect_cycle_eight_model_frames(Obj *e)
{
    if (--e->frame_timer < 0) {
        e->frame_timer = 4;
        if (++e->frame > 7)
            e->frame = 0;
        model_bank_bind_part_origin(e->parts[0], e->frame, 2, player_effect_model_banks[e->id]);
    }
}

void effect_launch_glow_fade_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        if (e->timer)
            e->timer--;
        if (e->timer)
            return;
        e->phase++;
        e->subphase = 0;
        e->timer = 40;
        e->count = 0;
        e->velocity.x = math_sin_angle16(e->rotation.y) * 40.0f;
        e->velocity.z = math_cos_angle16(e->rotation.y) * 40.0f;
        e->velocity.y = 0.0f;
        e->accel.x = e->velocity.x / -40.0f;
        e->accel.y = 0.1f;
        e->accel.z = e->velocity.z / -40.0f;
        e->scale.z = 0.01f;
        e->visible = 1;
        e->masks[0] = ~(1 << e->id);
        return;
    case 1:
        if (--e->timer == 0)
            e->phase++;
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->step = 0;
            e->count = 0;
        case 1:
            e->parts[0]->red += 0.1f;
            e->parts[0]->green += 0.1f;
            e->parts[0]->blue += 0.1f;
            e->scale.x += 0.01f;
            e->scale.y += 0.01f;
            e->scale.z += 0.01f;
            if (e->scale.x > 1.0f)
                e->scale.x = 1.0f;
            if (e->scale.y > 1.0f)
                e->scale.y = 1.0f;
            if (e->scale.z > 1.0f)
                e->scale.z = 1.0f;
            if (++e->count >= 30) {
                e->subphase++;
                e->step = 0;
                e->count = 0;
                e->velocity.y = 2.0f;
                e->masks[0] = e->masks[1] = 0;
            }
            break;
        case 2:
            e->parts[0]->red -= 0.1f;
            e->parts[0]->green -= 0.1f;
            e->parts[0]->blue -= 0.1f;
            if (++e->count >= 10) {
                e->subphase++;
                e->step = 0;
                e->count = 0;
            }
        }
        if (e->parts[0]->red > 1.0f)
            e->parts[0]->red = 1.0f;
        if (e->parts[0]->green > 1.0f)
            e->parts[0]->green = 1.0f;
        if (e->parts[0]->blue > 1.0f)
            e->parts[0]->blue = 1.0f;
        if (e->parts[0]->red < 0.0f)
            e->parts[0]->red = 0.0f;
        if (e->parts[0]->green < 0.0f)
            e->parts[0]->green = 0.0f;
        if (e->parts[0]->blue < 0.0f)
            e->parts[0]->blue = 0.0f;
        e->parts[0]->scale = e->scale;
        vector3_add_in_place(&e->position, &e->velocity);
        vector3_add_in_place(&e->velocity, &e->accel);
        effect_cycle_eight_model_frames(e);
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
