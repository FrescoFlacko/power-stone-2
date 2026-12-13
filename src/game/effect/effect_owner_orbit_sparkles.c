/* @unit 0c16ac5c-0c16af78 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Spawn three orbiting sparkles at an owner: each circles at its own start angle, grows in, spins its two
   models for 120 frames and shrinks away; skipped early on the demo stage. */
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, player, index;
    char pad3;
    void (*callback)(Obj *);
    char pad8[20 - 8];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad58[0xa8 - 0x58];
    signed char enabled, layer;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *models[2];
};
typedef struct {
    char pad0[14];
    signed char sparkle_effect;
} SparkleConfig; /* only +14 is read (0x73 in the image) */
extern SparkleConfig effect_orbit_sparkles_config;
extern signed char current_stage, stage_layout_switching;
extern int effect_model_bank;
extern int model_bank_get_part_count(int, int);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void actor_select_default_animation(Obj *, int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
void effect_orbit_sparkle_tick(Obj *e);

void effect_orbit_sparkles_spawn(Obj *owner);

void effect_orbit_sparkles_spawn(Obj *owner)
{
    int i;
    int ownerless = -1;
    Obj *e;
    int *resource = &effect_model_bank;
    SparkleConfig *t;
    for (t = &effect_orbit_sparkles_config, i = 0; i < 3; ++i) {
        int model = model_bank_get_part_count(68, *resource);
        if ((e = object_create_with_initializer(1, 0, model)) != 0) {
            e->callback = effect_orbit_sparkle_tick;
            e->player = ownerless;
            e->index = i;
            model_bank_bind_object_parts(e, 68, *resource);
            e->enabled = 1;
            e->flags = 31;
            e->layer = 33;
            e->scale.z = 1.0f;
            e->scale.x = e->scale.y = 1.0f;
            e->position = owner->position;
            actor_select_default_animation(e, t->sparkle_effect);
            collision_body_config_set(e, 3, 17, 0, 256, 15, 15, -16);
        }
    }
}

void effect_orbit_sparkle_tick(Obj *e)
{
    float scale_step, orbit_speed;
    float (*cosine)(int), (*sine)(int);
    int turn;

    if (!current_stage && stage_layout_switching)
        e->phase = 4;
    cosine = math_sin_angle16;
    turn = -546;
    sine = math_cos_angle16;
    orbit_speed = 5.0f;
    scale_step = 0.01f;
    switch (e->phase) {
    case 0: {
        float initial_scale;
        e->rotation.y = (float)e->index * 7864320.0f / 360.0f;
        initial_scale = 0.3f;
        e->scale.z = e->scale.y = e->scale.x = initial_scale;
    }
        e->phase++;
        break;
    case 1:
        e->rotation.y += turn;
        e->velocity.x = sine(e->rotation.y) * orbit_speed;
        e->velocity.z = cosine(e->rotation.y) * orbit_speed;
        e->position.x += e->velocity.x;
        e->position.z += e->velocity.z;
        {
            Model *part = e->models[0];
            part->rotation.y += 3094;
        }
        {
            Model *part = e->models[1];
            part->rotation.y += 2366;
        }
        e->scale.x += scale_step;
        e->scale.y += scale_step;
        e->scale.z += scale_step;
        if (e->scale.x < 1.0f)
            return;
        e->timer = 120;
        e->phase++;
        break;
    case 2:
        e->rotation.y += turn;
        e->velocity.x = sine(e->rotation.y) * orbit_speed;
        e->velocity.z = cosine(e->rotation.y) * orbit_speed;
        e->position.x += e->velocity.x;
        e->position.z += e->velocity.z;
        {
            Model *part = e->models[0];
            part->rotation.y += 3094;
        }
        {
            Model *part = e->models[1];
            part->rotation.y += 2366;
        }
        if (--e->timer != 0)
            return;
        e->phase++;
        break;
    case 3:
        e->rotation.y += turn;
        e->velocity.x = sine(e->rotation.y) * orbit_speed;
        e->velocity.z = cosine(e->rotation.y) * orbit_speed;
        e->position.x += e->velocity.x;
        e->position.z += e->velocity.z;
        {
            Model *part = e->models[0];
            part->rotation.y += 3094;
        }
        {
            Model *part = e->models[1];
            part->rotation.y += 2366;
        }
        e->scale.x -= scale_step;
        e->scale.y -= scale_step;
        e->scale.z -= scale_step;
        if (e->scale.x > 0.0f)
            return;
        e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
