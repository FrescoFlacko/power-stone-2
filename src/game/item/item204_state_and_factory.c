/* @unit 0c0e4f8c-0c0e5754 @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
/* Hit-flash, falling collision and recovery item states: part visibility per
 * state, the flash/scale update, the state dispatcher and the item factory. */
typedef ModelPart Part;
typedef struct Item Item;
struct Item {
    signed char active, owner, b2, b3;
    void (*callback)(Item *);
    char pad8[12];
    signed char state, phase;
    char pad16[5];
    signed char spawn;
    short timer, frame;
    char pad20[8];
    Vec3 position;
    int rotation[3];
    Vec3 scale, velocity, accel;
    char pad64[68];
    signed char visible, mode, b170, b171;
    short flags;
    char padae[6];
    Vec3 color;
    char padc0[4];
    Part *parts[3];
    char padd0[86];
    signed char b126;
    char pad127;
    short mask;
    short exclusions[3];
    signed char flash;
    char pad131;
    signed char hit_flag;
    char pad133[45];
    float health;
    char pad164[696];
    unsigned char type;
    signed char subtype;
    char pad41e[2];
    short w420;
    signed char b422, b423, b424;
    char pad425;
    short age;
};
typedef struct {
    char pad0[22];
    char pad16[18];
    Vec3 position;
    int rotation[3];
    char pad40[14037];
    signed char pose;
    char pad3716[11];
    unsigned char held_kind;
    char pad3722[74];
    Item *holder;
    char pad3770[456];
} Player;

extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern GameState game_state;
extern unsigned int game_frame_counter;
extern float item_default_recoil;
extern ItemLifeColumn item_definition_values[];
extern int common_model_bank;
extern void item_enter_state(Item *, int, int);
extern int item_apply_model_and_clear_masks(Item *, int);
extern int item_surface_contact_kind(Item *);
extern int item_below_stage_height(Item *);
extern int item_animation_type_one_complete(Item *);
extern void stage_spawn_falling_projectile(Item *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);
extern void effect_puff_sequence_spawn_raised(Vec3 *);
extern void audio_play_positioned_effect(int, Vec3 *);
extern void item_dispatch_ballistic_drop(Item *);
extern void item_poll_drop_update_gate(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_recoil_arc_dispatch(Item *);
extern void item_floor_kind_dispatch(Item *);
extern void item_release_slot_and_free(Item *);
extern int model_bank_get_part_count(int, int);
extern Item *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Item *, int, int);

void item204_set_state_and_parts(Item *e, int state, int owner)
{
    item_enter_state(e, state, owner);
    switch (e->subtype) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
        e->parts[0]->active = 1;
        e->parts[1]->active = e->parts[2]->active = 0;
        break;
    case 5:
    case 7:
        e->parts[0]->active = 1;
        e->parts[1]->active = e->parts[2]->active = 1;
        break;
    }
}

void item204_pulse_effect_parts(Item *e)
{
    e->parts[1]->scale.y = 0.5f + 0.5f * (float)(game_state.frame & 1);
    e->parts[2]->scale.y = 0.5f + 0.5f * (float)(game_state.frame & 1);
}

void item204_tick_hit_flash(Item *e)
{
    if (e->hit_flag) {
        e->hit_flag = 0;
        if (!(e->health > 0.0f)) {
            item204_set_state_and_parts(e, 10, e->owner);
            return;
        } else
            e->flash = 10;
    }
    if (e->flash) {
        e->color.y = e->color.z = 0.3f;
        e->flash--;
    } else
        e->color.x = e->color.y = e->color.z = 1.0f;
}

void item204_tick_falling(Item *e)
{
    int hit;
    switch (e->phase) {
    case 0:
        e->phase++;
        item_apply_model_and_clear_masks(e, 57);
        e->b126 = 3;
        e->exclusions[2] = -1;
        e->parts[1]->active = e->parts[2]->active = 0;
        e->velocity.y = 0.0f;
        e->accel.y = -2.0f;
    case 1:
        if ((hit = item_surface_contact_kind(e)) != 0) {
            if (hit == 2) {
                item204_set_state_and_parts(e, 3, e->owner);
                return;
            }
            e->velocity.y = 0.0f;
            e->accel.y = -2.0f;
        }
        e->position.y += e->velocity.y;
        e->velocity.y += e->accel.y;
        if (item_below_stage_height(e)) {
            item204_set_state_and_parts(e, 11, e->owner);
            return;
        }
        if (++e->age >= 600) {
            item204_set_state_and_parts(e, 11, e->owner);
            return;
        }
        if (e->age > 480)
            e->visible = game_frame_counter & 1;
        break;
    }
}

void item204_attach_to_holder(Item *e)
{
    Player *p = &player_table[e->owner];
    if (p->held_kind != e->type || p->pose != 42) {
        item204_set_state_and_parts(e, 2, e->owner);
        return;
    }
    switch (e->phase) {
    case 0:
        e->parts[0]->active = 1;
        e->parts[1]->active = e->parts[2]->active = 0;
        e->mask = 1 << e->owner;
        e->exclusions[2] &= ~(1 << e->owner);
        e->phase++;
        break;
    case 1:
        break;
    }
    p->holder = e;
}

void item204_tick_held_effect(Item *e)
{
    Player *p = &player_table[e->owner];
    if (p->held_kind != e->type || p->pose != 42) {
        item204_set_state_and_parts(e, 2, e->owner);
        return;
    }
    switch (e->phase) {
    case 0:
        item204_set_state_and_parts(e, 5, e->owner);
        e->mask = 1 << e->owner;
        e->exclusions[2] &= ~(1 << e->owner | 0xf0);
        e->phase++;
    case 1:
        item204_pulse_effect_parts(e);
        e->rotation[1] = p->rotation[1];
        e->position.x = p->position.x + 79.0f * math_sin_angle16(e->rotation[1]);
        e->position.z = p->position.z + 79.0f * math_cos_angle16(e->rotation[1]);
        e->position.y = p->position.y + -10.0f;
        break;
    }
    if (item_animation_type_one_complete(e)) {
        item204_set_state_and_parts(e, 10, e->owner);
        return;
    }
    p->holder = e;
}

void item204_resume_held_effect(Item *e)
{
    item204_tick_held_effect(e);
    stage_spawn_falling_projectile(e);
    item_animation_type_one_complete(e);
    item204_set_state_and_parts(e, 5, e->owner);
}

void item204_tick_despawn_burst(Item *e)
{
    int angle;
    Vec3 pos;
    switch (e->phase) {
    case 0:
        e->exclusions[0] = 0;
        e->exclusions[1] = 0;
        e->exclusions[2] = 0;
        e->timer = 60;
        angle = (rand() % 16) << 12;
        e->frame = 20;
        e->velocity.z = math_cos_angle16(angle) * 5.0f;
        e->velocity.x = math_sin_angle16(angle) * 5.0f;
        e->velocity.y = (float)e->frame;
        e->frame *= 0.75f;
        e->phase++;
    case 1:
        if (!(e->timer & 7)) {
            pos = e->position;
            pos.x += 4.0f * (float)(rand() % 32 - 16);
            pos.z += 4.0f * (float)(rand() % 32 - 16);
            pos.y += -100.0f + 1.0f * (float)(rand() % 32 - 16);
            effect_puff_sequence_spawn_raised(&pos);
        }
        if (e->timer == 10)
            e->visible = 0;
        if (e->timer == 10 || e->timer == 20 || e->timer == 50 || e->timer == 60)
            audio_play_positioned_effect(208, &e->position);
        if (--e->timer <= 0) {
            effect_puff_sequence_spawn_raised(&e->position);
            item204_set_state_and_parts(e, 11, e->owner);
        }
        break;
    }
}

void item204_tick_state_dispatch(Item *e)
{
    switch (e->state) {
    case 0:
        e->visible = 1;
        e->b3 = 0;
        e->b2 = 0;
        e->w420 = item_definition_values[e->type].life;
        e->health = (&item_default_recoil)[4]; /* item_home_reset_health, +16 */
        e->b422 = 0;
        e->state++;
        e->b170 = 1;
        e->b171 = 2;
    case 1:
        item204_tick_hit_flash(e);
        switch (e->subtype) {
        case 0:
            item_dispatch_ballistic_drop(e);
            break;
        case 1:
            item_poll_drop_update_gate(e);
            break;
        case 2:
            item204_tick_falling(e);
            break;
        case 3:
            item_finish_ground_contact(e);
            break;
        case 4:
            item204_attach_to_holder(e);
            break;
        case 5:
            item204_tick_held_effect(e);
            break;
        case 6:
            item_recoil_arc_dispatch(e);
            break;
        case 7:
            item204_resume_held_effect(e);
            break;
        case 8:
            item_floor_kind_dispatch(e);
            break;
        case 9:
        case 10:
            item204_tick_despawn_burst(e);
            break;
        case 11:
            item_release_slot_and_free(e);
            break;
        }
        break;
    }
}

Item *item204_spawn(int owner, int spawn, Vec3 *position)
{
    Item *e;
    Vec3 *pos = position;
    e = object_create_with_initializer(9, 0, model_bank_get_part_count(49, common_model_bank));
    if (e) {
        model_bank_bind_object_parts(e, 49, common_model_bank);
        e->flags = 31;
        e->mode = 33;
        e->parts[1]->flags = 31;
        e->parts[1]->scale.x = e->parts[1]->scale.y = e->parts[1]->scale.z = 1.0f;
        e->parts[2]->flags = 31;
        e->parts[2]->scale.x = e->parts[2]->scale.y = e->parts[2]->scale.z = 1.0f;
        e->callback = item204_tick_state_dispatch;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        e->position = *pos;
        e->type = 204;
        e->b424 = 0;
        e->spawn = spawn;
        e->b423 = -1;
        item204_set_state_and_parts(e, 0, -1);
        item_apply_model_and_clear_masks(e, 57);
        e->b422 = 0;
        return e;
    }
    return 0;
}
