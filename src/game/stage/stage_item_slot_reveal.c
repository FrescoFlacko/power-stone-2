/* @unit 0c0d859c-0c0d87d8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Stage item that appears at its placement slot after a reveal delay, acts, then times out. */
typedef Ang3s Angles;
typedef Vec3i Vec;
typedef struct Item {
    char pad0;
    signed char player;
    signed char slot;
    char pad3[17];
    signed char phase, sub;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec position;
    int pitch, heading, spin;
    char pad40[0xa8 - 0x40];
    signed char visible;
    char pada9[0x126 - 0xa9];
    signed char shown;
    char pad127[3];
    Angles angles;
    char pad130[0x160 - 0x130];
    float delay;
    char pad164[0x41c - 0x164];
    unsigned char kind;
    signed char action;
    char pad41e[2];
    short wait;
    signed char hold, last;
    signed char mode;
} Item;
typedef struct {
    signed char animation;
    char pad1[7];
    short delay;
    char rest[42];
} ItemAttr;
extern ItemAttr item_definition_anims[];
extern Vec stage_item_slot_reveal_positions[];
extern int stage_item_slot_reveal_headings[];
extern void object_destroy_and_unlink(Item *);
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

void stage_item_slot_reveal_tick(Item *p)
{
    Angles *a;
    switch (p->phase) {
    case 0:
        switch (p->sub) {
        case 0:
            p->kind = 200;
            p->mode = 1;
            item_enter_state(p, 2, p->player);
            item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
            item_animation_flags_clear(p);
            p->delay = item_definition_anims[p->kind].delay;
            p->wait = p->delay;
            p->hold = 0;
            p->last = -1;
            p->shown = 1;
            a = &p->angles;
            a->z = a->y = a->x = 0;
            p->position = stage_item_slot_reveal_positions[p->slot];
            p->heading = stage_item_slot_reveal_headings[p->slot];
            p->timer = 1;
            p->sub++;
        case 1:
            if (--p->timer == 0) {
                p->angles.z = -1;
                p->visible = 1;
                p->phase++;
                p->sub = 0;
                return;
            }
        }
        break;
    case 1:
        switch (p->action) {
        case 0:
            item_action_blink_respawn(p);
            break;
        case 1:
            item_action_place_wait(p, &stage_item_slot_reveal_positions[p->slot],
                                   stage_item_slot_reveal_headings[p->slot]);
            break;
        case 2:
            object_action_two_noop(p);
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
        if (--p->timer == 0)
            object_destroy_and_unlink(p);
    }
}
