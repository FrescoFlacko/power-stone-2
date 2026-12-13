/* @unit 0c0cee44-0c0cf4b0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
typedef struct {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[0x70 - 8];
    float bob;
    char pad74[12];
    int spin;
} ItemModel;
typedef struct Item Item;
struct Item {
    signed char active, owner, kind;
    char pad3;
    void (*callback)(Item *);
    char pad8[13];
    signed char state, b22, b23;
    char pad24[3];
    signed char throw_kind;
    short timer;
    char pad1e[10];
    Vec3 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3 velocity, acceleration;
    char pad100[0xa8 - 100];
    signed char visible, layer;
    char padaa[2];
    short flags;
    char padae[2];
    float fade;
    char padb4[0xc4 - 0xb4];
    ItemModel *model;
    char padc8[0x41c - 0xc8];
    unsigned char type;
    signed char mode;
    char pad41e[2];
    short life;
    char pad422[2];
    signed char variant;
    char pad425;
    short lifetime;
};
typedef struct {
    signed char state;
    char pad[51];
} ItemAttr;
typedef struct {
    char pad0;
    signed char bank;
    char pad2[50];
} ItemBank;
extern ItemAttr item_definition_anims[];
extern ItemBank item_definitions[];
extern int effect_model_bank;
extern GameState game_state;
extern void item_apply_type_scale(Item *);
extern int item_apply_model_and_clear_masks(Item *, int);
extern int item_surface_contact_kind(Item *);
extern void item_enter_state(Item *, signed char, signed char);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);
extern int item_check_floor_drop(Item *);
extern void effect_spawn_scattered_frame_puff(Vec3 *);
extern void item_poll_drop_update_gate(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *);
extern void item_floor_kind_dispatch(Item *);
extern void item_special_kind_state_dispatch(Item *);
extern void item_release_slot_and_free(Item *);
extern int model_bank_get_part_count(int, int);
extern Item *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(ItemModel *, int, int, int);
extern void item_animation_flags_clear(Item *);
extern void item_assign_slot(Item *, int);
extern void item_reset_parts_visibility(Item *);
extern signed char game_mode;
extern int difficulty_roll_chance_check(void);
void item_throw_launch(Item *e)
{
    e->visible = 1;
    e->velocity.x = e->velocity.z = e->velocity.y = e->acceleration.x = e->acceleration.z =
        e->acceleration.y = 0.0f;
    item_apply_type_scale(e);
    switch (e->throw_kind) {
    case 0:
    default:
        e->velocity.y = 20.0f;
        e->acceleration.y = -2.0f;
        break;
    case 1:
        e->velocity.y = 0.0f;
        e->acceleration.y = -2.0f;
        break;
    case 2:
        e->velocity.y = 30.0f;
        e->acceleration.y = -2.0f;
        e->velocity.x = math_sin_angle16(e->heading) * (((float)(rand() % 40) + 100.0f) / 10.0f);
        e->velocity.z = math_cos_angle16(e->heading) * (((float)(rand() % 40) + 100.0f) / 10.0f);
        break;
    }
    item_apply_model_and_clear_masks(e, item_definition_anims[e->type].state);
    e->state++;
}

void item_throw_flight_tick(Item *e)
{
    if (e->velocity.y < 0.0f && item_surface_contact_kind(e)) {
        item_enter_state(e, 2, e->owner);
        return;
    }
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
}

void item_throw_dispatch(Item *e)
{
    if (item_check_floor_drop(e) == 0) {
        switch (e->state) {
        case 0:
            item_throw_launch(e);
            return;
        case 1:
            item_throw_flight_tick(e);
            return;
        }
    }
}

void item_drop_launch(Item *e)
{
    e->velocity.x = e->velocity.z = e->velocity.y = e->acceleration.x = e->acceleration.z =
        e->acceleration.y = 0.0f;
    item_apply_type_scale(e);
    e->velocity.y = 0.0f;
    e->acceleration.y = -2.0f;
    item_apply_model_and_clear_masks(e, item_definition_anims[e->type].state);
    e->state++;
}

void item_drop_bob_tick(Item *e)
{
    int landing;
    if ((landing = item_surface_contact_kind(e)) != 0) {
        if (landing == 2) {
            item_enter_state(e, 3, e->owner);
            return;
        }
        e->velocity.y = 0.0f;
        e->acceleration.y = -2.0f;
    }
    e->position.y += e->velocity.y;
    e->velocity.y += e->acceleration.y;
    e->model->bob =
        math_sin_angle16((int)((float)(game_state.frame * 6) * 65536.0f / 360.0f)) * 7.0f;
    e->heading += 546;
    if (game_state.frame % 60 == rand() % 10)
        effect_spawn_scattered_frame_puff(&e->position);
    if (e->throw_kind != 1)
        if (e->type < 192) {
            if (++e->lifetime >= 300)
                item_enter_state(e, 11, e->owner);
            if (e->lifetime > 180)
                e->visible = game_state.frame & 1;
        }
}

void item_drop_dispatch(Item *e)
{
    if (item_check_floor_drop(e) == 0) {
        switch (e->state) {
        case 0:
            item_drop_launch(e);
            return;
        case 1:
            item_drop_bob_tick(e);
            return;
        }
    }
}


void item_enter_mode_eleven(Item *e)
{
    item_enter_state(e, 11, e->owner);
}

void item_rise_fade_out_tick(Item *e)
{
    switch (e->state) {
    case 0:
        e->flags |= 0x400;
        e->fade = 1.0f;
        e->timer = 45;
        e->state++;
    case 1:
        e->heading += 0xe38;
        e->position.y += 2.0f;
        if (e->fade > 0.0f)
            e->fade -= 0.0222222228f;
        if (--e->timer <= 0)
            item_enter_state(e, 11, e->owner);
    }
}

void item_thrown_mode_dispatch(Item *e)
{
    switch (e->mode) {
    case 0:
        item_throw_dispatch(e);
        break;
    case 1:
        item_poll_drop_update_gate(e);
        break;
    case 2:
        item_drop_dispatch(e);
        break;
    case 3:
        item_finish_ground_contact(e);
        break;
    case 4:
        item_attach_to_player_slot(e);
        break;
    case 5:
        item_held_variant_dispatch(e);
        break;
    case 6:
        item_enter_mode_eleven(e);
        break;
    case 7:
        item_floor_anim_kind_dispatch(e);
        break;
    case 8:
        item_floor_kind_dispatch(e);
        break;
    case 9:
        item_special_kind_state_dispatch(e);
        break;
    case 10:
        item_rise_fade_out_tick(e);
        break;
    case 11:
        item_release_slot_and_free(e);
        break;
    }
}

void *item_spawn_thrown(int type, int variant, int mode, Vec3 *position, int scale, int heading)
{
    Item *e;
    ItemModel *model;
    signed char bank = item_definitions[type].bank;
    int index = model_bank_get_part_count(bank, effect_model_bank);

    if (index < 0)
        return 0;
    if ((e = object_create_with_initializer(9, 0, 1)) != 0) {
        model = e->model;
        model_bank_bind_single_part(e->model, type - 129, bank, effect_model_bank);
        model->active = 1;
        model->flags = 15;
        model->spin = -3640;
        item_apply_type_scale(e);
        e->callback = item_thrown_mode_dispatch;
        e->flags = 15;
        e->layer = 64;
        e->mode = 0;
        e->type = type;
        e->variant = variant;
        e->throw_kind = mode;
        item_apply_model_and_clear_masks(e, item_definition_anims[e->type].state);
        e->life = 300;
        item_animation_flags_clear(e);
        e->position = *position;
        e->heading = heading;
        item_assign_slot(e, scale);
        item_reset_parts_visibility(e);
        return e;
    }
    return 0;
}

int item_spawn_random_thrown(Vec3 *position, int mode, int heading)
{
    int type;

    if (game_mode == 2) {
        type = rand() % 15 + 129;
        if (mode == 1 || difficulty_roll_chance_check() != 0) {
            item_spawn_thrown(type, 0, mode, position, -1, heading);
            return 1;
        }
    }
    return 0;
}
