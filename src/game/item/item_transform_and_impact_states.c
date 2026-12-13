/* @unit 0c0c6bbc-0c0c714c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
#include "ps2_item.h"
typedef struct Item {
    signed char active, owner, variant;
    char pad3[0x15 - 3];
    signed char phase, step;
    char pad17[0x1c - 0x17];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    int pitch, heading, roll;
    Vec3 scale, velocity;
    char pad58[0x64 - 0x58];
    float matrix[16];
    int effect;
    signed char hidden;
    char pada9[0x131 - 0xa9];
    signed char landed;
    char pad132[0x404 - 0x132];
    int contact;
    char pad408[0x41c - 0x408];
    unsigned char type;
    char pad41d[2];
    signed char alternate;
} Item;
typedef struct Player {
    char pad0[34];
    short ready;
    char pad36[0x3715 - 36];
    signed char form;
    char pad3716[0x376c - 0x3716];
    Item *held;
    char pad3770[0x3938 - 0x3770];
} Player;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern ItemInfo item_definitions[];
extern int item_owner_grip_lost(Item *);
extern void item_enter_state(Item *, int, int), item_apply_model_and_clear_masks(Item *, int),
    actor_remap_variant_animation(Item *, int);
extern void item_animation_type_two_complete(Item *), item_place_and_aim_launch(Item *);
typedef struct {
    float xy[4][2];
} Offsets;
extern Offsets item_transform_impact_offsets;
extern void matrix_extract_translation_vec3(float *, Vec3 *);
extern void player_sfx_play(int, int);
extern void effect_variant_burst_spawn(Vec3 *, int, int);
extern void effect_spawn_particle_emitter(Item *, int);
extern void effect_spawn_silent_puff(int, Vec3 *, int, float);
extern void audio_play_default_positioned_effect(int, Vec3 *);
extern void item_advance_timed_launch(Item *);
extern int actor_find_tagged_opponent_b(Item *);
extern void item_spawn_random_smoke_burst(Item *, int, int);

void item_held_transform_tick(Item *p)
{
    Player *owner = &player_table[p->owner];
    if (item_owner_grip_lost(p)) {
        item_enter_state(p, 6, p->owner);
        return;
    }
    switch (p->phase) {
    case 0:
        if (!owner->ready)
            break;
        p->phase++;
    case 1:
        p->timer = 0;
        item_apply_model_and_clear_masks(p, item_definitions[p->type].sound);
        if (p->alternate == 0)
            actor_remap_variant_animation(p, item_definitions[p->type].remap);
        else
            actor_remap_variant_animation(p, item_definitions[p->type].remap_alt);
        item_animation_type_two_complete(p);
        p->phase++;
        p->step = 0;
    case 2:
        switch (p->step) {
        case 0:
            p->scale.y += 0.06f;
            if (p->scale.y > 1.0f)
                p->scale.y = 1.0f;
            if (++p->timer >= 15) {
                p->step++;
                break;
            }
            switch (p->timer) {
            case 7:
            case 14:
                if (p->alternate == 0)
                    actor_remap_variant_animation(p, item_definitions[p->type].remap);
                else
                    actor_remap_variant_animation(p, item_definitions[p->type].remap_alt);
                break;
            }
            break;
        case 1:
            p->scale.y -= 0.18f;
            if (p->scale.y < 0.2f) {
                p->scale.y = 0.2f;
                p->step++;
            }
            break;
        default:
            if (owner->form != 8) {
                item_enter_state(p, 5, p->owner);
                return;
            }
            break;
        }
        break;
    }
    owner->held = p;
}

void item_held_model_prepare(Item *p)
{
    p->effect = 0;
    item_place_and_aim_launch(p);
    switch (p->type) {
    case 76:
        item_apply_model_and_clear_masks(p, 78);
        actor_remap_variant_animation(p, 173);
        break;
    default:
        item_apply_model_and_clear_masks(p, item_definitions[p->type].sound);
        actor_remap_variant_animation(p, item_definitions[p->type].remap);
        break;
    }
    p->step++;
}

void item_transform_impact_tick(Item *p)
{
    Vec3 saved, pos;
    Offsets offsets;
    float(*tbl)[2];
    int i;
    tbl = (float(*)[2]) & offsets;
    offsets = item_transform_impact_offsets;
    if (p->contact || p->landed) {
        matrix_extract_translation_vec3(p->matrix, &saved);
        switch (p->type) {
        case 11:
            player_sfx_play(p->owner, 73);
            pos = p->position;
            pos.x += p->velocity.x;
            pos.z += p->velocity.z;
            pos.y -= 20.0f;
            {
                int owner = p->owner;
                effect_variant_burst_spawn(&pos, 3, owner);
            }
            for (i = 0; i < 4; i++) {
                pos = p->position;
                pos.x += tbl[i][0];
                pos.z += tbl[i][1];
                pos.y -= 20.0f;
                {
                    int owner = p->owner;
                    effect_variant_burst_spawn(&pos, 0, owner);
                }
            }
            break;
        case 35:
            effect_spawn_particle_emitter(p, 0);
            break;
        case 107:
            effect_spawn_silent_puff(-1, &p->position, 3, 0.5f);
            audio_play_default_positioned_effect(209, &p->position);
            break;
        case 76:
            p->pitch = p->heading = p->roll = 0;
            item_enter_state(p, 10, p->owner);
            return;
        default:
            break;
        }
        p->hidden = 0;
        item_enter_state(p, 11, p->owner);
    } else {
        p->pitch += 910;
        item_advance_timed_launch(p);
    }
}

void item_transform_impact_dispatch(Item *p)
{
    switch (p->step) {
    case 0:
        item_held_model_prepare(p);
        break;
    case 1:
        item_transform_impact_tick(p);
        break;
    }
}

void item_alternate_model_prepare(Item *p)
{
    p->effect = 0;
    item_place_and_aim_launch(p);
    switch (p->type) {
    case 7:
        item_apply_model_and_clear_masks(p, 74);
        actor_remap_variant_animation(p, 170);
        break;
    case 45:
        item_apply_model_and_clear_masks(p, 75);
        actor_remap_variant_animation(p, 171);
        break;
    default:
        item_apply_model_and_clear_masks(p, item_definitions[p->type].sound);
        actor_remap_variant_animation(p, item_definitions[p->type].remap);
        break;
    }
    p->step++;
}

void item_alternate_impact_tick(Item *p)
{
    int target;
    switch (p->type) {
    case 100:
    case 115:
        if (p->contact || p->landed) {
            item_enter_state(p, 10, p->owner);
            return;
        }
        break;
    case 7:
    case 45:
        p->pitch += 546;
        if (p->contact || p->landed) {
            item_enter_state(p, 10, p->owner);
            return;
        }
        break;
    default:
        if (p->contact || p->landed) {
            item_enter_state(p, 11, p->owner);
            return;
        }
        break;
    case 36:
        if ((target = actor_find_tagged_opponent_b(p)) != 0) {
            p->owner = target - 1;
            item_enter_state(p, 9, p->owner);
            return;
        }
        if (p->contact || p->landed) {
            item_spawn_random_smoke_burst(p, 5, 50);
            item_enter_state(p, 11, p->owner);
            return;
        }
        break;
    }
    p->pitch += 910;
    item_advance_timed_launch(p);
}

void item_alternate_impact_dispatch(Item *p)
{
    switch (p->step) {
    case 0:
        item_alternate_model_prepare(p);
        break;
    case 1:
        item_alternate_impact_tick(p);
        break;
    }
}
