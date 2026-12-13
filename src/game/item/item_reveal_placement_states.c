/* @unit 0c0d409c-0c0d4558 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
/* Item reveal, hidden-placement and timed stage-placement state callbacks, and the item 195 driver. */
typedef Ang3s Angles;
typedef Vec3i Vec;
typedef struct Item {
    char pad0;
    signed char player;
    signed char slot;
    char pad3[17];
    signed char state;
    signed char phase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec position;
    int pitch, heading, spin;
    float scale_x, scale_y, scale_z;
    char pad4c[88];
    void *parent;
    signed char visible;
    char pada9;
    signed char ground_check;
    signed char ground_mode;
    short flags;
    char padae[120];
    signed char lock;
    char pad127[3];
    Angles angles;
    char pad130[48];
    float size;
    char pad164[696];
    unsigned char kind;
    signed char mode;
    char pad41e[2];
    short radius;
    char pad422;
    signed char link;
    signed char variant;
} Item;
typedef struct {
    signed char animation;
    char pad1[7];
    short size;
    char rest[42];
} ItemAttr;
typedef SpawnPoint ItemPlacement;
extern ItemAttr item_definition_anims[];
extern ItemPlacement stage_item_slot_placements[];
extern signed char stage_area;
int item_apply_model_and_clear_masks(Item *, int);
void item_enter_state(Item *, signed char, signed char);
void effects_spawn_configured_burst(Vec *, int, int, int);
int item_spawn_random_thrown(Vec *, int, int);
void item_animation_flags_clear(Item *);
void object_destroy_and_unlink(Item *);
void item_dispatch_ground_motion(Item *);
void item_finish_ground_contact(Item *);
void item_attach_to_player_slot(Item *);
void item_held_variant_dispatch(Item *);
void item_recoil_arc_dispatch(Item *);
void item_floor_anim_kind_dispatch(Item *);
void item_floor_kind_dispatch(Item *);

void item_reveal_blink_tick(Item *p)
{
    Angles *a;
    switch (p->phase) {
    case 0:
        a = &p->angles;
        a->z = 0;
        a->x = 0;
        p->angles.y = 0;
        p->phase++;
    case 1:
        p->visible = (p->timer & 4) >> 2;
        if (--p->timer <= 0) {
            item_enter_state(p, 2, p->player);
            p->visible = 1;
            item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
            p->scale_x = p->scale_y = p->scale_z = 1.0f;
        }
    }
}

void item_hidden_placement_tick(Item *p, Vec *position, int heading)
{
    Angles *a;
    switch (p->phase) {
    case 0:
        p->timer = 300;
        p->visible = 0;
        p->position = *position;
        p->heading = heading;
        p->phase++;
        p->spin = 0;
        p->pitch = 0;
        p->parent = 0;
        item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
        a = &p->angles;
        a->z = 0;
        a->x = 0;
        p->angles.y = 0;
    case 1:
        if (--p->timer <= 0) {
            item_enter_state(p, 0, p->player);
            p->visible = 0;
            a = &p->angles;
            a->z = 0;
            a->x = 0;
            p->angles.y = 0;
            p->timer = 60;
        }
    }
}

void stage_item_placement_countdown(Item *item, Vec *position, int heading, short duration)
{
    switch (item->phase) {
    case 0:
        item->timer = duration;
        item->visible = 0;
        item->position = *position;
        item->heading = heading;
        item->phase++;
        item->spin = 0;
        item->pitch = 0;
        item->parent = 0;
        item_apply_model_and_clear_masks(item, item_definition_anims[item->kind].animation);
        {
            Angles *rotation = &item->angles;
            rotation->z = 0;
            rotation->x = 0;
            item->angles.y = 0;
        }
        /* Fall through into the countdown. */
    case 1:
        if (--item->timer <= 0) {
            item_enter_state(item, 0, item->player);
            {
                Angles *rotation = &item->angles;
                rotation->z = 0;
                rotation->x = 0;
                item->angles.y = 0;
            }
            item->timer = 60;
        }
        break;
    }
}

void stage_item_placement_effect_reset(Item *item)
{
    effects_spawn_configured_burst(&item->position, 3, 0, 2);
    item_enter_state(item, 1, item->player);
    item_apply_model_and_clear_masks(item, item_definition_anims[item->kind].animation);
    {
        Angles *rotation = &item->angles;
        rotation->z = 0;
        rotation->x = 0;
        item->angles.y = 0;
    }
    item->flags = 15;
    item->visible = 0;
    item_spawn_random_thrown(&item->position, 0, 0);
}

void stage_item_placement_model_reset(Item *item)
{
    item_enter_state(item, 1, item->player);
    item_apply_model_and_clear_masks(item, item_definition_anims[item->kind].animation);
    {
        Angles *rotation = &item->angles;
        rotation->z = 0;
        rotation->x = 0;
        item->angles.y = 0;
    }
    item->flags = 15;
    item->visible = 0;
}

void stage_item_placement_driver(Item *p)
{
    switch (p->state) {
    case 0:
        p->visible = 1;
        p->kind = 195;
        p->variant = 3;
        item_enter_state(p, 0, p->player);
        p->timer = 0;
        item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
        p->radius = p->size = item_definition_anims[p->kind].size;
        item_animation_flags_clear(p);
        p->link = -1;
        p->position = stage_item_slot_placements[p->slot].position;
        p->heading = stage_item_slot_placements[p->slot].heading;
        p->state++;
        p->lock = 0;
        p->ground_check = 1;
        p->ground_mode = 4;
    case 1:
        if (stage_area == 1) {
            object_destroy_and_unlink(p);
            return;
        }
        switch (p->mode) {
        case 0:
            item_reveal_blink_tick(p);
            break;
        case 1:
            item_hidden_placement_tick(p, &stage_item_slot_placements[p->slot].position,
                                       stage_item_slot_placements[p->slot].heading);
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
            stage_item_placement_effect_reset(p);
            break;
        case 11:
            stage_item_placement_model_reset(p);
            break;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
