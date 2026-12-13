/* @unit 0c0bac3c-0c0baec4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
int actor_predicate_always_true(void *, const void *);
void actor_set_animation_pair(int, int, int, int, int, int, int);
void actor_return_to_neutral(void *);
void actor_place_attached_in_front(int, int, float);
#define B(a) (*(unsigned char *)(a))
#define C(a) (*(signed char *)(a))
#define H(a) (*(unsigned short *)(a))
#define W(a) (*(int *)(a))
#define F(a) (*(float *)(a))
typedef Vec3 ReleaseVector;
typedef ModelBlend ReleaseMotion;
typedef struct ReleaseActor {
    signed char tag, player;
    char pad2[19];
    signed char subphase;
    char pad16[6];
    short phase, timer;
    char pad20[12];
    float height;
    char pad30[0x118 - 0x30];
    ReleaseMotion *motion[2];
    char pad120[0x168 - 0x120];
    float ground_height;
    char pad16c[0x445 - 0x16c];
    signed char released, release_x, release_y;
    char pad448[0x3728 - 0x448];
    signed char contact;
    char pad3729[0x374a - 0x3729];
    signed char pending, tracking;
    char pad374c[0x3770 - 0x374c];
    struct ReleaseActor *target;
    char pad3774[0x382e - 0x3774];
    short target_timer, target_state;
} ReleaseActor;
int anim_channels_update_playback(ReleaseActor *);
void anim_apply_root_motion_delta(ReleaseActor *);
void player_voice_play(ReleaseActor *, int);
void matrix_extract_origin_thunk(void *, ReleaseVector *);
void actor_hit_apply_partner_by_index(ReleaseActor *, int);
void actor_hit_launch_partner_by_index(ReleaseActor *, int);

int actor_throw_release_pick_mode(void *actor);
void actor_throw_release_setup(ReleaseActor *actor);
void actor_throw_release_tick(ReleaseActor *actor);
void actor_throw_release_subphase_dispatch(ReleaseActor *actor);
void actor_throw_release_contact_dispatch(ReleaseActor *actor);

extern char actor_throw_release_query_b[];
extern char actor_throw_release_query_a[];
extern char player_table_node12[];

int actor_throw_release_pick_mode(void *actor)
{
    if (actor_predicate_always_true(actor, actor_throw_release_query_b))
        return 1;
    if (actor_predicate_always_true(actor, actor_throw_release_query_a))
        return 0;
    return 99;
}

extern float stage_fall_out_y;

void actor_throw_release_setup(ReleaseActor *actor)
{
    if (!actor->target) {
        actor_return_to_neutral(actor);
        return;
    }
    actor_set_animation_pair((int)actor, actor->player, 5, 2, actor->player, 5, 2);
    actor->motion[0]->blend9c = actor->motion[0]->blenda0 = actor->motion[1]->blend9c =
        actor->motion[1]->blenda0 = 1.0f;
    actor->motion[0]->blend94 = actor->motion[1]->blend94 = actor->motion[0]->blend98 =
        actor->motion[1]->blend98 = 1.0f;
    actor->target->contact = 0;
    {
        float floor = stage_fall_out_y;
        if (actor->ground_height > floor && actor->target->ground_height > floor) {
            float height = actor->ground_height;
            ReleaseActor *target;
            actor->height = (target = actor->target)->ground_height > height
                                ? height + -1.0f
                                : target->ground_height + -1.0f;
        }
    }
    actor->target->release_x = 1;
    actor->target->release_y = 1;
    {
        float dist = 150.0f;
        actor_place_attached_in_front((int)actor, 0, dist);
    }
    actor->phase = 0;
    actor->timer = 14;
    actor->target->target_timer = 0;
    actor->target->pending = 1;
    ++actor->subphase;
}

void actor_throw_release_tick(ReleaseActor *actor)
{
    ReleaseVector position;
    if (actor->phase) {
        if ((unsigned char)anim_channels_update_playback(actor) == 0) {
            anim_apply_root_motion_delta(actor);
            return;
        }
        {
            actor_return_to_neutral(actor);
            return;
        }
    }
    if (!actor->target) {
        actor_return_to_neutral(actor);
        return;
    }
    actor->target->target_state = 0;
    actor->target->tracking = 1;
    if ((unsigned char)anim_channels_update_playback(actor)) {
        actor_return_to_neutral(actor);
        return;
    }
    anim_apply_root_motion_delta(actor);
    if (--actor->timer == 0)
        actor->target->released = 1;
    if ((int)actor->motion[0]->frame == 42) {
        player_voice_play(actor, 2);
        matrix_extract_origin_thunk(
            (void *)(*(int *)(player_table_node12 + actor->player * 0x3938) + 0x28), &position);
        actor->phase = 1;
        actor_hit_apply_partner_by_index(actor, 50);
        actor_hit_launch_partner_by_index(actor, 50);
    }
}

void actor_throw_release_subphase_dispatch(ReleaseActor *actor)
{
    switch (actor->subphase) {
    case 0:
        actor_throw_release_setup(actor);
        break;
    case 1:
        actor_throw_release_tick(actor);
        break;
    }
    actor->target = 0;
}

void actor_throw_release_contact_dispatch(ReleaseActor *actor)
{
    switch (actor->contact) {
    case 0:
    default:
        actor_throw_release_subphase_dispatch(actor);
        break;
    }
}
