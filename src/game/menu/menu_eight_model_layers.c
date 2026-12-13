/* @unit 0c14e8d0-0c14ea40 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    float value;
    char pad4;
    signed char flag;
    char rest[14];
} Profile;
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
    Obj *models[16];
    char pad104[792];
    Profile profile;
};

extern Obj *object_create_with_initializer(int, int, int);
extern void effect_sequence_phase_tick(Obj *);
extern int model_bank_bind_single_part(Obj *, int, int, int);
extern void *memset(void *, int, unsigned int);
extern int common_model_bank;
extern Vec3 effect_sequence_zero_position, menu_eight_model_layer_positions[],
    menu_eight_model_layer_rotations[];
void menu_spawn_eight_model_layers(void)
{
    Obj *e;
    int i;
    unsigned j;
    if ((e = object_create_with_initializer(5, 1, 8)) != 0) {
        e->id = -1;
        e->enabled = 1;
        e->flags = 15;
        e->kind = 1;
        e->head.callback = effect_sequence_phase_tick;
        e->position = effect_sequence_zero_position;
        for (i = 0; i < 6; i++) {
            model_bank_bind_single_part(e->models[i], 0, i, common_model_bank);
            e->models[i]->active = 0;
            e->models[i]->head.model.flags = 15;
            e->models[i]->model_position = menu_eight_model_layer_positions[i];
            e->models[i]->model_rotation = menu_eight_model_layer_rotations[i];
        }
        for (j = 6; j < 8; j++) {
            model_bank_bind_single_part(e->models[j], 0, 3, common_model_bank);
            e->models[j]->active = 0;
            e->models[j]->head.model.flags = 15;
            e->models[j]->model_position = menu_eight_model_layer_positions[j];
            e->models[j]->model_rotation = menu_eight_model_layer_rotations[j];
        }
        {
            Profile *profile = &e->profile;
            memset(profile, 0, 20);
            profile->flag = 1;
            profile->value = 0.0f;
        }
    }
}
