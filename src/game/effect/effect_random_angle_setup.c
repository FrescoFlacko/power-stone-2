/* @unit 0c132724-0c132880 @fill 00 -extra=a=400 */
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

extern int player_effect_model_banks[];
extern Vec3 effect_random_angle_model_rotation, effect_random_angle_model_scale;
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void effect_grow_darken_tick(Obj *);
extern int rand(void);
void effect_spawn_random_angle_model(Vec3 *position, signed char player)
{
    Obj *e;
    model_bank_get_part_count(6, player_effect_model_banks[player]);
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part(e->models[0], 0, 6, player_effect_model_banks[player]);
        e->enabled = 1;
        e->id = player;
        e->flags = 1;
        e->kind = 33;
        e->phase = 0;
        e->subphase = 0;
        e->timer = 0;
        e->position = *position;
        e->rotation = effect_random_angle_model_rotation;
        e->scale = effect_random_angle_model_scale;
        e->head.callback = effect_grow_darken_tick;
        e->models[0]->active = 1;
        e->models[0]->flags = 569;
        e->models[0]->rotation.z =
            ((int)((float)(rand() % 180) * 65536.0f / 360.0f + 0.5f)) & 65535;
        e->models[0]->scale.x = 0.2f;
        e->models[0]->scale.y = 0.2f;
        e->models[0]->scale.z = 0.2f;
        e->models[0]->red = 1.0f;
        e->models[0]->green = 1.0f;
        e->models[0]->blue = 1.0f;
    }
}
