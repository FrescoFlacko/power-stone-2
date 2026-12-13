/* @unit 0c16eea8-0c16f14c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef Ang3 Angles;
typedef ModelPart Model;
typedef struct Effect Effect;
struct Effect {
    signed char flags, player, pad2[2];
    void (*update)(Effect *);
    unsigned char pad8[12];
    signed char phase;
    unsigned char pad15[3];
    signed char target;
    unsigned char pad19[3];
    short timer, count;
    unsigned char pad32[8];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    unsigned char pad76[92];
    signed char active, type, field170, field171;
    short kind;
    unsigned char pad174[22];
    Model *models[3];
};
extern Effect *object_create_with_initializer(int, int, int);
extern void sprite_burst_impact_update(Effect *);
extern int effect_model_bank;
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void actor_select_default_animation(Effect *, int);
extern int item_apply_model_and_clear_masks(Effect *, int);
typedef struct Link {
    signed char active, target;
} Link;
typedef struct Owner {
    signed char flags, player;
    unsigned char pad2[0x377c - 2];
    Link *link;
} Owner;
extern GamePlayer player_table[];
extern signed char boss_player_index;
extern int rand(void);
extern void object_destroy_and_unlink(Effect *);
void effect_three_model_spawn(Effect *parent, Vec3 *position)
{
    Effect *effect;
    Model *model;
    if ((effect = object_create_with_initializer(1, 0, 3)) != 0) {
        effect->player = parent->player;
        effect->update = sprite_burst_impact_update;
        effect->position = *position;
        effect->active = 0;
        effect->kind = 15;
        effect->type = 33;
        effect->rotation.x = effect->rotation.y = effect->rotation.z = 0;
        effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
        effect->field170 = 1;
        effect->field171 = 2;
        effect->timer = 20;
        model = effect->models[0];
        model_bank_bind_single_part(model, 0, 61, effect_model_bank);
        model->active = 1;
        model->flags = 31;
        model->rotation.x = 0x4000;
        model->scale.x = model->scale.y = model->scale.z = 1.0f;
        model = effect->models[1];
        model_bank_bind_single_part(model, 1, 61, effect_model_bank);
        model->active = 1;
        model->flags = 31;
        model->rotation.x = 0x4000;
        model->scale.x = model->scale.y = model->scale.z = 1.0f;
        model = effect->models[2];
        model_bank_bind_single_part(model, 0, 53, effect_model_bank);
        model->active = 1;
        model->flags = 31;
        model->rotation.x = 0x4000;
        model->scale.x = 0.3f;
        model->scale.y = model->scale.z = 1.0f;
        actor_select_default_animation(effect, 154);
        item_apply_model_and_clear_masks(effect, 68);
    }
}

void effect_three_model_burst_tick(Effect *e)
{
    Vec3 pos;
    int target;
    switch (e->phase) {
    case 0:
        if (--e->count <= 0) {
            if ((target = e->target) != -1)
                pos = player_table[target].position;
            else
                pos = player_table[e->player].aim;
            pos.y += 700.0f;
            pos.x += rand() % 100 - 50;
            pos.z += rand() % 100 - 50;
            effect_three_model_spawn(e, &pos);
            e->count = 10;
            if (++e->timer >= 6)
                e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

void effect_three_model_burst_spawn(Owner *owner)
{
    Effect *e;
    if ((e = object_create_with_initializer(1, 0, 0)) != 0) {
        e->player = owner->player;
        e->update = effect_three_model_burst_tick;
        e->active = 0;
        e->timer = 0;
        e->count = 0;
        if (owner->link->active == 0 && boss_player_index != owner->link->target)
            e->target = owner->link->target;
        else
            e->target = -1;
    }
}
