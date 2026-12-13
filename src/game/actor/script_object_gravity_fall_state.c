/* @unit 0c0ce60c-0c0ce89c @fill EE -extra=a=400 */
#include "ps2_math.h"
#include "ps2_item.h"
/* Script object: the falling state handler, the state dispatcher and the spawner. */
typedef unsigned char u8;
typedef signed char s8;

extern s8 item_definition_anims[];
extern int item_check_floor_threshold(void *);
extern int item_surface_contact_kind(void *);
extern int item_apply_model_and_clear_masks(void *, int);
extern void item_enter_state(void *, int, int);
extern void effect_spawn_radial_wave_launcher(void *);
extern void player_sfx_play(int, int);

/* Falling object: advances through animation, acceleration and cleanup. */
typedef struct Obj {
    char p0;
    s8 f1;
    char p2[2];
    void (*update)(struct Obj *);
    char p8[21 - 8];
    s8 f21;
    char p22[27 - 22];
    s8 f27;
    char p28[40 - 28];
    Vec3 pos;
    char p52[80 - 52];
    float f80;
    char p84[8];
    float f92;
    char p96[0xa9 - 96];
    s8 layer;
    char paa[2];
    short kind;
    char pae[0x41c - 0xae];
    u8 f41c;
    s8 step;
    char p41e[2];
    short life;
    char p422[2];
    s8 f424;
} Obj;

extern ItemInfo item_definitions[];
extern int aux_model_bank;
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void item_apply_type_scale(Obj *);
extern void item_animation_flags_clear(Obj *);
extern void item_assign_slot(Obj *, int);
extern void item_reset_parts_visibility(Obj *);
extern void item_dispatch_ballistic_drop(Obj *);
extern void item_poll_drop_update_gate(Obj *);
extern void item_dispatch_ground_motion(Obj *);
extern void item_finish_ground_contact(Obj *);
extern void item_attach_to_player_slot(Obj *);
extern void item_held_variant_dispatch(Obj *);
extern void item_recoil_arc_dispatch(Obj *);
extern void item_floor_anim_kind_dispatch(Obj *);
extern void item_floor_kind_dispatch(Obj *);
extern void item_release_slot_and_free(Obj *);

void script_object_gravity_fall_update(Obj *object)
{
    int result;
    if (item_check_floor_threshold(object) != 0)
        return;
    switch (object->f21) {
    case 0:
        item_apply_model_and_clear_masks(object, item_definition_anims[object->f41c * 52]);
        object->f80 = 0.0f;
        object->f92 = -2.0f;
        object->f21++;
        break;
    case 1:
        if ((result = item_surface_contact_kind(object)) != 0) {
            if (result == 2) {
                item_enter_state(object, 3, object->f1);
                return;
            }
            object->f21++;
            return;
        }
        object->pos.y += object->f80;
        object->f80 += object->f92;
        break;
    case 2:
        effect_spawn_radial_wave_launcher(object);
        player_sfx_play(object->f1, 96);
        item_enter_state(object, 11, object->f1);
        break;
    }
}

void script_object_state_dispatch(Obj *object)
{
    switch (object->step) {
    case 0:
        item_dispatch_ballistic_drop(object);
        break;
    case 1:
        item_poll_drop_update_gate(object);
        break;
    case 2:
        item_dispatch_ground_motion(object);
        break;
    case 3:
        item_finish_ground_contact(object);
        break;
    case 4:
        item_attach_to_player_slot(object);
        break;
    case 5:
        item_held_variant_dispatch(object);
        break;
    case 6:
        item_recoil_arc_dispatch(object);
        break;
    case 7:
        item_floor_anim_kind_dispatch(object);
        break;
    case 8:
        item_floor_kind_dispatch(object);
        break;
    case 9:
    case 10:
        script_object_gravity_fall_update(object);
        break;
    case 11:
        item_release_slot_and_free(object);
        break;
    }
}

Obj *script_object_spawn(int kind, int variant, int flags, Vec3 *pos, int owner)
{
    int n;
    Obj *object;
    signed char models;

    models = item_definitions[kind].model;
    n = model_bank_get_part_count(models, aux_model_bank);
    if (n < 0)
        return 0;
    {
        if ((object = object_create_with_initializer(9, 0, n)) != 0) {
            model_bank_bind_object_parts(object, models, aux_model_bank);
            object->update = script_object_state_dispatch;
            object->kind = 31;
            object->layer = 64;
            item_apply_type_scale(object);
            object->step = 0;
            object->f41c = kind;
            object->f424 = variant;
            object->f27 = flags;
            item_apply_model_and_clear_masks(object, item_definitions[object->f41c].anim);
            object->life = item_definitions[kind].life;
            item_animation_flags_clear(object);
            object->pos = *pos;
            item_assign_slot(object, owner);
            item_reset_parts_visibility(object);
            return object;
        }
    }
    return 0;
}
