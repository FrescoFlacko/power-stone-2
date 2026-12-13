/* @unit 0c162488-0c162560 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Ang3 Angles;
typedef struct Model {
    unsigned char active, pad1[5];
    unsigned short kind;
    unsigned char pad8[16];
    Vec3 stretch;
    unsigned char pad36[96];
    Vec3 scale;
} Model;
typedef struct Actor Actor;
struct Actor {
    unsigned char flags, player, subtype, pad3;
    void (*update)(Actor *);
    unsigned char pad8[8];
    Actor *owner;
    unsigned char pad20[8];
    unsigned short angle, angle2;
    unsigned char pad32[8];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    unsigned char pad76[92];
    unsigned char active, type, pad170[2];
    unsigned short timer;
    unsigned char pad174[22];
    Model *model;
};
extern Actor *object_create_with_initializer(int, int, int);
extern void effect_owner_position_sway_tick(Actor *);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int banner_model_bank;

void effect_owner_position_spawn(Actor *owner, int subtype, Vec3 *position)
{
    Actor *effect;
    Model *model;
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        effect->player = owner->player;
        effect->update = effect_owner_position_sway_tick;
        effect->subtype = subtype;
        effect->active = 1;
        effect->timer = 15;
        effect->type = 33;
        effect->owner = owner;
        effect->scale.z = 1.0f;
        effect->scale.y = 1.0f;
        effect->scale.x = 1.0f;
        effect->position = *position;
        effect->rotation.z = effect->rotation.y = effect->rotation.x = 0;
        effect->angle = 70;
        effect->angle2 = 0;
        model = effect->model;
        model_bank_bind_single_part(model, 0, 41, banner_model_bank);
        model->active = 1;
        model->kind = 575;
        model->scale.x = model->scale.y = model->scale.z = 4.0f;
        model->stretch.x = 1.0f;
        model->stretch.y = model->stretch.z = 0.200000003f;
    }
}
