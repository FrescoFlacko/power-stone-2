/* @unit 0c08cc74-0c08d170 @fill 00 -extra=a=400 */
#include "ps2_actor.h"
#include "ps2_math.h"
#include "ps2_render.h"
extern void actor_set_animation_pair(GamePlayer *, int, int, int, int, int, int);
extern int actor_buttons_match_mask(GamePlayer *, int);
extern void actor_apply_uniform_model_scale(GamePlayer *, float);

void actor_action26_step_check(GamePlayer *p)
{
    if (p->action == 26 && (p->mode_value == 1 || p->mode_value == 4) && p->subphase == 2) {
        p->b3759 = 2;
        if (actor_buttons_match_mask(p, 512))
            p->timer++;
    }
}

void actor_anim_group1_0(GamePlayer *p)
{
    actor_set_animation_pair(p, p->player, 1, 0, p->player, 1, 0);
}

void actor_anim_group1_1(GamePlayer *p)
{
    actor_set_animation_pair(p, p->player, 1, 1, p->player, 1, 1);
}

void actor_anim_group1_2(GamePlayer *p)
{
    actor_set_animation_pair(p, p->player, 1, 2, p->player, 1, 2);
}

void actor_anim_group1_3(GamePlayer *p)
{
    actor_set_animation_pair(p, p->player, 1, 3, p->player, 1, 3);
}

void actor_anim_group1_6(GamePlayer *p)
{
    actor_set_animation_pair(p, p->player, 1, 6, p->player, 1, 6);
}

void actor_anim_group1_21_speed(GamePlayer *p)
{
    actor_set_animation_pair(p, p->player, 1, 21, p->player, 1, 21);
    actor_apply_uniform_model_scale(p, 1.23f);
}

typedef ModelBlend Model;

typedef struct {
    char pad0;
    signed char slot;
    char pad02[0x26];
    Vec3 position;
    char pad34[0x18];
    Vec3 velocity, acceleration;
    char pad64[0xb4];
    Model *model;
    char pad11c[0x4c];
    float floor_height;
} RecoveryActor;

typedef struct {
    RecoveryActor *primary;
    char pad04[0x3934];
} PlayerSlot;

extern PlayerSlot player_table_node18[];
extern int actor_landing_check(RecoveryActor *, int, int);
extern void actor_set_action(RecoveryActor *, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern unsigned char anim_channels_update_playback(RecoveryActor *);
extern void actor_return_to_neutral(RecoveryActor *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void smoke_puff_spawn_colored_single(int, Vec3 *);
extern void actor_integrate_fall_height(RecoveryActor *);
extern void anim_apply_root_motion_delta(RecoveryActor *);

void actor_hop_recovery_motion(RecoveryActor *actor)
{
    if (!(actor->velocity.y > 0.0f)) {
        if (actor_landing_check(actor, 0, 0)) {
            actor_set_action(actor, 6, 0);
            return;
        }
    }
    vector3_add_in_place(&actor->position, &actor->velocity);
    vector3_add_in_place(&actor->velocity, &actor->acceleration);
    if (anim_channels_update_playback(actor))
        actor_return_to_neutral(actor);
}

void actor_hop_recovery_trail(RecoveryActor *actor)
{
    int result;
    Vec3 position;
    if ((result = actor_landing_check(actor, 0, 0)) != 0 && result != 1) {
        actor_set_action(actor, 6, 0);
        return;
    }
    matrix_extract_origin_thunk(&player_table_node18[actor->slot].primary->position, &position);
    position.y = actor->floor_height;
    switch ((int)actor->model->frame) {
    default:
        break;
    case 7:
        smoke_puff_spawn_colored_single(actor->slot, &position);
        break;
    case 8:
        position.y += 10.0f;
        smoke_puff_spawn_colored_single(actor->slot, &position);
        break;
    case 9:
        position.y += 20.0f;
        smoke_puff_spawn_colored_single(actor->slot, &position);
        break;
    case 10:
        position.y += 60.0f;
        smoke_puff_spawn_colored_single(actor->slot, &position);
        break;
    }

    if (anim_channels_update_playback(actor)) {
        actor_return_to_neutral(actor);
        return;
    }
    actor_integrate_fall_height(actor);
    anim_apply_root_motion_delta(actor);
}
typedef struct CanonModel CanonModel;
typedef struct CanonActor {
    unsigned char _l3p0[0x118];
    CanonModel *models[2]; /* +0x118 */
    unsigned char _l3p1[0x3612];
    signed char move; /* +0x3732 */
    signed char kind_3733; /* +0x3733 */
} CanonActor;
struct CanonModel {
    unsigned char _l3p0[0x90];
    Vec3 velocity; /* +0x90 */
    Vec3 acc; /* +0x9C */
};
extern void actor_hop_kind_anim_start(CanonActor *);
extern void actor_hop_turn_begin(CanonActor *);
extern void actor_hop_launch_begin(CanonActor *);
extern void actor_hop_generic_anim_start(CanonActor *);
extern void actor_rear_launch_anim_start(CanonActor *);
extern void actor_kind_leap_anim_start(CanonActor *);
extern void actor_hop_leap_windup_begin(CanonActor *);
extern void actor_item_grab_or_turn_begin(CanonActor *);
extern void actor_face_target_anim28_begin(CanonActor *);
extern void (*const actor_hop_anim_group1_handlers[])(CanonActor *);
void actor_dispatch_hop_animation(CanonActor *p)
{
    switch (p->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_hop_anim_group1_handlers[p->kind_3733](p);
        break;
    case 2:
        actor_anim_group1_21_speed((GamePlayer *)p);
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
        actor_anim_group1_6((GamePlayer *)p);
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
        actor_hop_leap_windup_begin(p);
        break;
    case 13:
        actor_item_grab_or_turn_begin(p);
        break;
    case 14:
        actor_face_target_anim28_begin(p);
        break;
    }
    p->models[0]->acc.x = p->models[0]->acc.y = p->models[1]->acc.x = p->models[1]->acc.y = 1.0f;
    p->models[0]->velocity.y = p->models[1]->velocity.y = p->models[0]->velocity.z =
        p->models[1]->velocity.z = 1.0f;
}

extern void actor_hop_flight_tick(CanonActor *);
extern void actor_hop_settle_tick(CanonActor *);
extern void actor_hop_state_tick(CanonActor *);
extern void actor_drop_approach_dispatch(CanonActor *);
extern void actor_hop_slide_state_dispatch(CanonActor *);
extern void actor_rear_launch_dispatch(CanonActor *);
extern void actor_air_combo_dispatch(CanonActor *);
extern void actor_hop_leap_dispatch(CanonActor *);
extern void actor_turn_or_grab_dispatch(CanonActor *);
extern void actor_pitched_launch_dispatch(CanonActor *);
extern int actor_snap_floor_height_ahead(CanonActor *);

void actor_dispatch_hop_update(CanonActor *p)
{
    switch (p->move) {
    case 0:
    default:
        if (anim_channels_update_playback((RecoveryActor *)p)) {
            actor_return_to_neutral((RecoveryActor *)p);
            return;
        }
        anim_apply_root_motion_delta((RecoveryActor *)p);
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height((RecoveryActor *)p);
        return;
        break;
    case 2:
        actor_hop_flight_tick(p);
        return;
        break;
    case 3:
        actor_hop_settle_tick(p);
        return;
        break;
    case 4:
        actor_hop_state_tick(p);
        return;
        break;
    case 5:
        actor_drop_approach_dispatch(p);
        return;
        break;
    case 6:
        actor_hop_recovery_trail((RecoveryActor *)p);
        return;
        break;
    case 7:
        actor_hop_slide_state_dispatch(p);
        return;
        break;
    case 8:
        actor_rear_launch_dispatch(p);
        return;
        break;
    case 9:
        actor_air_combo_dispatch(p);
        return;
        break;
    case 12:
        actor_hop_leap_dispatch(p);
        return;
        break;
    case 13:
        actor_turn_or_grab_dispatch(p);
        return;
        break;
    case 14:
        actor_pitched_launch_dispatch(p);
        return;
    }
}
