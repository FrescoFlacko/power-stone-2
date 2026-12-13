/* @unit 0c0f105c-0c0f1268 @fill 00 */
#include "ps2_math.h"
#include "ps2_item.h"
/* Owner-following stage item: placed from its spawn table and kept beside its owner while acting. */
typedef Vec3 Vec;
typedef struct Item {
    char pad0;
    signed char player;
    signed char slot, home;
    char pad4[12];
    struct Item *owner;
    signed char phase;
    char pad15[5];
    signed char lit, owner_slot;
    char pad1c[12];
    Vec position;
    int pitch, heading, spin;
    char pad40[0xa8 - 0x40];
    signed char visible;
    char pada9[0x41c - 0xa9];
    unsigned char kind;
    signed char action;
    char pad41e[6];
    signed char mode;
} Item;
typedef struct Spawn {
    Vec position;
    int heading;
} Spawn;
extern Spawn stage_item_follow_placements[];
extern Item *stage_anchor_objects[];
extern signed char stage_layout_switching;
extern ItemAttr item_definition_anims[];
extern void object_destroy_and_unlink(Item *);
extern int item_check_floor_drop(Item *);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_enter_state(Item *, signed char, signed char);
extern void item_animation_flags_clear(Item *);
extern void item_action_blink_respawn(Item *);
extern void item_action_place_wait(Item *, Vec *, int);
extern void object_action_two_noop(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *);
extern void item_action_flash_blink(Item *);

void stage_item_follow_owner(Item *p)
{
    if (p->slot == 1) {
        p->position = p->owner->position;
        p->position.x -= 200.0f;
        p->position.z += 200.0f;
        p->position.y += 50.0f;
    }
}

void stage_item_follow_dispatch(Item *p)
{
    switch (p->phase) {
    case 0:
        p->visible = 1;
        p->home = p->slot;
        p->position = stage_item_follow_placements[p->slot].position;
        p->heading = stage_item_follow_placements[p->slot].heading;
        if (p->owner_slot >= 0)
            p->owner = stage_anchor_objects[p->owner_slot];
        p->kind = 200;
        p->mode = 6;
        item_enter_state(p, 2, p->player);
        item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
        item_animation_flags_clear(p);
        p->phase++;
        p->lit = 0;
    case 1:
        if (stage_layout_switching)
            p->lit = 1;
        switch (p->action) {
        case 0:
            stage_item_follow_owner(p);
            item_action_blink_respawn(p);
            break;
        case 1:
            stage_item_follow_owner(p);
            item_action_place_wait(p, &stage_item_follow_placements[p->home].position,
                                   stage_item_follow_placements[p->home].heading);
            break;
        case 2:
            stage_item_follow_owner(p);
            object_action_two_noop(p);
            if (item_check_floor_drop(p))
                object_destroy_and_unlink(p);
            break;
        case 4:
            item_attach_to_player_slot(p);
            break;
        case 5:
            item_held_variant_dispatch(p);
            break;
        case 7:
            item_floor_anim_kind_dispatch(p);
            break;
        case 3:
        case 6:
        case 9:
        case 10:
        case 11:
            item_action_flash_blink(p);
            break;
        }
    }
}
