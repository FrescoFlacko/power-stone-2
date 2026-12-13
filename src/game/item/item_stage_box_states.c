/* @unit 0c0f2628-0c0f2960 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_item.h"
/* Timed placed item: spawn at its variant's placement as item 195 with the placement's mode, retire when the
   round ends outside the carried states, and the pickup endings (with the placement's sound when unheld). */
typedef struct Placement {
    Vec3 position;
    int heading, mode, sound;
} Placement;
typedef struct Item {
    signed char active, owner, variant;
    char pad3[0x14 - 3];
    signed char phase;
    char pad15[0x1c - 0x15];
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
    char pad422;
    signed char hold;
    signed char mode;
} Item;
extern ItemInfo item_definitions[];
extern Placement item_stage_box_placements[];
extern signed char stage_layout_switching;
extern int actor_find_tagged_opponent_b(Item *);
extern void stage_item_placement_countdown(Item *, Placement *, int, int);
extern void effects_spawn_configured_burst(Vec3 *, int, int, int);
extern void item_enter_state(Item *, int, int);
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
void item_stage_box_pickup_burst(Item *p);
void item_stage_box_pickup(Item *p);

void item_stage_box_pickup_burst(Item *p)
{
    if (actor_find_tagged_opponent_b(p) == 0)
        effects_spawn_configured_burst(&p->position, item_stage_box_placements[p->variant].sound,
                                       -1, 2);
    item_enter_state(p, 1, p->owner);
    item_apply_model_and_clear_masks(p, item_definitions[p->type].anim);
    p->glow[0] = p->glow[2] = 0;
    p->glow[1] = 0;
    p->kind = 15;
    p->hidden = 0;
    item_spawn_random_thrown(&p->position, 0, 0);
}

void item_stage_box_pickup(Item *p)
{
    item_enter_state(p, 1, p->owner);
    item_apply_model_and_clear_masks(p, item_definitions[p->type].anim);
    p->glow[0] = p->glow[2] = 0;
    p->glow[1] = 0;
    p->kind = 15;
    p->hidden = 0;
}

void item_stage_box_tick(Item *p)
{
    switch (p->phase) {
    case 0:
        p->hidden = 1;
        p->type = 195;
        p->mode = item_stage_box_placements[p->variant].mode;
        item_enter_state(p, 0, p->owner);
        p->timer = 0;
        item_apply_model_and_clear_masks(p, item_definitions[p->type].anim);
        item_animation_flags_clear(p);
        p->life = p->life_f = (float)item_definitions[p->type].life;
        p->hold = -1;
        p->position = item_stage_box_placements[p->variant].position;
        p->heading = item_stage_box_placements[p->variant].heading;
        p->phase++;
        p->landed = 0;
        p->solid = 1;
        p->layer = 4;
    case 1:
        if (p->step != 4 && p->step != 5 && stage_layout_switching) {
            object_destroy_and_unlink(p);
            break;
        }
        switch (p->step) {
        case 0:
            item_reveal_blink_tick(p);
            break;
        case 1:
            stage_item_placement_countdown(p, &item_stage_box_placements[p->variant],
                                           item_stage_box_placements[p->variant].heading, 600);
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
            item_stage_box_pickup_burst(p);
            break;
        case 11:
            item_stage_box_pickup(p);
            break;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
