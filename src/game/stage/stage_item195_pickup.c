/* @unit 0c0e0170-0c0e03ec @fill 00:EE -extra=a=400 */
#include "ps2_item.h"
#include "ps2_math.h"
#include "ps2_render.h"
/* Stage-1 item-195 pickup: spawned at a position, it runs the item's action handler until the stage ends;
   actions 9 and 10 explode it in place and hand it back to the item system. */
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    signed char secondary_enabled, secondary_kind;
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[34];
    signed char flag294;
    char pad295[3];
    short hold[3];
    char pad130[48];
    float mass;
    char pad356[696];
    struct {
        unsigned char item;
        signed char phase;
        char pad1054[2];
        short count;
        char pad1058;
        signed char mode;
        unsigned char kind;
    } profile;
};

extern signed char stage_area;
extern int common_model_bank;
typedef struct {
    signed char category;
    char pad1[51];
} ItemCategory;
extern ItemCategory item_definition_anims[];
extern ItemLifeColumn item_definition_values[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void effects_spawn_configured_burst(Vec3 *, int, int, int);
extern void item_enter_state(Obj *, int, int);
extern int item_apply_model_and_clear_masks(Obj *, int);
extern void item_release_slot_and_free(Obj *);
extern void item_animation_flags_clear(Obj *), item_reveal_blink_tick(Obj *),
    item_dispatch_ground_motion(Obj *), item_attach_to_player_slot(Obj *),
    item_held_variant_dispatch(Obj *), item_recoil_arc_dispatch(Obj *),
    item_floor_anim_kind_dispatch(Obj *), item_floor_kind_dispatch(Obj *);
extern void item_hidden_placement_tick(Obj *, Vec3 *, int);
void stage_item195_pickup_tick(Obj *e);

void stage_item195_burst(Obj *e)
{
    effects_spawn_configured_burst(&e->position, 13, -1, 1);
    item_enter_state(e, 11, e->id);
    item_apply_model_and_clear_masks(e, item_definition_anims[e->profile.item].category);
    e->hold[0] = e->hold[2] = 0;
    e->hold[1] = 0;
    e->flags = 15;
    e->enabled = 0;
}

void stage_item195_pickup_tick(Obj *e)
{
    if (stage_area != 1) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->enabled = 1;
        e->profile.item = 195;
        e->profile.kind = 12;
        item_enter_state(e, 0, e->id);
        item_apply_model_and_clear_masks(e, item_definition_anims[e->profile.item].category);
        e->profile.count = (short)(e->mass = (float)item_definition_values[e->profile.item].life);
        item_animation_flags_clear(e);
        e->profile.mode = -1;
        e->rotation.x = e->rotation.y = e->rotation.z = 0;
        e->timer = 2;
        e->secondary_enabled = 1;
        e->secondary_kind = 4;
        e->phase++;
        /* fall through */
    case 1:
        switch (e->profile.phase) {
        case 0:
            item_reveal_blink_tick(e);
            break;
        case 1:
            item_hidden_placement_tick(e, &e->position, e->rotation.y);
            break;
        case 2:
            item_dispatch_ground_motion(e);
            break;
        case 4:
            item_attach_to_player_slot(e);
            break;
        case 5:
            item_held_variant_dispatch(e);
            break;
        case 6:
            item_recoil_arc_dispatch(e);
            break;
        case 7:
            item_floor_anim_kind_dispatch(e);
            break;
        case 8:
            item_floor_kind_dispatch(e);
            break;
        case 9:
        case 10:
            stage_item195_burst(e);
            break;
        case 3:
        case 11:
            item_release_slot_and_free(e);
            break;
        }
        break;
    }
}

void stage_item195_pickup_spawn(Vec3 *position)
{
    Obj *e;
    if ((e = object_create_with_initializer(
             9, 0, model_bank_get_part_count(53, common_model_bank))) != 0) {
        model_bank_bind_object_parts(e, 53, common_model_bank);
        e->flags = 15;
        e->kind = 33;
        e->head.callback = stage_item195_pickup_tick;
        e->variant = 0;
        e->id = -1;
        e->position = *position;
    }
}
