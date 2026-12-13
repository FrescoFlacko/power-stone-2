/* @unit 0c0d522c-0c0d5500 @fill 00 */
#include "ps2_math.h"
#include "ps2_item.h"
typedef Vec3i Vec;
typedef Vec3 Scale;
typedef struct Item {
    char pad0;
    signed char player;
    signed char slot, home;
    char pad4[16];
    signed char phase, subphase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec position;
    int pitch, heading, spin;
    Scale scale;
    char pad4c[0xa4 - 0x4c];
    int spin_speed;
    signed char visible;
    char pada9[3];
    short flash;
    char padae[0x12e - 0xae];
    short flags;
    char pad130[0x41c - 0x130];
    unsigned char kind;
    signed char action;
    char pad41e[6];
    signed char mode;
} Item;
extern Vec item_slot_home_positions[];
extern ItemAttr item_definition_anims[];
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_enter_state(Item *, signed char, signed char);
extern void item_animation_flags_clear(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *);

void item_action_blink_respawn(Item *p)
{
    switch (p->subphase) {
    case 0:
        p->flags = 0;
        p->timer = 60;
        p->subphase++;
    case 1:
        p->visible = (p->timer & 4) >> 2;
        if (--p->timer <= 0) {
            item_enter_state(p, 2, p->player);
            p->visible = 1;
            item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
            p->scale.x = p->scale.y = p->scale.z = 1.0f;
        }
    }
}

void item_action_place_wait(Item *p, Vec *position, int heading)
{
    switch (p->subphase) {
    case 0:
        p->timer = 300;
        p->visible = 0;
        p->position = *position;
        p->heading = heading;
        p->subphase++;
        p->spin_speed = p->pitch = p->spin = 0;
        p->flags = 0;
    case 1:
        if (--p->timer <= 0) {
            item_enter_state(p, 0, p->player);
            item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
            p->flags = 0;
        }
    }
}

void object_action_two_noop()
{
}

void item_action_flash_blink(Item *p)
{
    switch (p->subphase) {
    case 0:
        p->subphase++;
        p->flash = 0;
        p->timer = 60;
        item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
        p->flags = 0;
    case 1:
        p->visible = (p->timer & 4) >> 2;
        if (--p->timer <= 0) {
            item_enter_state(p, 1, p->player);
            item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
            p->flags = 0;
            p->flash = 15;
            p->visible = 0;
        }
    }
}

void item_slot_spawn_dispatch(Item *p)
{
    switch (p->phase) {
    case 0:
        p->visible = 1;
        p->home = p->slot;
        p->kind = 200;
        p->mode = 0;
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
            item_action_place_wait(p, &item_slot_home_positions[p->home], 0);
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
