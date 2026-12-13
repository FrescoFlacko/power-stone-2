/* @unit 0c132ba4-0c132d28 @fill 00 -extra=a=400 */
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
    Vec3 position, rotation, scale;
    char pad4c[32];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[22];
    Model *models[16];
};


extern Obj *object_create_with_initializer(int, int, int);
extern void effect_launch_glow_fade_tick(Obj *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern int rand(void);
extern int player_effect_model_banks[];
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(Obj *, int);
extern char player_table_node12[];
#define PLAYER_ANCHOR(e) (*(Obj **)(player_table_node12 + (short)(e)->id * (short)0x3938))
void *effect_spawn_staggered_model(Obj *owner, signed char flag)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 1)) != 0) {
        e->id = owner->id;
        e->head.callback = effect_launch_glow_fade_tick;
        e->variant = flag;
        e->position = owner->position;
        e->rotation = owner->rotation;
        e->scale.x = e->scale.y = e->scale.z = 0.05000000074505806f;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        matrix_extract_origin_thunk(&PLAYER_ANCHOR(owner)->position, &e->position);
        model_bank_bind_part_origin(e->models[0], rand() % 16, 2, player_effect_model_banks[e->id]);
        e->models[0]->active = 1;
        e->models[0]->flags = 575;
        e->models[0]->scale = e->scale;
        e->models[0]->red = 0.0f;
        e->models[0]->green = 0.0f;
        e->models[0]->blue = 0.0f;
        e->owner = owner;
        collision_body_config_set(e, 1, 54, 2, 256, 0, 0, 0);
        actor_select_player_animation(e, 96);
    }
    return e;
}
void effect_spawn_staggered_model_set(Obj *owner)
{
    int i;
    Obj *e;
    for (i = 0; i < 10; i++) {
        if ((e = effect_spawn_staggered_model(owner, i)) != 0)
            e->timer = i * 5;
    }
}
