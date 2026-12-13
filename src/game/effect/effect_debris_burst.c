/* @unit 0c150c68-0c1512a0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Rgba Color;
typedef ModelPartMotion Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};


extern Obj *object_create_with_initializer(int, int, int);
extern int effect_model_bank;
extern void model_bank_bind_single_part(Model *, int, int, int),
    model_bank_bind_part_origin(Model *, int, int, int), object_destroy_and_unlink(Obj *);
typedef struct {
    signed char frames, anim;
    unsigned char next;
} AnimStep;
extern AnimStep effect_anim_step_table[];
void effect_puff_expand_fade_tick(Obj *e)
{
    float growth = 0.10000000149011612f, fade;
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->enabled = 1;
        e->models[0]->active = 1;
        e->scale.x = e->scale.y = e->scale.z = (e->variant + 1) * growth;
        e->flags |= 512;
        e->red = 1;
        e->green = 1;
        e->blue = 1;
    case 1:
        e->scale.x += growth;
        e->scale.y += growth;
        e->scale.z += growth;
        fade = 0.05000000074505806f;
        e->red -= fade;
        e->green -= fade;
        e->blue -= fade;
        if (!(e->red > 0.0f)) {
            ++e->phase;
            e->red = 0;
            e->green = 0;
            e->blue = 0;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_puff_spawn_at(signed char variant, Vec3 *pos)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    model_bank_bind_part_origin(e->models[0], 0, 31, effect_model_bank);
    e->id = -1;
    e->head.callback = effect_puff_expand_fade_tick;
    e->flags = 31;
    e->kind = 33;
    e->position = *pos;
    e->variant = variant;
}
void effect_debris_bounce_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->enabled = 1;
        e->models[0]->active = 1;
        e->timer = 120;
        e->origin.y = e->position.y;
    case 1:
        e->velocity.y -= 2;
        e->position.x += e->velocity.x;
        e->position.y += e->velocity.y;
        e->position.z += e->velocity.z;
        if (!(e->position.y > e->origin.y)) {
            e->position.y = e->origin.y;
            ++e->phase;
            effect_puff_spawn_at(0, &e->position);
        }
        if (--e->timer == 0)
            e->phase = 99;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
typedef struct {
    signed char bytes[12];
} ModelSetup;
extern ModelSetup effect_debris_model_setup;
void effect_debris_spawn(signed char variant, Vec3 *pos, Vec3 *velocity)
{
    Obj *e;
    ModelSetup setup;
    setup = effect_debris_model_setup;
    if ((e = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    model_bank_bind_single_part(e->models[0], 1, 31, effect_model_bank);
    e->id = 0;
    e->head.callback = effect_debris_bounce_tick;
    e->flags = 49;
    e->kind = 33;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    e->position = *pos;
    e->velocity = *velocity;
    e->variant = variant;
}
void effect_anim_steps_reset(Obj *e)
{
    e->delay = 0;
    e->index = effect_anim_step_table[e->delay].frames;
    model_bank_bind_part_origin(e->models[0], effect_anim_step_table[e->delay].anim, 26,
                                effect_model_bank);
}

void effect_anim_steps_advance(Obj *e)
{
    if (--e->index == 0) {
        if (effect_anim_step_table[e->delay].next != 255)
            e->delay++;
        e->index = effect_anim_step_table[e->delay].frames;
        model_bank_bind_part_origin(e->models[0], effect_anim_step_table[e->delay].anim, 26,
                                    effect_model_bank);
    }
}

typedef struct {
    char reserved[64];
    float x, y, z, vx, vy, vz, ax, ay, az;
} Motion;
void effect_integrate_velocity_accel(Motion *p)
{
    p->x += p->vx;
    p->y += p->vy;
    p->z += p->vz;
    p->vx += p->ax;
    p->vy += p->ay;
    p->vz += p->az;
}

extern int rand(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

void effect_debris_burst_tick(Obj *e)
{
    int count, i, angle, speed;
    Vec3 velocity;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->models[0]->active = 1;
        count = rand() % 3 + 3;
        for (i = 0; i < count; i++) {
            angle = (rand() % 16) * 4096;
            speed = rand() % 4 + (e->variant + 1) * 4;
            if (speed > 20)
                speed = 20;
            velocity.x = math_sin_angle16(angle) * (float)speed;
            velocity.z = math_cos_angle16(angle) * (float)speed;
            velocity.y = (float)(rand() % 5 + speed);
            effect_debris_spawn(e->variant, &e->position, &velocity);
        }
        effect_anim_steps_reset(e);
        e->scale.y = 0.0f;
        e->scale.x = e->scale.z = 1.0f;
        e->velocity.y = 0.0f;
        e->origin.y = 0.5f;
        e->origin.z = e->origin.x = 0.05f;
        e->flags |= 512;
        e->blue = e->green = e->red = 1.0f;
    case 1:
        e->rotation.y += 256;
        switch (e->subphase) {
        case 0:
            effect_integrate_velocity_accel((Motion *)e);
            if (!((float)e->variant > e->scale.x))
                e->scale.x = (float)e->variant;
            if (!((float)e->variant > e->scale.z))
                e->scale.z = (float)e->variant;
            if (!((float)e->variant * 1.5f > e->scale.y)) {
                e->subphase++;
                e->scale.y = (float)e->variant * 1.5f;
                e->origin.y = -0.025f;
                e->origin.x = 0.02f;
                e->origin.z = 0.02f;
                e->velocity.y = e->velocity.z = e->velocity.x = 0.0f;
                effect_puff_spawn_at(e->variant + 2, &e->position);
            }
            break;
        case 1:
            effect_anim_steps_advance(e);
            effect_integrate_velocity_accel((Motion *)e);
            if (e->scale.y < 0.0f) {
                e->scale.x = e->scale.y = e->scale.z = 0.0f;
                e->phase++;
            }
            if (!(e->scale.y > 10.0f)) {
                e->red -= 0.05f;
                e->green -= 0.05f;
                e->blue -= 0.05f;
            }
            if (!(e->red > 0.0f))
                e->blue = e->green = e->red = 0.0f;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
