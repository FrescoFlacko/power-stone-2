/* @unit 0c14cff8-0c14d1dc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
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
    char pad16[5];
    signed char sequence;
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
    char pad260[38];
    short marker;
    char pad300[752];
    struct {
        Vec3 target;
        float distance;
    } state;
};

extern Obj *object_create_with_initializer(int, int, int);
extern int effect_model_bank, effect_bouncing_particle_yaws[];
extern signed char effect_bouncing_particle_flags[];
extern float math_sin_angle16(int), math_cos_angle16(int);
extern int rand(void);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void effect_update_bouncing_particle(Obj *);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void actor_select_player_animation(Obj *, int);
void effect_spawn_bouncing_particles(void *parent, signed char variant)
{
    Obj *owner = (Obj *)parent;
    const int enabled = 1;
    register Obj *e;
    int i;

    for (i = 0; 10 > i;) {
        if ((e = object_create_with_initializer(enabled, 0, enabled)) != 0) {
            model_bank_bind_single_part(e->models[0], 0, 71, effect_model_bank);
            e->id = owner->id;
            e->variant = variant;
            e->enabled = enabled;
            e->flags = 31;
            e->kind = 33;
            e->head.callback = effect_update_bouncing_particle;
            e->owner = owner;
            e->position = owner->position;
            e->rotation = owner->rotation;
            e->rotation.y += effect_bouncing_particle_yaws[i];
            e->position.x += math_sin_angle16(e->rotation.y) * 80.0f;
            e->position.z += math_cos_angle16(e->rotation.y) * 80.0f;
            e->position.y += 150.0f;
            e->scale.x = 1.0f;
            e->scale.y = 1.0f;
            e->scale.z = 1.0f;
            e->velocity.x = math_sin_angle16(e->rotation.y) * 25.0f;
            e->velocity.z = math_cos_angle16(e->rotation.y) * 25.0f;
            e->origin.x = e->origin.z = 0.0f;
            e->rotation.y = rand() % 100;
            e->timer = 150;
            collision_body_config_set(e, enabled, 49, 0, 256, ~(1 << e->id), 0, 240);
            e->sequence = i;
            if (!effect_bouncing_particle_flags[i]) {
                e->marker = 0;
                e->delay = 8;
            }
            actor_select_player_animation(e, 96);
            e->models[0]->active = enabled;
            e->models[0]->flags = enabled;
        }
        i++;
    }
}
