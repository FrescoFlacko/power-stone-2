/* @unit 0c0db880-0c0dbad4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Bursting stage item: reveal after a delay, then dispatch through the item action table. */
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
extern signed char stage_area;
extern void object_destroy_and_unlink(Item *);
extern void effects_spawn_configured_burst(Vec *, int, int, int);
extern void audio_send_indexed_command_pair(int, Vec *);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_enter_state(Item *, signed char, signed char);
extern void item_dispatch_ballistic_drop(Item *);
extern void item_poll_drop_update_gate(Item *);
extern void item_dispatch_ground_motion(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_recoil_arc_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *);
extern void item_floor_kind_dispatch(Item *);
extern void item_release_slot_and_free(Item *);

void stage_item_burst_effect(Item *p)
{
    effects_spawn_configured_burst(&p->position, 8, 0, 2);
    audio_send_indexed_command_pair(40, 0);
    item_enter_state(p, 11, p->player);
}

void stage_item_burst_dispatch(Item *p)
{
    Angles *a;
    switch (p->phase) {
    case 0:
        switch (p->sub) {
        case 0:
            p->kind = 195;
            p->mode = 4;
            p->delay = item_definition_anims[p->kind].delay;
            p->wait = p->delay;
            p->hold = 0;
            p->last = -1;
            p->shown = 0;
            item_enter_state(p, 0, p->player);
            item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
            a = &p->angles;
            a->x = 0;
            a->z = a->y = 0;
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
            item_dispatch_ballistic_drop(p);
            break;
        case 1:
            item_poll_drop_update_gate(p);
            break;
        case 2:
            item_dispatch_ground_motion(p);
            if (stage_area != 2) {
                p->timer = 1;
                p->phase++;
            }
            break;
        case 3:
            item_finish_ground_contact(p);
            break;
        case 4:
            item_attach_to_player_slot(p);
            break;
        case 5:
            item_held_variant_dispatch(p);
            break;
        case 6:
            item_recoil_arc_dispatch(p);
            break;
        case 7:
            item_floor_anim_kind_dispatch(p);
            break;
        case 8:
            item_floor_kind_dispatch(p);
            break;
        case 9:
        case 10:
            stage_item_burst_effect(p);
            break;
        case 11:
            item_release_slot_and_free(p);
            break;
        }
        break;
    default:
        if (--p->timer == 0)
            object_destroy_and_unlink(p);
    }
}
