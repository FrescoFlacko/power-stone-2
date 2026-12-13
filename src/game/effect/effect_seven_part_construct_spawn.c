/* @unit 0c15ffcc-0c16017c @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Ang3 Angles;
typedef struct Model {
    signed char active;
    char pad1[5];
    unsigned short flags;
    char pad8[12];
    float alpha;
    char pad24[16];
    Vec3 position;
    char pad52[52];
    Vec3 *anchor;
    Vec3 motion;
    Angles rotation;
    Vec3 scale;
} Model;
typedef struct Effect {
    signed char pad0, player, subtype, pad3;
    void (*update)(struct Effect *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[6];
    short frame, timer, counter, delay;
    char pad36[4];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[88];
    int arg;
    signed char visible, type;
    char pad170[2];
    short kind;
    char pad174[22];
    Model *part[7];
} Effect;
extern int effect_model_bank;
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern void effect_seven_part_construct_tick(Effect *);
extern const int effect_seven_part_construct_models[], effect_seven_part_construct_rolls[];
extern const Vec3 effect_seven_part_construct_motions[];
void effect_seven_part_construct_spawn(signed char kind, int time, int arg, Vec3 *position,
                                       float size)
{
    Effect *e;
    Model *model;
    int i;
    int part_count = 7;
    if ((e = object_create_with_initializer(5, 0, part_count)) == 0)
        return;
    e->player = -1;
    e->update = effect_seven_part_construct_tick;
    e->kind = 1;
    e->type = 33;
    e->position = *position;
    e->subtype = kind;
    e->scale.x = (e->scale.y = (e->scale.z = 1.0f));
    e->arg = arg;
    i = 0;
    while (i < part_count) {
        model_bank_bind_part_origin(e->part[i], effect_seven_part_construct_models[i], 59,
                                    effect_model_bank);
        e->part[i]->active = 0;
        e->part[i]->flags = 9;
        e->part[i]->motion = effect_seven_part_construct_motions[i];
        e->part[i]->rotation.z = effect_seven_part_construct_rolls[i];
        model = e->part[i];
        model->scale.x = (model->scale.y = (model->scale.z = 1.0f));
        i++;
    }
    e->part[0]->flags = 49;
    model = e->part[0];
    model->scale.x = (model->scale.y = (model->scale.z = 4.0f));
    e->part[1]->motion.z = size;
    e->part[1]->anchor = &e->part[0]->position;
    e->part[2]->anchor = &e->part[1]->position;
    e->part[3]->anchor = &e->part[1]->position;
    e->part[4]->anchor = &e->part[1]->position;
    e->part[5]->anchor = &e->part[1]->position;
    e->part[6]->anchor = &e->part[1]->position;
    e->frame = time;
}
