/* @unit 0c0f4cec-0c0f4f28 @fill 00 */
#include "ps2_math.h"
#include "ps2_item.h"
/* Stage item placed from its spawn table; retires early by stage progress, blinking out on exit. */
typedef Vec3 Vec;
typedef struct Item {
    char pad0;
    signed char player;
    signed char slot, home;
    char pad4[12];
    struct Item *owner;
    signed char phase, sub;
    char pad16[5];
    signed char owner_slot;
    short timer;
    char pad1e[10];
    Vec position;
    int pitch, heading, spin;
    char pad40[0xa8 - 0x40];
    signed char visible;
    char pada9[0x12e - 0xa9];
    short roll;
    char pad130[0x41c - 0x130];
    unsigned char kind;
    signed char action;
    char pad41e[6];
    signed char mode;
} Item;
typedef struct Spawn {
    Vec position;
    int heading;
} Spawn;
extern Spawn stage_item_retire_placements[];
extern Item *stage_anchor_objects[];
extern signed char stage_control_mode;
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

void stage_item_retire_dispatch(Item *p)
{
    switch (p->phase) {
    case 0:
        p->visible = 1;
        p->home = p->slot;
        p->position = stage_item_retire_placements[p->slot].position;
        p->heading = stage_item_retire_placements[p->slot].heading;
        if (p->owner_slot >= 0)
            p->owner = stage_anchor_objects[p->owner_slot];
        p->kind = 200;
        p->mode = 6;
        item_enter_state(p, 2, p->player);
        item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
        item_animation_flags_clear(p);
        p->phase++;
    case 1:
        switch (p->action) {
        case 0:
            item_action_blink_respawn(p);
            break;
        case 1:
            item_action_place_wait(p, &stage_item_retire_placements[p->home].position,
                                   stage_item_retire_placements[p->home].heading);
            break;
        case 2:
            object_action_two_noop(p);
            if (p->slot <= 5 && stage_control_mode > 0 ||
                p->slot >= 6 && p->slot <= 8 && stage_control_mode > 2) {
                p->phase = 99;
                p->sub = 0;
            } else if (item_check_floor_drop(p)) {
                object_destroy_and_unlink(p);
            }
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
        break;
    default:
        switch (p->sub) {
        case 0:
            p->sub++;
            p->timer = 60;
            item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
            p->roll = 0;
        case 1:
            p->visible = (p->timer & 4) >> 2;
            if (--p->timer <= 0)
                object_destroy_and_unlink(p);
        }
    }
}
