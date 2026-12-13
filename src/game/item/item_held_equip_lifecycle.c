/* @unit 0c0ca114-0c0ca5d8 @fill 00 -extra=a=400 */
#include "ps2_item_tables.h"
#include "ps2_math.h"
#include "ps2_item.h"
#include "ps2_render.h"
typedef Ang3s Angles;

typedef ModelPart ItemPart;

typedef struct Item Item;
struct Item {
    char pad0;
    signed char player;
    char pad2[2];
    void (*update)(Item *);
    char pad8[12];
    signed char phase;
    char pad15[6];
    signed char step;
    char pad1c[0x8c];
    signed char visible;
    unsigned char mode;
    char padaa[2];
    unsigned short draw_flags;
    char padae[2];
    float alpha;
    char padb4[16];
    ItemPart *parts[2];
    char padcc[0x5e];
    Angles spin;
    char pad130[0x4c];
    float scale;
    char pad180[0x29c];
    unsigned char kind;
    signed char twin;
    char pad41e[6];
    signed char hold_kind;
};

typedef struct {
    signed char visible;
    char pad1[143];
} BodyPart;

typedef struct {
    signed char kind;
    char pad1[3];
    Item *item;
} HeldSlot;

typedef struct {
    char pad0[2];
    signed char action;
    char pad3[0xa5];
    signed char visible;
    char pada9[3];
    unsigned short draw_flags;
    char padae[2];
    float alpha;
    char padb4[0x4c];
    ItemPart *left_hand;
    char pad104[8];
    ItemPart *right_hand;
    char pad110[0x336];
    signed char left_part;
    signed char right_part;
    char pad448[0x2bc8 - 0x448];
    BodyPart left_parts[2][5];
    BodyPart right_parts[2][5];
    char pad3708[0x3714 - 0x3708];
    signed char active;
    signed char state;
    char pad3716[4];
    signed char costume;
    char pad371b[2];
    signed char stance;
    char pad371e[3];
    unsigned char grab_kind;
    char pad3722[0x3739 - 0x3722];
    signed char substate;
    char pad373a[0x386c - 0x373a];
    HeldSlot held[4];
    char pad388c[0x3938 - 0x388c];
} Player;

typedef ItemInfo ItemDefinition;

extern Player player_table[];
extern ItemDefinition item_definitions[];
extern const ItemAttachmentPreset item_attachment_presets[];
extern int aux_model_bank;

extern void object_destroy_and_unlink(Item *);
extern int model_bank_get_part_count(int, int);
extern Item *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(ItemPart *, int, int, int);
extern void item_animation_flags_clear(Item *);
extern void item_attach_owner_parts(Item *, int, int);

void item_held_equip_tick(Item *item)
{
    Player *owner = &player_table[item->player];
    int kind;
    HeldSlot *slot;

    switch (item->phase) {
    case 0:
        if (!owner->active) {
            item->phase++;
            return;
        }
        slot = &owner->held[item->hold_kind];
        if (slot->kind != item->kind || slot->item != item) {
            item->phase++;
            return;
        }
        if (owner->costume || (owner->state == 32 && owner->substate == 27)) {
            item->visible = 0;
            return;
        } else {
            item->visible = owner->visible;
        }
        if (0x400 & owner->draw_flags) {
            item->draw_flags = 0x40f;
            item->alpha = owner->alpha;
        } else {
            item->draw_flags = 15;
            item->alpha = 1.0f;
        }
        switch (item->hold_kind) {
        case 0:
        case 1:
            break;
        case 2:
            if (item->kind != 112) {
                owner->left_parts[owner->costume][owner->left_part].visible = 0;
                owner->right_parts[owner->costume][owner->right_part].visible = 0;
            }
            if ((kind = owner->grab_kind) == 41 || kind == 42)
                item->parts[0]->active = 0;
            else
                item->parts[0]->active = 1;
            break;
        case 3:
            if ((kind = owner->action) == 6 || kind == 7) {
                owner->left_hand->active = 1;
                owner->right_hand->active = 1;
            } else {
                owner->left_hand->active = 0;
                owner->right_hand->active = 0;
            }
            if (owner->stance == 6) {
                item->parts[0]->active = 0;
                item->parts[1]->active = 0;
            } else {
                item->parts[0]->active = 1;
                item->parts[1]->active = 1;
            }
            break;
        }
        break;
    default:
        switch (item->hold_kind) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            owner->left_parts[owner->costume][owner->left_part].visible = 1;
            owner->right_parts[owner->costume][owner->right_part].visible = 1;
            break;
        case 3:
            owner->left_hand->active = 1;
            owner->right_hand->active = 1;
            break;
        }
        object_destroy_and_unlink(item);
        break;
    }
}

Item *item_held_equip_spawn(int kind, int player)
{
    int hold_kind = item_attachment_presets[item_definitions[kind].hold_type].kind;
    Item *item;
    ItemPart *part;
    Angles *spin;
    signed char model;
    int count;

    switch (hold_kind) {
    case 0:
    case 1:
        model = item_definitions[kind].model;
        count = model_bank_get_part_count(model, aux_model_bank);
        if ((item = object_create_with_initializer(9, 0, count)) == 0)
            return 0;
        part = item->parts[0];
        model_bank_bind_part_origin(part, 0, model, aux_model_bank);
        part->active = 1;
        part->flags = 31;
        item->update = item_held_equip_tick;
        item->visible = 1;
        item->draw_flags = 0x40f;
        item->mode = 64;
        item->alpha = 1.0f;
        item->player = player;
        item->twin = 0;
        item->kind = kind;
        item->hold_kind = hold_kind;
        item->step = 0;
        item_animation_flags_clear(item);
        spin = &item->spin;
        spin->x = spin->y = spin->z = 0;
        item->scale = 1.0f;
        item_attach_owner_parts(item, player, item_definitions[item->kind].hold_type);
        break;
    case 2:
    case 3: {
        model = item_definitions[kind].model;
        count = model_bank_get_part_count(model, aux_model_bank) + 1;
        if ((item = object_create_with_initializer(9, 0, count)) != 0) {
            part = item->parts[0];
            model_bank_bind_part_origin(part, 0, model, aux_model_bank);
            part->active = 1;
            part->flags = 31;
            part = item->parts[1];
            model_bank_bind_part_origin(part, 0, model, aux_model_bank);
            part->active = 1;
            part->flags = 31;
            item->update = item_held_equip_tick;
            item->visible = 1;
            item->draw_flags = 15;
            item->mode = 64;
            item->alpha = 1.0f;
            item->player = player;
            item->twin = 1;
            item->kind = kind;
            item->hold_kind = hold_kind;
            item->step = 0;
            item_animation_flags_clear(item);
            spin = &item->spin;
            spin->x = spin->y = spin->z = 0;
            item->scale = 1.0f;
            item_attach_owner_parts(item, player, item_definitions[item->kind].hold_type);
            if (item->kind == 119) {
                item->parts[0]->rotation.y = (unsigned short)(item->parts[0]->rotation.y + 0xc000);
                item->parts[1]->rotation.y = (unsigned short)(item->parts[1]->rotation.y + 0xc000);
                item->parts[0]->position.y -= 9.0f;
                item->parts[1]->position.y -= 9.0f;
            }
        } else
            return 0;
        break;
    }
    default:
        goto fail;
    }
    player_table[player].held[hold_kind].item = item;
    return item;
fail:
    return 0;
}
