/* @unit 0c0f18d4-0c0f1a44 @fill 00 */
#include "ps2_math.h"
#include "ps2_item.h"
#include "ps2_stage.h"
/* Stage item placed and turned from its spawn table, then dispatched to its action handler. */
typedef Vec3i Vec;
typedef struct Item {
    char pad0;
    signed char player;
    signed char slot, home;
    char pad4[16];
    signed char phase;
    char pad15[19];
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
typedef SpawnPoint Spawn;
extern Spawn stage_item_turned_placements[];
extern ItemAttr item_definition_anims[];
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

void stage_item_turned_dispatch(Item *p)
{
    switch (p->phase) {
    case 0:
        p->visible = 1;
        p->home = p->slot;
        p->position = stage_item_turned_placements[p->slot].position;
        p->heading = stage_item_turned_placements[p->slot].heading;
        p->kind = 200;
        p->mode = 3;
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
            item_action_place_wait(p, &stage_item_turned_placements[p->home].position,
                                   stage_item_turned_placements[p->home].heading);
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
    }
}
