/* @unit 0c12be34-0c12c1a8 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Ang3 Angles;


typedef struct Object {
    char pad00;
    signed char id, variant;
    char pad03;
    void (*update)(struct Object *);
    char pad08[8];
    struct Object *owner;
    signed char state;
    char pad15[2];
    signed char mode;
    char pad18[4];
    short timer, exit_request;
    char pad20[8];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    ModelPart *model;
    char padc8[0x168 - 0xc8];
    float lift;
    char pad16c[0x3715 - 0x16c];
    signed char action;
} Object;

extern int player_effect_model_banks[];
extern void object_destroy_and_unlink(Object *);
extern int model_bank_get_part_count(int, int);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern float math_sin_angle16(int);
extern void effect_spawn_variant_spin_envelope(Object *, int);

void effect_spawn_owner_sine_glow(Object *owner);
void effect_tick_owner_sine_glow(Object *e);

void effect_spawn_owner_sine_glow(Object *owner)
{
    int looked;
    Object *created;
    looked = model_bank_get_part_count(3, player_effect_model_banks[owner->id]);
    if ((created = object_create_with_initializer(5, 0, looked)) == 0)
        return;
    created->update = effect_tick_owner_sine_glow;
    created->id = -1;
    created->owner = owner;
    created->variant = owner->id;
    model_bank_bind_object_parts(created, 3, player_effect_model_banks[owner->id]);
    created->enabled = 1;
    created->flags = 31;
    created->kind = 33;
    created->position = owner->position;
    created->position.y = owner->lift + (float)owner->id + 24.0f;
    created->rotation = owner->rotation;
    created->scale.x = created->scale.y = created->scale.z = 0.6f;
    created->model->active = 1;
    created->model->flags = 0x20f;
}

void effect_tick_owner_sine_glow(Object *e)
{
    ModelPart *model;
    if (e->owner->mode > 2 || e->owner->action != 26)
        e->exit_request = 1;
    switch (e->state) {
    case 0:
        effect_spawn_variant_spin_envelope(e, 0);
        model = e->model;
        model->red = 0.0f;
        model->green = 0.0f;
        model->blue = 0.0f;
        e->timer = 20;
        e->exit_request = 0;
        ++e->state;
    case 1:
        if (--e->timer == 0) {
            e->timer = 270;
            ++e->state;
        }
        break;
    case 2:
        e->timer += 3;
        model = e->model;
        model->red =
            (math_sin_angle16((int)((float)e->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f * 1.0f;
        model->green =
            (math_sin_angle16((int)((float)e->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f * 1.0f;
        model->blue =
            (math_sin_angle16((int)((float)e->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f * 1.0f;
        if (e->timer == 450) {
            if (e->exit_request == 0)
                ++e->state;
            else
                e->state = 4;
        }
        break;
    case 3:
        e->timer += 3;
        model = e->model;
        model->red =
            0.3f +
            0.7f * ((math_sin_angle16((int)((float)e->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f);
        model->blue =
            0.3f +
            0.7f * ((math_sin_angle16((int)((float)e->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f);
        model->green =
            0.3f +
            0.7f * ((math_sin_angle16((int)((float)e->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f);
        if (e->timer % 360 == 90 && e->exit_request != 0)
            ++e->state;
        break;
    case 4:
        e->timer += 3;
        model = e->model;
        model->red =
            (math_sin_angle16((int)((float)e->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f * 1.0f;
        model->green =
            (math_sin_angle16((int)((float)e->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f * 1.0f;
        model->blue =
            (math_sin_angle16((int)((float)e->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f * 1.0f;
        if (e->timer % 360 == 270)
            ++e->state;
        break;
    case 5:
    case 6:
        object_destroy_and_unlink(e);
        return;
    }
}
