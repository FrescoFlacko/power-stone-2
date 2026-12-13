/* @unit 0c15f1a4-0c15f4bc @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef Vec3 Vector;
typedef struct Effect Effect;
struct Effect {
    char active;
    signed char player, kind, slot;
    void (*tick)(Effect *);
    char pad8[8];
    void *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer, counter;
    char pad32[8];
    Vector position;
    int pitch, heading, roll;
    Vector scale;
    char pad76[88];
    int model_count;
    signed char enabled, layer;
    char pad170[2];
    short render_flags;
    char pad174[6];
    Vector color;
    char pad192[168];
    float height;
};
typedef ModelPart PlayerPart;
typedef struct {
    PlayerPart *parts[16];
    char pad64[14648 - 64];
} PlayerParts;
typedef struct {
    Effect actor;
    char pad364[14648 - sizeof(Effect)];
} PlayerSlot;

extern GamePlayer player_table[];
#define player_table ((PlayerSlot *)player_table) /* this unit's view */
extern PlayerParts player_table_node0[];
extern int effect_model_bank;
extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Effect *, int, int);
extern void object_destroy_and_unlink(Effect *);
extern void matrix_extract_origin_thunk(const float *, Vector *);
extern void matrix_extract_translation_vec3(const void *, Vector *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
void effect_spawn_chain_model_link(Effect *, int, int);
void effect_spawn_chain_attachment_link(Effect *, const void *, int);

void effect_tick_fading_chain_link(Effect *effect)
{
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->subphase = 0;
        effect->counter = 6;
        effect->color.x = effect->color.y = effect->color.z = 1.0f;
        /* fall through */
    case 1:
        switch (effect->subphase) {
        case 0:
            if (--effect->counter <= 0) {
                ++effect->subphase;
                effect->render_flags |= 0x200;
                if (effect->timer > 0) {
                    PlayerSlot *players = player_table;
                    --effect->timer;
                    if (!effect->kind)
                        effect_spawn_chain_model_link(&players[effect->player].actor, effect->slot,
                                                      effect->timer);
                    else
                        effect_spawn_chain_attachment_link(&players[effect->player].actor,
                                                           effect->owner, effect->timer);
                }
            }
            break;
        case 1:
            effect->color.x -= 1.0f / 6.0f;
            if (!(effect->color.x > 0.0f)) {
                object_destroy_and_unlink(effect);
                return;
            }
            effect->color.y = effect->color.z = effect->color.x;
            break;
        }
        if (!((effect->scale.x += 1.0f / 12.0f) < 1.0f))
            effect->scale.x = 1.0f;
        effect->scale.y = effect->scale.z = effect->scale.x;
        break;
    }
}

void effect_spawn_chain_model_link(Effect *owner, int slot, int count)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(
             5, 0, model_bank_get_part_count(79, effect_model_bank))) != 0) {
        model_bank_bind_object_parts(effect, 79, effect_model_bank);
        effect->enabled = 1;
        effect->render_flags = 31;
        effect->layer = 33;
        effect->owner = owner;
        effect->model_count = 0;
        matrix_extract_origin_thunk(player_table_node0[owner->player].parts[slot]->transform,
                                    &effect->position);
        effect->heading = owner->heading;
        effect->position.z -= math_cos_angle16(effect->heading) * 10.0f;
        effect->position.x -= math_sin_angle16(effect->heading) * 10.0f;
        effect->position.y = owner->height;
        effect->kind = 0;
        effect->slot = slot;
        effect->player = owner->player;
        effect->tick = effect_tick_fading_chain_link;
        effect->scale.x = effect->scale.y = effect->scale.z = 0.0f;
        effect->timer = count;
    }
}

void effect_start_chain_model_links(Effect *owner, int slot)
{
    effect_spawn_chain_model_link(owner, slot, 2);
}

void effect_spawn_chain_attachment_link(Effect *owner, const void *attachment, int count)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(
             5, 0, model_bank_get_part_count(79, effect_model_bank))) != 0) {
        model_bank_bind_object_parts(effect, 79, effect_model_bank);
        effect->enabled = 1;
        effect->render_flags = 31;
        effect->layer = 33;
        effect->owner = (void *)attachment;
        effect->model_count = 0;
        matrix_extract_translation_vec3(attachment, &effect->position);
        effect->heading = owner->heading;
        effect->position.z -= math_cos_angle16(effect->heading) * 10.0f;
        effect->position.x -= math_sin_angle16(effect->heading) * 10.0f;
        effect->position.y = owner->height;
        effect->kind = 1;
        effect->player = owner->player;
        effect->tick = effect_tick_fading_chain_link;
        effect->scale.x = effect->scale.y = effect->scale.z = 0.0f;
        effect->timer = count;
    }
}

void effect_start_chain_attachment_links(Effect *owner, const void *attachment)
{
    effect_spawn_chain_attachment_link(owner, attachment, 2);
}
