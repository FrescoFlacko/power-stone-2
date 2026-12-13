/* @unit 0c0c9db8-0c0ca114 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_item.h"
#include "ps2_actor.h"

typedef struct ItemPart {
    unsigned char visible;
    char pad1[39];
    float matrix[16];
    void *anchor;
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
} ItemPart;

typedef struct Item Item;
struct Item {
    signed char active;
    signed char player;
    signed char subkind;
    char pad3;
    void (*update)(Item *);
    char pad8[12];
    signed char phase;
    signed char substate;
    char pad16[5];
    signed char state;
    char pad1c[12];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa4 - 0x4c];
    void *anchor;
    signed char visible;
    unsigned char flags;
    char padAA[2];
    short lifetime;
    char padAE[22];
    ItemPart *parts[16];
    char pad104[42];
    short counter;
    char pad130[748];
    unsigned char kind;
    signed char mode;
    char pad41e[2];
    short animation;
    char pad422[2];
    signed char variant;
};

typedef ItemInfo ItemDefinition;

typedef struct Player {
    char pad0[20];
    signed char phase;
    signed char substate;
    char pad16[18];
    Vec3 position;
    Ang3 rotation;
    char pad40[192];
    ItemPart *hand_part;
    char pad104[0x3715 - 0x104];
    signed char action;
    char pad3716[0x376c - 0x3716];
    Item *held_item;
    char pad3770[0x3938 - 0x3770];
} Player;

extern ItemDefinition item_definitions[];
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern int aux_model_bank;
#define aux_model_bank ((void *)aux_model_bank) /* this unit's view */

extern void item_enter_state(Item *, int, signed char);
extern int model_bank_get_part_count(int, void *);
extern Item *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Item *, int, void *);
extern void item_apply_type_scale(Item *);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_animation_flags_clear(Item *);
extern void item_assign_slot(Item *, int);
extern int item_animation_type_one_complete(Item *);
extern int item_not_held_by_owner(Item *);
extern void item_release_slot_and_free(Item *);
extern int item_check_floor_drop(Item *);
extern void item_dispatch_ballistic_drop(Item *);
extern void item_poll_drop_update_gate(Item *);
extern void item_dispatch_ground_motion(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_recoil_arc_dispatch(Item *);

void item_hand_attach_enter_held(Item *item);
void item_hand_attach_reset_part(Item *item);
void item_hand_attach_idle_noop();
void item_hand_attach_held_tick(Item *p);
void item_hand_attach_finish_anim(Item *item);
void item_hand_attach_mode_dispatch(Item *item);

void item_hand_attach_enter_held(Item *item)
{
    Player *owner = &player_table[item->player];
    item_enter_state(item, 5, item->player);
    owner->held_item = item;
}

void item_hand_attach_reset_part(Item *item)
{
    item->counter = 0;
    item->parts[0]->position.x = item->parts[0]->position.y = item->parts[0]->position.z = 0.0f;
    item->parts[0]->rotation.x = item->parts[0]->rotation.y = item->parts[0]->rotation.z = 0;
    item->substate++;
}

void item_hand_attach_idle_noop()
{
}

void item_hand_attach_held_tick(Item *p)
{
    Player *owner = &player_table[p->player];
    if (item_animation_type_one_complete(p)) {
        item_enter_state(p, 6, p->player);
        return;
    }
    if (item_not_held_by_owner(p)) {
        item_enter_state(p, 6, p->player);
        return;
    }
    if (owner->action == 5 || owner->action == 6 || (owner->action == 7 && owner->substate == 1)) {
        p->position.x = 34.0f;
        p->position.y = -21.7f;
        p->position.z = 0.0f;
        p->rotation.x = 0;
        p->rotation.y = 0x4000;
        p->rotation.z = 0;
        p->anchor = &owner->hand_part->matrix[0];
        p->parts[0]->position.x = p->parts[0]->position.y = p->parts[0]->position.z = 0.0f;
        p->parts[0]->rotation.x = p->parts[0]->rotation.y = p->parts[0]->rotation.z = 0;
    } else {
        p->anchor = 0;
        p->position = owner->position;
        p->position.y += 20.0f;
        p->rotation.y = owner->rotation.y;
    }
    switch (p->substate) {
    case 0:
        item_hand_attach_reset_part(p);
        break;
    case 1:
        item_hand_attach_idle_noop(p);
        break;
    }
    owner->held_item = p;
}

void item_hand_attach_finish_anim(Item *item)
{
    item_animation_type_one_complete(item);
}

void item_hand_attach_mode_dispatch(Item *item)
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
        item_hand_attach_enter_held(item);
        break;
    case 5:
        item_hand_attach_held_tick(item);
        break;
    case 6:
        item_recoil_arc_dispatch(item);
        break;
    case 7:
    case 8:
        item_hand_attach_finish_anim(item);
        break;
    case 9:
    case 10:
    case 11:
        item_release_slot_and_free(item);
        break;
    }
}

void *item_hand_attach_spawn(int kind, int variant, int state, const Vec3 *position, int owner)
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
        item->update = item_hand_attach_mode_dispatch;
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
