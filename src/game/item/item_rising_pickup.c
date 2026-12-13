/* @unit 0c0db380-0c0db6a0 @fill 00 -extra=a=400 */
#include "ps2_render.h"
#include "ps2_math.h"
#include "ps2_main_state.h"
/* Spawn the rising item-207 pickup for an owner, and its state: rise and spin for 65 frames, then run the
   item's action handler (with floating sparkles for actions 4, 5 and 7) until it is removed. */
typedef struct Item Item;
struct Item {
    signed char active, owner, kind;
    char pad3;
    void (*callback)(Item *);
    char pad8[20 - 8];
    signed char state, sub;
    char pad16[28 - 22];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    char pad4c[4];
    float lift;
    char pad54[8];
    float lift_accel;
    char pad60[0xa8 - 0x60];
    signed char visible, layer;
    char padaa[2];
    short draw;
    char padae[0xc4 - 0xae];
    ModelPartRgba *model;
    char padc8[0x126 - 0xc8];
    signed char flag126;
    char pad127[3];
    short w12a[3];
    char pad130[0x160 - 0x130];
    float weight;
    char pad164[0x41c - 0x164];
    unsigned char type;
    signed char action;
    char pad41e[2];
    short weight_int;
    signed char b422, b423, b424;
};
typedef struct {
    signed char state;
    char pad1[7];
    short weight;
    char pad10[42];
} ItemAttr;
extern ItemAttr item_definition_anims[];
extern GameState game_state;
extern int common_model_bank;
extern unsigned char game_country_code;
extern int model_bank_get_part_count(int, int);
extern Item *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Item *, int, int);
extern void object_destroy_and_unlink(Item *);
extern void item_enter_state(Item *, int, int);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_release_slot_and_free(Item *);
extern void item_dispatch_ballistic_drop(Item *);
extern void item_poll_drop_update_gate(Item *);
extern void item_dispatch_ground_motion(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_recoil_arc_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *);
extern void item_floor_kind_dispatch(Item *);
extern void effect_spawn_floating_sequence(Item *, int);
extern void effect_spawn_delayed_stage_marker(Item *, int);
void item_tick_rising_pickup(Item *o);
static void remove_pickup(Item *o);

void item_spawn_rising_pickup(Item *owner)
{
    Item *o =
        object_create_with_initializer(9, 0, model_bank_get_part_count(138, common_model_bank));
    if (o) {
        o->callback = item_tick_rising_pickup;
        o->owner = -1;
        o->kind = owner->kind;
        o->pitch = o->spin = o->heading = 0;
        o->scale.x = o->scale.z = o->scale.y = 1.0f;
        model_bank_bind_object_parts(o, !game_country_code ? 138 : 151, common_model_bank);
        o->draw = 31;
        o->layer = 33;
    }
}

void item_tick_rising_pickup(Item *o)
{
    switch (o->state) {
    case 0:
        switch (o->sub) {
        case 0:
            o->type = 207;
            o->b424 = 0;
            o->weight = (float)item_definition_anims[o->type].weight;
            o->weight_int = (short)o->weight;
            o->b422 = 0;
            o->b423 = -1;
            o->flag126 = 0;
            item_enter_state(o, 2, o->owner);
            item_apply_model_and_clear_masks(o, item_definition_anims[o->type].state);
            {
                short *masks = o->w12a;
                masks[0] = 0;
                masks[1] = 0;
                masks[2] = 0;
            }
            o->visible = 1;
            o->lift = 16.25f;
            o->lift_accel = -0.5f;
            o->timer = 65;
            o->sub++;
            /* fall through */
        case 1:
            o->position.y += o->lift;
            o->lift += o->lift_accel;
            o->model->rotation.z += 3276;
            if (--o->timer == 0) {
                o->model->rotation.z = 0;
                o->w12a[2] = -1;
                o->state++;
                o->sub = 0;
            }
            break;
        }
        break;
    case 1:
        switch (o->action) {
        case 0:
            item_dispatch_ballistic_drop(o);
            break;
        case 1:
            item_poll_drop_update_gate(o);
            break;
        case 2:
            item_dispatch_ground_motion(o);
            break;
        case 3:
            item_finish_ground_contact(o);
            break;
        case 4:
            if (!(game_state.frame & 31))
                effect_spawn_floating_sequence(o, 0);
            item_attach_to_player_slot(o);
            break;
        case 5:
            if (!(game_state.frame & 31))
                effect_spawn_floating_sequence(o, 0);
            item_held_variant_dispatch(o);
            break;
        case 6:
            item_recoil_arc_dispatch(o);
            break;
        case 7:
            if (!(game_state.frame & 31))
                effect_spawn_floating_sequence(o, 0);
            item_floor_anim_kind_dispatch(o);
            break;
        case 8:
            item_floor_kind_dispatch(o);
            break;
        case 9:
        case 10:
            remove_pickup(o);
            break;
        case 11:
            effect_spawn_delayed_stage_marker(o, 1);
            item_release_slot_and_free(o);
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

static void remove_pickup(Item *o)
{
    item_enter_state(o, 11, o->owner);
}
