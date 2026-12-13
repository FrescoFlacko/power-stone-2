/* @unit 0c0e2418-0c0e25ac @fill 00 */
#include "ps2_math.h"
typedef struct Entry {
    Vec3 pos;
    int heading;
} Entry;
typedef struct Object {
    signed char pad0, id, kind, pad3;
    char pad4[16];
    signed char state;
    char pad21[19];
    Vec3 pos;
    int angle_x, angle_y;
    char pad60[108];
    signed char active;
    char pad169[3];
    short flags;
    char pad174[178];
    float health;
    char pad356[696];
    unsigned char item;
    signed char phase;
    char pad1054[2];
    short timer;
    char pad1058;
    signed char slot;
} Object;
extern signed char stage_area;
extern signed char item_definition_anims[];
extern Entry stage_item201_placements[];
extern void object_destroy_and_unlink(Object *);
extern void item_enter_state(Object *, int, int);
extern int item_apply_model_and_clear_masks(Object *, int);
extern void item_animation_flags_clear(Object *);
extern void item_dispatch_ballistic_drop(Object *);
extern void item_poll_drop_update_gate(Object *);
extern void item_dispatch_ground_motion(Object *);
extern void item_finish_ground_contact(Object *);
extern void item_attach_to_player_slot(Object *);
extern void item_held_variant_dispatch(Object *);
extern void item_recoil_arc_dispatch(Object *);
extern void item_floor_anim_kind_dispatch(Object *);
extern void item_release_slot_and_free(Object *);

/* manual: typed placed-item setup and original phase dispatch with named placement records. */
void stage_placed_item201_tick(Object *o)
{
    if (stage_area != 2) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->active = 1;
        o->item = 201;
        item_enter_state(o, 2, o->id);
        item_apply_model_and_clear_masks(o, item_definition_anims[o->item * 52]);
        o->flags = 31;
        o->pos.x = stage_item201_placements[o->kind].pos.x;
        o->pos.y = stage_item201_placements[o->kind].pos.y;
        o->pos.z = stage_item201_placements[o->kind].pos.z;
        o->angle_y = stage_item201_placements[o->kind].heading;
        o->health = 0.0f;
        o->timer = 0;
        item_animation_flags_clear(o);
        o->slot = -1;
        o->state++;
    case 1:
        switch (o->phase) {
        case 0:
            item_dispatch_ballistic_drop(o);
            break;
        case 1:
            item_poll_drop_update_gate(o);
            break;
        case 2:
            item_dispatch_ground_motion(o);
            break;
        case 3:
            item_finish_ground_contact(o);
            break;
        case 4:
            item_attach_to_player_slot(o);
            break;
        case 5:
            item_held_variant_dispatch(o);
            break;
        case 6:
            item_recoil_arc_dispatch(o);
            break;
        case 7:
            item_floor_anim_kind_dispatch(o);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            item_release_slot_and_free(o);
            break;
        }
    }
}
