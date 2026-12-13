/* @unit 0c15a404-0c15b42c @fill 00 -extra=a=400 */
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
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, accel;
    char pad64[0xa8 - 0x64];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model *models[16];
};
extern int effect_model_bank;
extern int effect_puff_timing[];
extern float effect_puff_scales[8];
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Obj *);
extern float effect_second_puff_burst_speed;
extern float effect_second_puff_speed_scale;
extern int rand(void);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);

/* Animated sprite that grows along the effect_puff_scales range, moves ballistically and fades out over the table's last window. */
void effect_growing_puff_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->models[0]->active = 1;
    case 1:
        model_bank_bind_single_part(e->models[0], e->frame & 7, 9, effect_model_bank);
        e->scale.x = e->scale.y = e->scale.z =
            effect_puff_scales[0] +
            (effect_puff_scales[1] - effect_puff_scales[0]) * e->timer / effect_puff_timing[4];
        vector3_add_in_place(&e->position, &e->velocity);
        vector3_add_in_place(&e->velocity, &e->accel);
        if (e->timer % effect_puff_timing[2] == effect_puff_timing[2] - 1) {
            e->frame++;
        }
        e->timer++;
        if (e->timer == effect_puff_timing[3]) {
            e->phase++;
        }
        break;
    case 2:
        model_bank_bind_single_part(e->models[0], e->frame & 7, 9, effect_model_bank);
        e->colour.red = e->colour.green = e->colour.blue =
            -((float)(e->timer - effect_puff_timing[3]) /
              (effect_puff_timing[4] - effect_puff_timing[3])) +
            1.0f;
        e->scale.x = e->scale.y = e->scale.z =
            effect_puff_scales[0] +
            (effect_puff_scales[1] - effect_puff_scales[0]) * e->timer / effect_puff_timing[4];
        vector3_add_in_place(&e->position, &e->velocity);
        vector3_add_in_place(&e->velocity, &e->accel);
        if (e->timer % effect_puff_timing[2] == effect_puff_timing[2] - 1) {
            e->frame++;
        }
        e->timer++;
        if (e->timer == effect_puff_timing[4]) {
            e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_growing_puff_spawn(Vec3 *position, Vec3 *velocity, Vec3 *accel)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part(o->models[0], 0, 9, effect_model_bank);
        o->id = -1;
        o->callback = effect_growing_puff_tick;
        o->flags = 0x23f;
        o->kind = 33;
        o->position = *position;
        o->velocity = *velocity;
        o->accel = *accel;
        o->colour.red = o->colour.green = o->colour.blue = 1.0f;
        o->scale.x = o->scale.y = o->scale.z = effect_puff_scales[0];
    }
}

void effect_second_puff_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->models[0]->active = 1;
    case 1:
        model_bank_bind_single_part(e->models[0], e->frame & 7, 9, effect_model_bank);
        e->scale.x = e->scale.y = e->scale.z =
            effect_puff_scales[2] +
            (effect_puff_scales[3] - effect_puff_scales[2]) * e->timer / effect_puff_timing[7];
        vector3_add_in_place(&e->position, &e->velocity);
        vector3_add_in_place(&e->velocity, &e->accel);
        if (e->timer % effect_puff_timing[5] == effect_puff_timing[5] - 1) {
            e->frame++;
        }
        e->timer++;
        if (e->timer == effect_puff_timing[6]) {
            e->phase++;
        }
        break;
    case 2:
        model_bank_bind_single_part(e->models[0], e->frame & 7, 9, effect_model_bank);
        e->colour.red = e->colour.green = e->colour.blue =
            -((float)(e->timer - effect_puff_timing[6]) /
              (effect_puff_timing[7] - effect_puff_timing[6])) +
            1.0f;
        e->scale.x = e->scale.y = e->scale.z =
            effect_puff_scales[2] +
            (effect_puff_scales[3] - effect_puff_scales[2]) * e->timer / effect_puff_timing[7];
        vector3_add_in_place(&e->position, &e->velocity);
        vector3_add_in_place(&e->velocity, &e->accel);
        if (e->timer % effect_puff_timing[5] == effect_puff_timing[5] - 1) {
            e->frame++;
        }
        e->timer++;
        if (e->timer == effect_puff_timing[7]) {
            e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_second_puff_spawn(Vec3 *position, Vec3 *velocity, Vec3 *accel)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part(o->models[0], 0, 9, effect_model_bank);
        o->id = -1;
        o->callback = effect_second_puff_tick;
        o->flags = 0x23f;
        o->kind = 33;
        o->position = *position;
        o->velocity = *velocity;
        o->accel = *accel;
        o->colour.red = o->colour.green = o->colour.blue = 1.0f;
        o->scale.x = o->scale.y = o->scale.z = effect_puff_scales[2];
    }
}

void effect_growing_puff_emitter_tick(Obj *e)
{
    Vec3 position, velocity, accel;
    int angle[3];
    float r;
    switch (e->phase) {
    case 0:
        e->phase++;
        angle[0] = rand() % 16 * 4096;
        angle[1] = rand() % 16 * 4096;
        angle[2] = rand() % 16 * 4096;
        r = effect_puff_scales[4] * ((long)rand() % effect_puff_timing[10]) /
            effect_puff_timing[10];
        position.x = e->position.x + math_cos_angle16(angle[0]) * r;
        position.y = e->position.y + math_sin_angle16(angle[1]) * r;
        position.z =
            e->position.z + math_sin_angle16(angle[2]) *
                                (effect_puff_scales[4] * ((long)rand() % effect_puff_timing[10]) /
                                 effect_puff_timing[10]);
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        accel = velocity;
        effect_growing_puff_spawn(&position, &velocity, &accel);
    case 1:
        if (e->timer % effect_puff_timing[9] == effect_puff_timing[9] - 1) {
            angle[0] = rand() % 16 * 4096;
            angle[1] = rand() % 16 * 4096;
            angle[2] = rand() % 16 * 4096;
            r = effect_puff_scales[4] * ((long)rand() % effect_puff_timing[10]) /
                effect_puff_timing[10];
            position.x = e->position.x + math_cos_angle16(angle[0]) * r;
            position.y = e->position.y + math_sin_angle16(angle[1]) * r;
            position.z = e->position.z +
                         math_sin_angle16(angle[2]) *
                             (effect_puff_scales[4] * ((long)rand() % effect_puff_timing[10]) /
                              effect_puff_timing[10]);
            velocity.x = 0.0f;
            velocity.y = 0.0f;
            velocity.z = 0.0f;
            accel = velocity;
            effect_growing_puff_spawn(&position, &velocity, &accel);
        }
        if (e->timer == effect_puff_timing[8]) {
            e->phase++;
        } else {
            e->timer++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_growing_puff_emitter_spawn(Vec3 *position)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 0)) != 0) {
        o->id = -1;
        o->callback = effect_growing_puff_emitter_tick;
        o->kind = 33;
        o->position = *position;
    }
}

void effect_second_puff_burst_tick(Obj *e)
{
    Vec3 velocity, accel;
    int angle[3];
    int *a;
    switch (e->phase) {
    case 0:
        e->phase++;
        a = angle;
        a[0] = rand() % 16 * 4096;
        a[1] = rand() % 16 * 4096;
        a[2] = rand() % 16 * 4096;
        velocity.x = e->velocity.x * effect_second_puff_speed_scale;
        velocity.y = e->velocity.y * effect_second_puff_speed_scale;
        velocity.z = e->velocity.z * effect_second_puff_speed_scale;
        accel.x = 0.0f;
        accel.y = 0.0f;
        accel.z = 0.0f;
        effect_second_puff_spawn(&e->position, &velocity, &accel);
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_second_puff_burst_spawn(Vec3 *position, Vec3 *velocity, Vec3 *accel)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 0)) != 0) {
        o->id = -1;
        o->callback = effect_second_puff_burst_tick;
        o->position = *position;
        o->velocity = *velocity;
        o->accel = *accel;
    }
}

void effect_puff_burst_scatter_tick(Obj *e)
{
    Vec3 velocity, accel;
    int angle[3];
    int i;
    switch (e->phase) {
    case 0:
        e->phase++;
        for (i = 0; i < effect_puff_timing[14]; i++) {
            angle[0] = rand() % 16 * 4096;
            angle[1] = rand() % 16 * 4096;
            angle[2] = rand() % 16 * 4096;
            velocity.x = math_cos_angle16(angle[0]);
            velocity.y = math_sin_angle16(angle[1]);
            velocity.z = math_sin_angle16(angle[2]);
            velocity.x *= effect_puff_scales[6];
            velocity.y *= effect_puff_scales[6];
            velocity.z *= effect_puff_scales[6];
            accel.x = effect_puff_scales[7];
            accel.y = effect_puff_scales[7];
            accel.z = effect_puff_scales[7];
            effect_second_puff_burst_spawn(&e->position, &velocity, &accel);
        }
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_puff_burst_scatter_spawn(Vec3 *position)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 0)) != 0) {
        o->id = -1;
        o->callback = effect_puff_burst_scatter_tick;
        o->position = *position;
    }
}

void effect_puff_sequence_tick(Obj *e)
{
    Vec3 position;
    switch (e->phase) {
    case 0:
        e->phase++;
        position = e->position;
        effect_puff_burst_scatter_spawn(&position);
    case 1:
        if (e->timer == effect_puff_timing[0]) {
            e->phase++;
        } else {
            e->timer++;
        }
        break;
    case 2:
        e->phase++;
        e->timer = 0;
        position = e->position;
        effect_growing_puff_emitter_spawn(&position);
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_puff_sequence_spawn_raised(Vec3 *position)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = -1;
        o->callback = effect_puff_sequence_tick;
        o->position = *position;
        o->position.y += 200.0f;
    }
}

void effect_puff_sequence_spawn(Vec3 *position)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = -1;
        o->callback = effect_puff_sequence_tick;
        o->position = *position;
    }
}

/* Blue variant of effect_growing_puff_spawn: same growing puff update, colour (0, 0, 1). */
void effect_blue_puff_spawn(Vec3 *position, Vec3 *velocity, Vec3 *accel)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part(o->models[0], 0, 9, effect_model_bank);
        o->id = -1;
        o->callback = effect_growing_puff_tick;
        o->flags = 0x23f;
        o->kind = 33;
        o->position = *position;
        o->velocity = *velocity;
        o->accel = *accel;
        o->colour.red = 0.0f;
        o->colour.green = 0.0f;
        o->colour.blue = 1.0f;
        o->scale.x = o->scale.y = o->scale.z = effect_puff_scales[0];
    }
}

/* Moving emitter of blue puffs: one puff at a random offset around the emitter on the first frame and every
   effect_puff_timing[9] frames, while the emitter drifts with its velocity until effect_puff_timing[8] frames have passed. */
void effect_blue_puff_emitter_tick(Obj *e)
{
    Vec3 position, velocity, accel;
    int angle[3];
    float r;
    switch (e->phase) {
    case 0:
        e->phase++;
        angle[0] = rand() % 16 * 4096;
        angle[1] = rand() % 16 * 4096;
        angle[2] = rand() % 16 * 4096;
        r = effect_puff_scales[4] * ((long)rand() % effect_puff_timing[10]) /
            effect_puff_timing[10];
        r /= 2.0f;
        position.x = e->position.x + math_cos_angle16(angle[0]) * r;
        position.y = e->position.y + math_sin_angle16(angle[1]) * r;
        position.z =
            e->position.z + math_sin_angle16(angle[2]) *
                                (effect_puff_scales[4] * ((long)rand() % effect_puff_timing[10]) /
                                 effect_puff_timing[10]);
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        accel = velocity;
        effect_blue_puff_spawn(&position, &velocity, &accel);
    case 1:
        if (e->timer % effect_puff_timing[9] == effect_puff_timing[9] - 1) {
            angle[0] = rand() % 16 * 4096;
            angle[1] = rand() % 16 * 4096;
            angle[2] = rand() % 16 * 4096;
            r = effect_puff_scales[4] * ((long)rand() % effect_puff_timing[10]) /
                effect_puff_timing[10];
            r /= 2.0f;
            position.x = e->position.x + math_cos_angle16(angle[0]) * r;
            position.y = e->position.y + math_sin_angle16(angle[1]) * r;
            position.z = e->position.z +
                         math_sin_angle16(angle[2]) *
                             (effect_puff_scales[4] * ((long)rand() % effect_puff_timing[10]) /
                              effect_puff_timing[10]);
            velocity.x = 0.0f;
            velocity.y = 0.0f;
            velocity.z = 0.0f;
            accel = velocity;
            effect_blue_puff_spawn(&position, &velocity, &accel);
        }
        vector3_add_in_place(&e->position, &e->velocity);
        if (e->timer == effect_puff_timing[8]) {
            e->phase++;
        } else {
            e->timer++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_blue_puff_emitter_spawn(Vec3 *position, Vec3 *velocity)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 0)) != 0) {
        o->id = -1;
        o->callback = effect_blue_puff_emitter_tick;
        o->kind = 33;
        o->position = *position;
        o->velocity = *velocity;
    }
}

/* Raised puff sequence: a scatter burst 200 above the object, then after effect_puff_timing[0] frames a moving
   blue-puff emitter that keeps the object's velocity; freed after effect_puff_timing[1] more frames. */
void effect_raised_puff_sequence_tick(Obj *e)
{
    Vec3 position;
    switch (e->phase) {
    case 0:
        e->phase++;
        position = e->position;
        position.y += 200.0f;
        effect_puff_burst_scatter_spawn(&position);
    case 1:
        if (e->timer == effect_puff_timing[0]) {
            e->phase++;
        } else {
            e->timer++;
        }
        break;
    case 2:
        e->phase++;
        e->timer = 0;
        position = e->position;
        position.y += 200.0f;
        effect_blue_puff_emitter_spawn(&position, &e->velocity);
    case 3:
        if (e->timer == effect_puff_timing[1]) {
            e->phase++;
        } else {
            e->timer++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
