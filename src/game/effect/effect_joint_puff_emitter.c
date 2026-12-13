/* @unit 0c1267e0-0c12695c @fill 00 -extra=a=400 */
#include "ps2_math.h"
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
    Vec3 position, rotation, scale;
    char pad4c[28];
    void *anchor;
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[18];
    int model_count;
    Obj *models[16];
};

typedef struct {
    int frame, bank;
} ModelConfig;
extern ModelConfig effect_joint_puff_part_models[];
extern short effect_joint_puff_emit_frames[];
extern int player_effect_model_banks[];
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Obj *, int, int, int);
extern void vec3_transform_vector_with_matrix(Vec3 *, Vec3 *);
extern void smoke_puff_spawn_single_sized(Vec3 *, int, float);
extern void object_destroy_and_unlink(Obj *);
void effect_tick_joint_puff_emitter(Obj *);
void effect_spawn_joint_puff_emitter(Obj *owner, int lifetime)
{
    Obj *e;
    int i;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        for (i = 0; i < e->model_count; i++) {
            model_bank_bind_single_part(e->models[i], effect_joint_puff_part_models[i].frame,
                                        effect_joint_puff_part_models[i].bank,
                                        player_effect_model_banks[owner->id]);
            e->models[i]->anchor = &owner->models[12]->position;
        }
        e->enabled = 1;
        e->flags = 15;
        e->kind = owner->kind;
        e->id = owner->id;
        e->head.callback = effect_tick_joint_puff_emitter;
        e->timer = 0;
        e->frame = lifetime;
        e->delay = 0;
    }
}
void effect_tick_joint_puff_emitter(Obj *e)
{
    Vec3 position;
    switch (e->phase) {
    case 0:
        e->phase++;
    case 1:
        e->timer++;
        if (e->timer == effect_joint_puff_emit_frames[e->delay]) {
            position.x = -5.0f;
            position.y = -21.0f;
            position.z = 18.0f;
            vec3_transform_vector_with_matrix(&position, &e->models[0]->position);
            smoke_puff_spawn_single_sized(&position, 0, 0.125f);
            e->delay++;
        }
        if (e->timer >= e->frame)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
