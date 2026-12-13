/* @unit 0c14da24-0c14dbd0 @fill 00 -extra=a=400 */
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
    signed char odd;
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[18];
    int model_count;
    Model *models[16];
    char pad260[42];
    short collision_height;
};


extern Obj *object_create_with_initializer(int, int, int);
extern int rand(void);
extern int effect_model_bank, effect_eight_ring_yaws[];
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void effect_tick_eight_ring_orbit(Obj *);
extern float math_sin_angle16(int), math_cos_angle16(int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void actor_select_player_animation(Obj *, int);
void effect_spawn_eight_ring_models(Obj *owner, signed char kind)
{
    int i;
    Obj *e;
    float t;
    for (i = 0; i < 8; i++) {
        if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
            model_bank_bind_single_part(e->models[0], rand() % 14, 81, effect_model_bank);
            e->models[0]->active = 1;
            e->models[0]->flags = 1;
            e->id = owner->id;
            e->variant = kind;
            e->enabled = 1;
            e->flags = 31;
            e->kind = 33;
            e->head.callback = effect_tick_eight_ring_orbit;
            e->owner = owner;
            e->rotation = owner->rotation;
            e->rotation.y += effect_eight_ring_yaws[i];
            e->acceleration.x = 50.0f;
            e->position.x = owner->position.x + e->acceleration.x * math_sin_angle16(e->rotation.y);
            e->position.z = owner->position.z + e->acceleration.x * math_cos_angle16(e->rotation.y);
            e->position.y = owner->position.y + 100.0f;
            e->scale.x = 0.5f;
            e->scale.y = 0.5f;
            e->scale.z = 0.5f;
            e->timer = 10;
            e->frame = 20;
            if ((e->odd = i % 2) != 0) {
                collision_body_config_set(e, 1, 48, 0, 256, ~(1 << e->id), 0, 240);
                actor_select_player_animation(e, 98);
            }
            e->collision_height = 0;
        }
    }
}
