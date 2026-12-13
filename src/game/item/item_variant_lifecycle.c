/* @unit 0c0ca5d8-0c0ca7bc @fill 00 */
#include "ps2_math.h"
#include "ps2_item.h"
typedef struct Item Item;
struct Item {
    char pad0[4];
    void (*update)(Item *);
    char pad8[19];
    signed char state;
    char pad28[6];
    short timer;
    char pad36[4];
    Vec3 position;
    char pad52[117];
    unsigned char flags;
    char pad170[2];
    short lifetime;
    char pad174[6];
    Vec3 scale;
    char pad192[4];
    ObjectHead *parts[4];
    char pad212[88];
    short counter;
    char pad302[750];
    unsigned char kind;
    signed char mode;
    char pad1054[2];
    short animation;
    char pad1058[2];
    signed char variant;
};
typedef ItemInfo ItemDefinition;
extern ItemDefinition item_definitions[];
extern int effect_model_bank;
extern int aux_model_bank;
#define aux_model_bank ((void *)aux_model_bank) /* this unit's view */
extern int model_bank_get_part_count(int, void *);
extern Item *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Item *, int, void *);
extern int model_bank_bind_single_part(ObjectHead *, int, int, void *);
extern void item_apply_type_scale(Item *);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_animation_flags_clear(Item *);
extern void item_assign_slot(Item *, int);
extern int item_check_floor_drop(Item *);
extern void item_dispatch_ballistic_drop(Item *), item_poll_drop_update_gate(Item *),
    item_dispatch_ground_motion(Item *);
extern void item_finish_ground_contact(Item *), item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *), item_recoil_arc_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *), item_floor_kind_dispatch(Item *),
    item_release_slot_and_free(Item *);

void item_variant_mode_dispatch(Item *item)
{
    item_check_floor_drop(item);
    switch (item->mode) {
    case 0:
        item_dispatch_ballistic_drop(item);
        break;
    case 1:
        item_poll_drop_update_gate(item);
        break;
    case 2:
        item_dispatch_ground_motion(item);
        break;
    case 3:
        item_finish_ground_contact(item);
        break;
    case 4:
        item_attach_to_player_slot(item);
        break;
    case 5:
        item_held_variant_dispatch(item);
        break;
    case 6:
        item_recoil_arc_dispatch(item);
        break;
    case 7:
        item_floor_anim_kind_dispatch(item);
        break;
    case 8:
        item_floor_kind_dispatch(item);
        break;
    case 9:
    case 10:
    case 11:
        item_release_slot_and_free(item);
        break;
    }
}

Item *item_variant_spawn(int kind, int variant, int state, const Vec3 *position, int owner)
{
    int definition_offset;
    int model;
    int count;
    Item *item;
    model = ((ItemDefinition *)((char *)item_definitions +
                                (definition_offset = kind * sizeof(ItemDefinition))))
                ->model;
    count = model_bank_get_part_count((signed char)model, aux_model_bank);
    if (count < 0) {
        model = 0;
        count = model_bank_get_part_count(model, aux_model_bank);
    }
    if ((item = object_create_with_initializer(9, 0, count)) != 0) {
        model_bank_bind_object_parts(item, (signed char)model, aux_model_bank);
        item->update = item_variant_mode_dispatch;
        item->lifetime = 31;
        item->flags = 64;
        item_apply_type_scale(item);
        item->mode = 0;
        item->kind = kind;
        item->variant = variant;
        item->state = state;
        item_apply_model_and_clear_masks(item, item_definitions[item->kind].anim);
        item->animation = ((ItemDefinition *)((char *)item_definitions + definition_offset))->life;
        item_animation_flags_clear(item);
        item->position = *position;
        item_assign_slot(item, owner);
        return item;
    }
    return 0;
}
