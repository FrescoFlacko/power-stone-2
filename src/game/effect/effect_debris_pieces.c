/* @unit 0c165188-0c165560 @fill 00 @poolalign 4 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char state, phase;
    char pad22[6];
    short timer, counter;
    char pad32[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 accel;
    char pad100[68];
    signed char visible;
    unsigned char priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[1];
};
extern int effect_model_bank;
typedef struct {
    char pad0[14];
    signed char effect;
    char pad15[11];
} EffectRow;
extern EffectRow effect_debris_piece_anims[];
extern int rand(void);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Obj *);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void actor_select_default_animation(Obj *, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

void effect_debris_piece_tick(Obj *o);
/* manual: spawns a spark burst at a point, nudged by a random angle pair, with its draw setup. */
void effect_spawn_random_offset_tilt(int idx, int pos);

/* manual: flying shot handler: sets up two parts, spins, grows the second, moves by its velocity; bursts on a hit or at the end of its range. */
void effect_tick_spinning_tilt_emitter(int obj);

/* manual: spawns the flying shot from one point toward another: faces it, sets a 5-unit velocity along it and the range in frames. */
void effect_spawn_aimed_tilt_shot(int idx, int to, int from);

/* manual: debris piece: grows in, then falls bouncing off the walls at +-5 with a random loss, then shrinks out. */
void effect_debris_piece_tick(Obj *o)
{
    Part *p = o->parts[0];
    switch (o->state) {
    case 0:
        ++o->state;
        o->visible = 1;
        o->timer = rand() % 18 + 28;
        o->counter = rand() % 10 + 7;
        /* fall through */
    case 1:
        switch (o->phase) {
        case 0:
            if (o->counter != 0) {
                p->scale.x += 0.04f;
                p->scale.y = p->scale.z = p->scale.x;
                --o->counter;
            }
            p->red += 0.08f;
            if (p->red > 1.0f)
                p->red = 1.0f;
            p->green = p->blue = p->red;
            if (--o->timer <= 0) {
                o->timer = rand() % 15 + 30;
                ++o->phase;
            }
            break;
        case 1:
            if (o->accel.x < 0.0f) {
                if (-5.0f > o->velocity.x)
                    o->accel.x *= -0.6f - (float)(rand() % 3) * 0.1f;
            } else if (o->velocity.x > 5.0f) {
                o->accel.x *= -0.6f - (float)(rand() % 3) * 0.1f;
            }
            if (o->accel.z < 0.0f) {
                if (-5.0f > o->velocity.z)
                    o->accel.z *= -0.6f - (float)(rand() % 3) * 0.1f;
            } else if (o->velocity.z > 5.0f) {
                o->accel.z *= -0.6f - (float)(rand() % 3) * 0.1f;
            }
            if (--o->timer <= 0) {
                ++o->phase;
                o->timer = 0;
            }
            break;
        default:
            p->green = p->blue = p->red -= 0.05f;
            if (++o->timer >= 10) {
                ++o->state;
                o->timer = 0;
            }
        }
        vector3_add_in_place(&o->position, &o->velocity);
        vector3_add_in_place(&o->velocity, &o->accel);
        return;
    default:
        object_destroy_and_unlink(o);
        return;
    }
}

/* manual: spawns a debris piece at a point, thrown along an angle with gravity and a random spin. */
void effect_debris_piece_spawn(Vec3 *pos, int ang, int idx, int flag)
{
    Obj *o;
    Part *p;
    int m;
    if (flag != 0)
        o = object_create_with_initializer(1, 0, 1);
    else
        o = object_create_with_initializer(5, 0, 1);
    if (o == 0)
        return;
    p = o->parts[0];
    model_bank_bind_single_part(p, 0, 46, effect_model_bank);
    o->id = idx;
    o->variant = flag;
    o->callback = effect_debris_piece_tick;
    o->mask = 15;
    o->priority = 33;
    if (idx < 0)
        m = 15;
    else
        m = ~(1 << idx);
    if (flag != 0) {
        actor_select_default_animation(o, effect_debris_piece_anims[0].effect);
        collision_body_config_set(o, 3, 9, 0, 256, m, 0, -16);
    }
    o->position = *pos;
    o->rotation.y = ang;
    o->velocity.z = math_cos_angle16(ang) * 18.0f;
    o->velocity.x = math_sin_angle16(ang) * 18.0f;
    o->velocity.y = 0.0f;
    o->accel.x = -(o->velocity.x / 45.0f);
    o->accel.y = 0.1f;
    o->accel.z = -(o->velocity.z / 45.0f);
    o->scale.x = o->scale.y = o->scale.z = 1.0f;
    p->flags = 575;
    p->rotation.z = (int)((float)(rand() % 20 * 18) * 65536.0f / 360.0f);
    p->scale.x = p->scale.y = p->scale.z = 0.1f;
    p->red = p->green = p->blue = 0.0f;
    p->active = 1;
}
