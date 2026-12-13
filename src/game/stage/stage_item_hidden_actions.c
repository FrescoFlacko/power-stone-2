/* @unit 0c0f59c8-0c0f5c54 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
/* Hidden stage item: burst and hide helpers, placement init and the action table dispatcher. */
typedef Ang3s Angles;
typedef Vec3i Vec;
typedef struct Item {
    char pad0;
    signed char player;
    signed char slot;
    char pad3[17];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec position;
    int pitch, heading, spin;
    char pad40[0xa8 - 0x40];
    signed char visible;
    char pada9;
    signed char blink, blink_rate;
    short flags;
    char padae[0x12a - 0xae];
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
typedef SpawnPoint Spawn;
extern ItemAttr item_definition_anims[];
extern Spawn stage_item_hidden_spawns[];
extern signed char current_stage;
extern void item_spawn_random_thrown(Vec *, int, int);
extern void effects_spawn_configured_burst(Vec *, int, int, int);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_enter_state(Item *, signed char, signed char);
extern void item_animation_flags_clear(Item *);
extern void item_reveal_blink_tick(Item *);
extern void item_hidden_placement_tick(Item *, Vec *, int);
extern void item_dispatch_ground_motion(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_recoil_arc_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *);
extern void item_floor_kind_dispatch(Item *);

void stage_item_burst_hide(Item *p)
{
    Angles *a;
    item_spawn_random_thrown(&p->position, 0, 0);
    if (current_stage == 7)
        effects_spawn_configured_burst(&p->position, 15, -1, 1);
    else if (current_stage == 9)
        effects_spawn_configured_burst(&p->position, 16, -1, 1);
    item_enter_state(p, 11, p->player);
    item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
    a = &p->angles;
    a->z = 0;
    a->x = 0;
    p->angles.y = 0;
    p->flags = 15;
    p->visible = 0;
}

void stage_item_quiet_hide(Item *p)
{
    Angles *a;
    item_enter_state(p, 1, p->player);
    item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
    a = &p->angles;
    a->z = 0;
    a->x = 0;
    p->angles.y = 0;
    p->flags = 15;
    p->visible = 0;
}

void stage_item_hidden_dispatch(Item *p)
{
    switch (p->phase) {
    case 0:
        p->visible = 1;
        p->kind = 195;
        p->mode = 12;
        item_enter_state(p, 1, p->player);
        item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
        p->wait = p->delay = item_definition_anims[p->kind].delay;
        item_animation_flags_clear(p);
        p->last = -1;
        p->pitch = p->heading = p->spin = 0;
        p->timer = 2;
        p->blink = 1;
        p->blink_rate = 4;
        p->phase++;
    case 1:
        switch (p->action) {
        case 0:
            item_reveal_blink_tick(p);
            break;
        case 1:
            item_hidden_placement_tick(p, &stage_item_hidden_spawns[p->slot].position,
                                       stage_item_hidden_spawns[p->slot].heading);
            break;
        case 2:
            item_dispatch_ground_motion(p);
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
            stage_item_burst_hide(p);
            break;
        case 3:
        case 11:
            stage_item_quiet_hide(p);
            break;
        }
    }
}
