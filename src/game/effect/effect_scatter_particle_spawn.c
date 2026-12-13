/* @unit 0c14b20c-0c14b39c @fill 00 -extra=a=400 */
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
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad58[20];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[18];
    int model_count;
    struct {
        Model *p[16];
    } models;
};

extern Obj *object_create_with_initializer(int, int, int);
extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int player_model_banks_b[][2];
extern void effect_tick_scatter_particle_wobble(Obj *);
extern int rand(void);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern void vec3_scale_components(Vec3 *, float, float, float);
void effect_spawn_scatter_particle(Obj *owner)
{
    Obj *e;
    unsigned offset;
    if ((e = object_create_with_initializer(5, 0, 2)) != 0) {
        {
            int i;
            for (i = 0; i < 2; i++) {
                Model *m = e->models.p[i];
                model_bank_bind_single_part(m, 8, 10, player_model_banks_b[owner->id][0]);
                m->flags = 31;
            }
        }
        e->head.callback = effect_tick_scatter_particle_wobble;
        e->id = owner->id;
        e->enabled = 1;
        e->flags = 33;
        e->kind = 33;
        e->owner = owner;
        e->position = owner->position;
        e->velocity.x = ((((float)(rand() % 32)) / 32.0f) - 0.5f) * 80.0f;
        e->velocity.y = ((((float)(rand() % 32)) / 32.0f) - 0.5f) * 80.0f;
        e->velocity.z = ((((float)(rand() % 32)) / 32.0f) - 0.5f) * 80.0f;
        vector3_add(&e->position, &e->position, &e->velocity);
        vector3_subtract(&e->velocity, &e->velocity, &owner->velocity);
        vec3_scale_components(&e->velocity, 0.10000000149011612f, 0.10000000149011612f,
                              0.10000000149011612f);
    }
}
