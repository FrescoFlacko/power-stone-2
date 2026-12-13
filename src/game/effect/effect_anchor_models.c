/* @unit 0c135f7c-0c136208 @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;

extern void *object_create_with_initializer(int, int, int);
extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void effect_tick_rising_rgb_fade(Obj *);
typedef struct {
    Obj *object;
    char pad[0x3938 - 4];
} AnchorSlot;
extern AnchorSlot player_table_node12[];
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
void *effect_spawn_anchor_model(owner)
Obj *owner;
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = owner->id;
        e->head.callback = effect_tick_rising_rgb_fade;
        e->position = owner->position;
        e->rotation = owner->rotation;
        e->scale.x = (e->scale.y = (e->scale.z = 0.10000000149011612f));
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        matrix_extract_origin_thunk(&player_table_node12[owner->id].object->position, &e->position);
        model_bank_bind_part_origin(e->models[0], 0, 2, player_effect_model_banks[e->id]);
        e->models[0]->active = 1;
        e->models[0]->flags = 575;
        e->models[0]->scale.x = e->scale.x;
        e->models[0]->scale.y = e->scale.y;
        e->models[0]->scale.z = e->scale.z;
        e->models[0]->red = 1.0f;
        e->models[0]->green = 1.0f;
        e->models[0]->blue = 1.0f;
        e->owner = owner;
    }
    return e;
}

void effect_spawn_anchor_variants(Obj *owner, signed char variant)
{
    int i;
    Obj *e;
    for (i = 0; i < 6; i++) {
        /* The caller forwards variant in r5 and the unprototyped callee reads only r4. */
        if ((e = effect_spawn_anchor_model(owner, variant)) != 0)
            e->variant = i;
    }
}

void effect_tick_anchor_animation(Obj *e)
{
    if ((--e->delay) < 0) {
        e->delay = 4;
        if ((++e->index) > 7)
            e->index = 0;
        model_bank_bind_part_origin(e->models[0], e->index, 1, player_effect_model_banks[e->id]);
    }
}

typedef struct {
    char before_action[0x3715];
    signed char action;
} AnchorOwnerAction;
extern const Vec3 effect_owner_halo_offset;
extern void vec3_transform_vector_with_matrix(Vec3 *, void *);

void effect_tick_anchor_rgb_fade(Obj *e)
{
    Model *m = e->models[0];
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->timer = 60;
        e->frame = 18;
    case 1:
        switch (e->subphase) {
        case 0:
            if (--e->frame <= 0) {
                register float full = 1.0f;
                ++e->subphase;
                m->flags |= 0x200;
                m->blue = m->green = m->red = full;
            }
            break;
        default:
            m->blue -= 0.1f;
            if (!(m->blue > 0.0f)) {
                m->blue = 0.0f;
                ++e->phase;
            }
            m->red = m->green = m->blue;
        }
        e->position = effect_owner_halo_offset;
        vec3_transform_vector_with_matrix(&e->position, (char *)e->owner->models[8] + 0x28);
        effect_tick_anchor_animation(e);
        if (e->timer)
            --e->timer;
        if (((AnchorOwnerAction *)e->owner)->action != 19)
            goto expire;
        if (e->timer)
            return;
    expire:
        ++e->phase;
        return;
    default:
        break;
    }
    object_destroy_and_unlink(e);
}
