/* @unit 0c0a80b8-0c0a82f8 @fill 00 */
#include "ps2_render.h"
typedef struct {
    signed char pad, kind;
} Object;
void actor_set_animation_pair(Object *, int, int, int, int, int, int);

void actor_set_kind_anim_pair_zero(Object *a4)
{
    actor_set_animation_pair(a4, a4->kind, 0x1, 0x0, (a4->kind), 0x1, 0x0);
}

void actor_set_kind_anim_pair_one(Object *a4)
{
    actor_set_animation_pair(a4, a4->kind, 0x1, 0x1, (a4->kind), 0x1, 0x1);
}

void actor_set_kind_anim_pair_two(Object *a4)
{
    actor_set_animation_pair(a4, a4->kind, 0x1, 0x2, (a4->kind), 0x1, 0x2);
}

void actor_set_kind_anim_pair_three(Object *a4)
{
    actor_set_animation_pair(a4, a4->kind, 0x1, 0x3, (a4->kind), 0x1, 0x3);
}

void actor_set_kind_anim_pair_four(Object *a4)
{
    actor_set_animation_pair(a4, a4->kind, 0x1, 0x4, (a4->kind), 0x1, 0x4);
}

typedef ModelBlend Model;

typedef struct {
    signed char prefix[2];
    char pad02[78];
    float hop_x;
    char pad54[8];
    float hop_y;
    char pad60[0x118 - 0x60];
    Model *models[2];
    char pad120[0x3732 - 0x120];
    signed char move, kind;
} Fighter;

extern void player_model_display_init(Fighter *);
extern void actor_hop_anim_start(Fighter *);
extern void actor_hop_kind_anim_start(Fighter *);
extern void actor_hop_turn_begin(Fighter *);
extern void actor_hop_launch_begin(Fighter *);
extern void actor_hop_generic_anim_start(Fighter *);
extern void actor_rear_launch_anim_start(Fighter *);
extern void actor_kind_leap_anim_start(Fighter *);
extern void actor_begin_flagged_animation(Fighter *);
extern void actor_item_grab_or_turn_begin(Fighter *);
extern void actor_face_target_anim28_begin(Fighter *);
extern void (*actor_hop_entry_handlers[])(Fighter *);
extern int anim_channels_update_playback(Fighter *);
extern void actor_return_to_neutral(Fighter *);
extern void anim_apply_root_motion_delta(Fighter *);

void actor_hop_dispatch_entry(Fighter *p)
{
    player_model_display_init(p);
    switch (p->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_hop_entry_handlers[p->kind](p);
        break;
    case 2:
        actor_hop_anim_start(p);
        p->hop_x = 10.0f;
        p->hop_y = -0.8f;
        break;
    case 3:
        actor_hop_kind_anim_start(p);
        break;
    case 4:
        actor_hop_turn_begin(p);
        break;
    case 5:
        actor_hop_launch_begin(p);
        break;
    case 6:
        actor_set_kind_anim_pair_four((Object *)p);
        break;
    case 7:
        actor_hop_generic_anim_start(p);
        break;
    case 8:
        actor_rear_launch_anim_start(p);
        break;
    case 9:
        actor_kind_leap_anim_start(p);
        break;
    case 12:
        actor_begin_flagged_animation(p);
        break;
    case 13:
        actor_item_grab_or_turn_begin(p);
        break;
    case 14:
        actor_face_target_anim28_begin(p);
        break;
    }
    {
        Model **parts = p->models;
        Model *a = parts[1];
        register Model *b = parts[0];
        if (0U)
            parts[0] = b;
        a->blenda0 = 1.0f;
        a->blend9c = 1.0f;
        b->blenda0 = 1.0f;
        b->blend9c = 1.0f;
    }
    {
        register Model **parts = p->models;
        Model *b = parts[0];
        Model *a = parts[1];
        a->blend98 = 1.0f;
        b->blend98 = 1.0f;
        a->blend94 = 1.0f;
        b->blend94 = 1.0f;
        if (0U)
            parts[0] = b;
    }
}

void actor_hop_advance_channels(Fighter *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}
