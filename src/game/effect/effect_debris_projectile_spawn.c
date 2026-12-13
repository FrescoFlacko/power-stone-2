/* @unit 0c0de874-0c0deb00 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Spawn a spinning debris projectile at a position: launched along the angle at the given speed,
   decelerating horizontally with a light upward pull; the kind selects the trail effect. */
typedef struct Model {
    char pad0[6];
    short flags;
    char pad8[16];
    Vec3 offset;
    char pad24[0x80 - 0x24];
    int spin;
    Vec3 scale;
} Model;
typedef struct Obj Obj;
struct Obj {
    char pad0;
    signed char id, kind;
    char pad3;
    void (*callback)(Obj *);
    char pad8[0x14 - 8];
    signed char phase, subphase;
    char pad16[6];
    short timer, count;
    char pad20[0x28 - 0x20];
    Vec3 position;
    int pitch, heading;
    char pad3c[4];
    Vec3 scale, velocity, acceleration;
    char pad64[0xa9 - 0x64];
    signed char layer;
    char padaa[2];
    short draw;
    char padae[0xc4 - 0xae];
    Model *models[1];
};
extern int rand(void);
extern int effect_model_bank;
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void actor_select_stage_animation(Obj *, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void effect_debris_spin_and_pulse(Obj *);
extern void audio_send_indexed_command_pair(int, int);
extern void object_destroy_and_unlink(Obj *);

void effect_spawn_debris_projectile(Vec3 *position, int angle, int kind, int speed)
{
    Obj *o;
    Model *m;
    float velocity = (float)speed;
    float drag;
    if (kind)
        o = object_create_with_initializer(1, 0, 1);
    else
        o = object_create_with_initializer(5, 0, 1);
    if (!o)
        return;
    m = o->models[0];
    model_bank_bind_single_part(m, 0, 9, effect_model_bank);
    o->id = -1;
    o->kind = kind;
    o->callback = effect_debris_spin_and_pulse;
    o->draw = 1;
    o->layer = 33;
    if (kind) {
        actor_select_stage_animation(o, 3);
        collision_body_config_set(o, 3, 9, 0, 256, 15, 0, -16);
    }
    o->position = *position;
    o->heading = angle;
    o->velocity.z = velocity * math_cos_angle16(angle);
    o->velocity.x = velocity * math_sin_angle16(angle);
    o->velocity.y = -1.0f;
    drag = -0.033333335f;
    o->acceleration.x = o->velocity.x * drag;
    o->acceleration.y = 0.1f;
    o->acceleration.z = o->velocity.z * drag;
    o->scale.z = 1.0f;
    o->scale.y = 1.0f;
    o->scale.x = 1.0f;
    m->flags = 569;
    m->spin = (int)((float)(rand() % 20 * 18) * 65536.0f / 360.0f);
    m->scale.z = 1.0f;
    m->scale.y = 1.0f;
    m->scale.x = 1.0f;
    m->offset.x = 0.0f;
    m->offset.y = 0.0f;
    m->offset.z = 0.0f;
}

void effect_debris_burst_emitter_tick(Obj *o)
{
    int kind;

    switch (o->phase) {
    case 0:
        o->phase++;
        o->timer = 60;
        o->count = 5;
    case 1:
        switch (o->subphase) {
        case 0:
            if (!(o->timer & 7))
                effect_spawn_debris_projectile(&o->position, o->heading, 0, o->count);
            if (--o->timer <= 0) {
                o->subphase++;
                o->timer = 90;
                audio_send_indexed_command_pair(81, 0);
            }
            return;
        case 1:
            if (!(o->timer & 1)) {
                o->count++;
                {
                    if (!(o->timer & 3))
                        kind = 1;
                    else
                        kind = 0;
                    effect_spawn_debris_projectile(&o->position, o->heading, kind, o->count);
                }
            }
            if (o->count >= 30.0f)
                o->subphase++;
            break;
        default:
            if (!(o->timer & 1)) {
                if (!(o->timer & 3))
                    kind = 1;
                else
                    kind = 0;
                effect_spawn_debris_projectile(&o->position, o->heading, kind, o->count);
            }
            break;
        }
        if (--o->timer <= 0)
            object_destroy_and_unlink(o);
    }
}
