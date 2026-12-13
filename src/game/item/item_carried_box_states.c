/* @unit 0c0f0d18-0c0f105c @fill 00 */
#include "ps2_math.h"
#include "ps2_item.h"
#include "ps2_stage.h"
/* Carried stage item: place item 195 at its variant's spot (offset by its controller), keep it there while
   hidden, and the pickup ending that chooses its pickup motion by round state. */
typedef struct Placement {
    Vec3 position;
    int heading;
} Placement;
typedef struct Item {
    signed char active, owner, variant;
    char pad3[0x14 - 3];
    signed char phase;
    char pad15[0x1b - 0x15];
    signed char slot;
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    char pad34[4];
    int heading;
    char pad3c[0xa8 - 0x3c];
    signed char hidden, pada9, solid, layer;
    short kind;
    char padae[0x126 - 0xae];
    signed char landed;
    char pad127[0x12a - 0x127];
    short glow[3];
    char pad130[0x160 - 0x130];
    float life_f;
    char pad164[0x41c - 0x164];
    unsigned char type;
    signed char step;
    char pad41e[2];
    short life;
    signed char held;
    signed char hold;
    signed char mode;
} Item;
extern ItemInfo item_definitions[];
extern Placement item_carried_box_placements[];
extern StageControl stage_control;
extern signed char stage_area;
extern void item_reset_drop_slots(Item *);
extern int item_tick_hidden_spawn_delay(Item *, Placement *, int);
extern void item_release_slot_and_free(Item *);
extern void effects_spawn_configured_burst(Vec3 *, int, int, int);
extern void item_enter_state(Item *, signed char, signed char);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_spawn_random_thrown(Vec3 *, int, int);
extern void item_animation_flags_clear(Item *);
extern void item_reveal_blink_tick(Item *);
extern void item_dispatch_ground_motion(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_recoil_arc_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *);
extern void item_floor_kind_dispatch(Item *);
extern void object_destroy_and_unlink(Item *);
void item_carried_box_pickup(Item *p);
void item_carried_box_place(Item *p);

void item_carried_box_pickup(Item *p)
{
    effects_spawn_configured_burst(&p->position, 7, stage_area, 1);
    item_spawn_random_thrown(&p->position, 0, 0);
    if ((p->variant <= 7 && stage_area > 0) ||
        (p->variant >= 8 && p->variant <= 18 && stage_area > 1))
        item_enter_state(p, 11, p->owner);
    else
        item_reset_drop_slots(p);
}

void item_carried_box_place(Item *p)
{
    p->position = item_carried_box_placements[p->variant].position;
    p->heading = item_carried_box_placements[p->variant].heading;
    if (p->slot != -1) {
        p->position.x += ((struct Item *)stage_control.controllers[p->slot])->position.x;
        p->position.y += ((struct Item *)stage_control.controllers[p->slot])->position.y;
        p->position.z += ((struct Item *)stage_control.controllers[p->slot])->position.z;
    }
}

void item_carried_box_tick(Item *p)
{
    switch (p->phase) {
    case 0:
        p->hidden = 1;
        p->type = 195;
        p->mode = 1;
        item_enter_state(p, 0, p->owner);
        p->timer = 0;
        item_apply_model_and_clear_masks(p, item_definitions[p->type].anim);
        p->life = item_definitions[p->type].life;
        p->life_f = (float)item_definitions[p->type].life;
        p->held = 0;
        p->hold = -1;
        item_carried_box_place(p);
        p->phase++;
        p->landed = 0;
        p->solid = 1;
        p->layer = 4;
        if (stage_control.subphase >= 14) {
            object_destroy_and_unlink(p);
            return;
        }
    case 1:
        switch (p->step) {
        case 0:
            item_reveal_blink_tick(p);
            break;
        case 1:
            if (item_tick_hidden_spawn_delay(p, &item_carried_box_placements[p->variant],
                                             item_carried_box_placements[p->variant].heading))
                item_carried_box_place(p);
            break;
        case 2:
            item_dispatch_ground_motion(p);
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
            item_carried_box_pickup(p);
            break;
        case 11:
            item_release_slot_and_free(p);
            break;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
