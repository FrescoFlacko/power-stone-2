/* @unit 0c0caaf0-0c0cacac @fill 00 */
#include "ps2_math.h"
#include "ps2_item.h"
typedef struct ItemPart {
    unsigned char visible;
    char pad1[39];
    Vec3 position;
    char pad52[52];
    Vec3 *attachment;
} ItemPart;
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
    ItemPart *parts[4];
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
extern int aux_model_bank;
#define aux_model_bank ((void *)aux_model_bank) /* this unit's view */
extern int effect_model_bank;
#define effect_model_bank ((void *)effect_model_bank) /* this unit's view */
extern int model_bank_get_part_count(int, void *);
extern Item *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Item *, int, void *);
extern int model_bank_bind_single_part(ItemPart *, int, int, void *);
extern void item_apply_type_scale(Item *);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_animation_flags_clear(Item *);
extern void item_assign_slot(Item *, int);
extern void item_tick_variant_action(Item *);
extern void effect_owner_marker_spawn(Item *, int);
Item *item_create_timed_variant(int kind, int variant, int state, const Vec3 *position, int owner)
{
    ItemDefinition *definitions;
    int count, extra;
    Item *item;
    struct {
        int kind, state, variant;
        const Vec3 *position;
        int model_index, offset;
        signed char model;
    } args;
    (void)&args;
    args.kind = kind;
    args.variant = variant;
    args.state = state;
    args.position = position;
    args.model = ((ItemDefinition *)((char *)(definitions = item_definitions) +
                                     (args.offset = args.kind * sizeof(ItemDefinition))))
                     ->model;
    count = model_bank_get_part_count(args.model_index = args.model, aux_model_bank);
    if (count < 0)
        goto failed;
    goto second_lookup;
second_lookup:
    extra = model_bank_get_part_count(39, effect_model_bank);
    if (extra < 0)
        goto failed;
    count += extra;
    if ((item = object_create_with_initializer(9, 0, count))) {
        model_bank_bind_object_parts(item, args.model_index, aux_model_bank);
        model_bank_bind_single_part(item->parts[3], 0, 39, effect_model_bank);
        {
            ItemPart **parts = item->parts;
            parts[3]->attachment = &parts[0]->position;
        }
        item->update = item_tick_variant_action;
        item->lifetime = 543;
        item->flags = 64;
        item_apply_type_scale(item);
        {
            int zero = 0;
            item->mode = zero;
            item->kind = args.kind;
            item->variant = args.variant;
            item->state = args.state;
            item_apply_model_and_clear_masks(item, definitions[item->kind].anim);
            item->counter = zero;
        }
        item->animation = ((ItemDefinition *)((char *)definitions + args.offset))->life;
        item_animation_flags_clear(item);
        item->position = *args.position;
        item->scale.x = 1.0f;
        item->scale.y = 1.0f;
        item->scale.z = 1.0f;
        switch (item->kind) {
        case 8:
            item->timer = 300;
            break;
        case 9:
            item->timer = 360;
            break;
        case 10:
            item->timer = 480;
            break;
        }
        item->parts[1]->visible = 1;
        item->parts[2]->visible = 0;
        item->parts[3]->visible = 0;
        item_assign_slot(item, owner);
        effect_owner_marker_spawn(item, 0);
        return item;
    }
failed:
    return 0;
}
