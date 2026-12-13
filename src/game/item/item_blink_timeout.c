/* @unit 0c0ce89c-0c0ced40 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_camera.h"
typedef ModelPart Part;
typedef struct Item Item;
struct Item {
    signed char active, owner, kind, variant;
    char pad4[17];
    signed char state;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad100[0xa8 - 100];
    signed char visible;
    char pada9[0xc4 - 0xa9];
    Part *parts[2];
    char padcc[0x168 - 0xcc];
    float rest_height;
    char pad16c[0x41c - 0x16c];
    unsigned char type;
    signed char mode;
    char pad41e[5];
    signed char link;
    signed char b424;
    char pad425;
    short life;
};
typedef struct {
    signed char state;
    char pad[51];
} ItemAttr;
extern ItemAttr item_definition_anims[];
extern CameraSlot camera_slots[];
extern unsigned int game_frame_counter;
extern int aux_model_bank;
extern int item_apply_model_and_clear_masks(Item *, int);
extern int item_surface_contact_kind(Item *);
extern void item_enter_state(void *, signed char, signed char);
extern void item_dispatch_ground_motion(Item *);
extern int item_check_floor_drop(Item *);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void player_sfx_play(int, int);
extern void stage_slot_release_and_rotate_kind(Item *, int);

void item_lifetime_tick(Item *e)
{
    if (e->type == 54) {
        item_dispatch_ground_motion(e);
        return;
    }
    if (--e->life <= 0) {
        item_enter_state(e, 11, e->owner);
        return;
    }
    if (e->life < 120)
        e->visible = game_frame_counter & 1;
    if (item_check_floor_drop(e))
        return;
}

void item_transform_tick(Item *e)
{
    switch (e->state) {
    case 0:
        item_apply_model_and_clear_masks(e, item_definition_anims[e->type].state);
        e->timer = 30;
        e->state++;
        break;
    case 1:
        e->heading = camera_slots[0].angle;
        e->parts[0]->rotation.y = 0;
        if ((unsigned int)(game_frame_counter & 7) > 4)
            e->parts[0]->rotation.z = 1820;
        else
            e->parts[0]->rotation.z = -1820;
        if (--e->timer <= 0) {
            model_bank_bind_single_part(e->parts[0], 1, 53, aux_model_bank);
            e->scale.y = 0.1f;
            e->position.y = e->rest_height;
            e->type = 200;
            e->b424 = 5;
            e->life = 1800;
            item_apply_model_and_clear_masks(e, item_definition_anims[e->type].state);
            player_sfx_play(e->owner, 113);
            if (e->link != -1)
                stage_slot_release_and_rotate_kind(e, e->link);
            e->link = -1;
            e->state++;
        }
        break;
    case 2:
        e->scale.y += 0.1f;
        if (!(e->scale.y < 1.0f)) {
            e->scale.y = 1.0f;
            item_enter_state(e, 2, e->owner);
        }
        break;
    }
}

void item_transform_drop_tick(Item *e)
{
    int hit;
    switch (e->state) {
    case 0:
        e->velocity.y = 0.0f;
        e->acceleration.y = -2.0f;
        e->state++;
        item_apply_model_and_clear_masks(e, item_definition_anims[e->type].state);
    case 1:
        if ((hit = item_surface_contact_kind(e)) != 0) {
            if (hit == 2) {
                item_enter_state(e, 3, e->owner);
                return;
            }
            e->life = 1199;
            item_enter_state(e, 2, e->owner);
            return;
        }
        e->position.y += e->velocity.y;
        e->velocity.y += e->acceleration.y;
        break;
    }
}
typedef Ang3s Angles;
typedef struct {
    signed char tag, player;
    char gap2[19];
    signed char state;
    char gap16[6];
    short timer;
    char gap1e[138];
    signed char visible;
    char gapa9[3];
    short flags;
    char gapae[124];
    Angles angles;
    char gap130[748];
    unsigned char kind;
} FlashObject;
extern void item_recoil_arc_dispatch(void *);
void item_blink_timeout_tick(register FlashObject *p)
{
    if (p->kind == 54) {
        item_recoil_arc_dispatch(p);
        return;
    }
    switch (p->state) {
    case 0: {
        Angles *angles;
        p->flags = 0;
        p->timer = 60;
        angles = &p->angles;
        angles->z = 0;
        angles->x = 0;
        p->state++;
    }
    case 1:
        p->visible = (p->timer & 4) >> 2;
        if ((--p->timer) <= 0)
            item_enter_state(p, 11, p->player);
    }
}

typedef struct {
    int position[3];
} Pos;
typedef struct {
    char pad0;
    signed char model;
    char pad2[16];
    signed char animation;
    char pad13[7];
    short frames;
    char rest[24];
} ItemDef;
typedef struct {
    char pad0[4];
    void (*callback)(void *);
    char pad8[19];
    signed char owner;
    char pad1c[12];
    Pos position;
    char pad34[0xa9 - 0x34];
    signed char priority;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Part *parts[1];
    char padc8[0x41c - 0xc8];
    unsigned char kind;
    signed char mode;
    char pad41e[2];
    short frames;
    char pad422[2];
    signed char option;
} NewItem;
extern ItemDef item_definitions[];
extern int model_bank_get_part_count(int, int);
extern void *object_create_with_initializer(int, int, int);
extern void item_apply_type_scale(void *);
extern void item_animation_flags_clear(void *);
extern void item_assign_slot(void *, int);
extern void item_reset_parts_visibility(void *);
extern void item_dispatch_ballistic_drop(void *);
extern void item_poll_drop_update_gate(void *);
extern void item_finish_ground_contact(void *);
extern void item_attach_to_player_slot(void *);
extern void item_held_variant_dispatch(void *);
extern void item_floor_anim_kind_dispatch(void *);
extern void item_floor_kind_dispatch(void *);
extern void item_release_slot_and_free(void *);

void item_mode_state_dispatch(Item *e)
{
    switch (e->mode) {
    case 0:
        item_dispatch_ballistic_drop(e);
        break;
    case 1:
        item_poll_drop_update_gate(e);
        break;
    case 2:
        item_lifetime_tick(e);
        break;
    case 3:
        item_finish_ground_contact(e);
        break;
    case 4:
        item_attach_to_player_slot(e);
        break;
    case 5:
        item_held_variant_dispatch(e);
        break;
    case 6:
        item_blink_timeout_tick((FlashObject *)e);
        break;
    case 7:
        item_floor_anim_kind_dispatch(e);
        break;
    case 8:
        item_floor_kind_dispatch(e);
        break;
    case 9:
        item_transform_tick(e);
        break;
    case 10:
        item_transform_drop_tick(e);
        break;
    case 11:
        item_release_slot_and_free(e);
        break;
    }
}

void *item_spawn_from_definition(int kind, int option, int owner, Pos *position, int animation)
{
    NewItem *e;
    signed char model = item_definitions[kind].model;
    int index = model_bank_get_part_count(model, aux_model_bank);
    if (index < 0)
        return 0;
    if ((e = object_create_with_initializer(9, 0, index)) != 0) {
        model_bank_bind_single_part(e->parts[0], 0, model, aux_model_bank);
        e->callback = (void (*)(void *))item_mode_state_dispatch;
        e->flags = 31;
        e->priority = 64;
        item_apply_type_scale(e);
        e->mode = 0;
        e->kind = kind;
        e->option = option;
        e->owner = owner;
        item_apply_model_and_clear_masks((Item *)e, item_definitions[e->kind].animation);
        e->frames = item_definitions[kind].frames;
        item_animation_flags_clear(e);
        e->position = *position;
        item_assign_slot(e, animation);
        item_reset_parts_visibility(e);
        return e;
    }
    return 0;
}
