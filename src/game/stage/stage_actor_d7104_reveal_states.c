/* @unit 0c0d6fcc-0c0d7488 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_item.h"
/* Stage actor 0c0d7104: reveal/hidden-placement callbacks, its dispatcher and the two item resets it calls. */
typedef Ang3s Angles;
typedef Vec3i Vec;
typedef struct Item {
    char pad0;
    signed char player;
    signed char variant;
    char pad3[17];
    signed char state, phase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec position;
    int pitch, heading, spin;
    float scale_x, scale_y, scale_z;
    char pad4c[88];
    void *parent;
    signed char visible;
    char pada9[3];
    short flags;
    char padae[0xc4 - 0xae];
    signed char *parts[2];
    char padcc[0x126 - 0xcc];
    signed char flag126;
    char pad127[3];
    Angles angles;
    char pad130[0x160 - 0x130];
    float mass;
    char pad164[0x41c - 0x164];
    unsigned char kind;
    signed char mode;
    char pad41e[2];
    short count;
    signed char b422, b423, b424;
} Item;
extern ItemAttr item_definition_anims[];
extern ItemLifeColumn item_definition_values[];
extern Vec stage_actor_d7104_positions[];
extern int stage_actor_d7104_headings[];
extern signed char stage_area;
extern void object_destroy_and_unlink(Item *);
extern void audio_send_indexed_command_pair(int, int);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_enter_state(Item *, signed char, signed char);
extern void item_dispatch_ground_motion(Item *);
extern void item_finish_ground_contact(Item *);
extern void item_attach_to_player_slot(Item *);
extern void item_held_variant_dispatch(Item *);
extern void item_recoil_arc_dispatch(Item *);
extern void item_floor_anim_kind_dispatch(Item *);
extern void item_floor_kind_dispatch(Item *);
extern void stage_spawn_twin_shards(Item *, int);
void stage_item_reset_with_sound(Item *e);
void stage_item_reset_without_sound(Item *e);

void stage_actor_d7104_reveal_blink(Item *p)
{
    Angles *a;
    switch (p->phase) {
    case 0:
        a = &p->angles;
        a->x = a->z = a->y = 0;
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

void stage_actor_d7104_hidden_placement(Item *p, Vec *position, int heading)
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
        a->y = 0;
        a->z = 0;
        a->x = 0;
    case 1:
        if (--p->timer <= 0) {
            item_enter_state(p, 0, p->player);
            p->visible = 0;
            a = &p->angles;
            a->y = 0;
            a->z = 0;
            a->x = 0;
            p->timer = 60;
        }
    }
}

void stage_actor_d7104_state_dispatch(Item *p)
{
    Angles *a;
    switch (p->state) {
    case 0:
        switch (p->phase) {
        case 0:
            p->kind = 195;
            p->b424 = 4;
            p->mass = (float)item_definition_values[p->kind].life;
            p->count = p->mass;
            p->b422 = 0;
            p->b423 = -1;
            p->flag126 = 0;
            item_enter_state(p, 0, p->player);
            item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].animation);
            a = &p->angles;
            a->z = a->y = a->x = 0;
            p->position = stage_actor_d7104_positions[p->variant];
            p->heading = (int)((float)stage_actor_d7104_headings[p->variant] * 65536.0f / 360.0f);
            p->angles.z = 0;
            p->visible = 0;
            if (p->variant >= 11 && p->variant <= 16)
                p->timer = 1800;
            else
                p->timer = 1;
            p->phase++;
        case 1:
            if (--p->timer == 0) {
                p->angles.z = -1;
                p->visible = 1;
                p->state++;
                p->phase = 0;
            }
            break;
        }
        break;
    case 1:
        switch (p->mode) {
        case 0:
            stage_actor_d7104_reveal_blink(p);
            break;
        case 1:
            stage_actor_d7104_hidden_placement(
                p, &stage_actor_d7104_positions[p->variant],
                (int)((float)stage_actor_d7104_headings[p->variant] * 65536.0f / 360.0f));
            break;
        case 2:
            item_dispatch_ground_motion(p);
            *p->parts[0] = 1;
            *p->parts[1] = 1;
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
            stage_item_reset_with_sound(p);
            break;
        case 11:
            stage_item_reset_without_sound(p);
            break;
        }
        if (stage_area == 2)
            p->state++;
        break;
    default:
        object_destroy_and_unlink(p);
    }
}

void stage_item_reset_with_sound(Item *e)
{
    Angles *r;
    stage_spawn_twin_shards(e, 26);
    audio_send_indexed_command_pair(48, 0);
    item_enter_state(e, 1, e->player);
    item_apply_model_and_clear_masks(e, item_definition_anims[e->kind].animation);
    r = &e->angles;
    r->y = 0;
    r->z = 0;
    r->x = 0;
    e->flags = 15;
    e->visible = 0;
    if (stage_area > 0 && e->variant >= 0 && e->variant <= 10)
        e->state++;
}
void stage_item_reset_without_sound(Item *e)
{
    Angles *r;
    item_enter_state(e, 1, e->player);
    item_apply_model_and_clear_masks(e, item_definition_anims[e->kind].animation);
    r = &e->angles;
    r->y = 0;
    r->z = 0;
    r->x = 0;
    e->flags = 15;
    e->visible = 0;
    if (stage_area > 0 && e->variant >= 0 && e->variant <= 10)
        e->state++;
}
