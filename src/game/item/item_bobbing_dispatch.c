/* @unit 0c149d70-0c149fc4 @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_math.h"
#include "ps2_render.h"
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
    char pad295[57];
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

extern void item_enter_state(Obj *, int, int);
extern float math_sin_angle16(int);
extern int item_apply_model_and_clear_masks(Obj *, int);
extern void item_animation_flags_clear(Obj *), item_reveal_blink_tick(Obj *),
    item_dispatch_ground_motion(Obj *), item_attach_to_player_slot(Obj *),
    item_held_variant_dispatch(Obj *), item_recoil_arc_dispatch(Obj *),
    item_floor_anim_kind_dispatch(Obj *), item_floor_kind_dispatch(Obj *);
extern ItemInfo item_definition_anims[];
extern ItemLifeColumn item_definition_values[];
extern Obj *object_create_with_initializer(int, int, int);
extern int effect_model_bank;
extern int model_bank_bind_single_part(Model *, int, int, int);
void item_bobbing_enter_state_two(Obj *e)
{
    item_enter_state(e, 2, e->id);
}
void item_bobbing_update_model(Obj *e)
{
    e->models[0]->position.y = 30.0f + math_sin_angle16((unsigned int)(int)e->index << 9) * 20.0f;
    e->models[0]->rotation.y += 1092;
}


void item_bobbing_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->enabled = 1;
        e->profile.item = 195;
        e->profile.kind = 13;
        item_enter_state(e, 0, e->id);
        item_apply_model_and_clear_masks(e, item_definition_anims[e->profile.item].kind);
        e->profile.count = (short)(e->mass = (float)item_definition_values[e->profile.item].life);
        item_animation_flags_clear(e);
        e->profile.mode = -1;
        e->rotation.x = (e->rotation.y = (e->rotation.z = 0));
        e->timer = 2;
        e->flag294 = 0;
        e->secondary_enabled = 1;
        e->secondary_kind = 4;
        e->phase++;
    case 1:
        e->index++;
        e->models[0]->position.y = 0.0f;
        switch (e->profile.phase) {
        case 0:
        case 1:
            item_reveal_blink_tick(e);
            break;
        case 2:
            item_dispatch_ground_motion(e);
            item_bobbing_update_model(e);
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
        case 3:
        case 9:
        case 10:
        case 11:
            item_bobbing_enter_state_two(e);
            break;
        }
        break;
    }
}

void *item_bobbing_create(Vec3 *position)
{
    Obj *e;
    if ((e = object_create_with_initializer(9, 0, 1)) != 0) {
        model_bank_bind_single_part(e->models[0], 7, 14, effect_model_bank);
        e->flags = 15;
        e->kind = 33;
        e->head.callback = item_bobbing_tick;
        e->variant = 0;
        e->id = -1;
        e->position = *position;
        return e;
    }
    return 0;
}
