/* @unit 0c08e7b0-0c08e94c @fill 00:EE -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend LaunchModel;

typedef struct LaunchActor {
    signed char active, player, kind;
    char pad3[18];
    signed char phase;
    char pad22[18];
    Vec3 position;
    int pitch, heading, roll;
    char pad64[12];
    Vec3 velocity, acceleration;
    char pad100[180];
    LaunchModel *models[2];
    char pad288[806];
    signed char launch_lock, recovery_lock;
    char pad1096[13055];
    signed char launch_mode;
} LaunchActor;

extern char actor_target_search_table[];
extern unsigned int game_frame_counter;
extern int anim_channels_update_playback(LaunchActor *);
extern void actor_set_animation_pair(LaunchActor *, int, int, int, int, int, int);
extern int actor_select_nearest_target(LaunchActor *, char *);
extern int actor_heading_to_goal_point(LaunchActor *);
extern void actor_push_along_heading(LaunchActor *, float, signed char);
extern void smoke_puff_spawn_colored_single(int, Vec3 *);
extern int actor_snap_floor_height_ahead(LaunchActor *);
extern void actor_integrate_fall_height(LaunchActor *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern int actor_landing_check(LaunchActor *, int, int);
extern void actor_set_action(LaunchActor *, int, int);
extern void actor_return_to_neutral(LaunchActor *);

void actor_anim14_turn_launch(LaunchActor *actor)
{
    if ((unsigned char)anim_channels_update_playback(actor)) {
        actor_set_animation_pair(actor, actor->player, 2, 14, actor->player, 2, 14);
        actor->models[0]->blend9c = actor->models[0]->blenda0 = actor->models[1]->blend9c =
            actor->models[1]->blenda0 = 1.0f;
        actor->models[0]->blend94 = actor->models[1]->blend94 = actor->models[0]->blend98 =
            actor->models[1]->blend98 = 1.0f;
        actor->launch_lock = 1;
        actor->recovery_lock = 1;
        actor->heading = (unsigned short)(actor->heading + 0x8000);
        actor_select_nearest_target(actor, actor_target_search_table + actor->kind * 120);
        actor->heading = actor_heading_to_goal_point(actor);
        actor_push_along_heading(actor, 22.7273f, 44);
        actor->velocity.y = 0.0f;
        actor->acceleration.y = 0.0f;
        actor->launch_mode = 4;
        actor->phase++;
    }
}

void actor_anim14_turn_flight(LaunchActor *actor)
{
    int contact;
    if (!(game_frame_counter & 3))
        smoke_puff_spawn_colored_single(actor->player, &actor->position);
    actor_snap_floor_height_ahead(actor);
    actor_integrate_fall_height(actor);
    vector3_add_in_place(&actor->position, &actor->velocity);
    vector3_add_in_place(&actor->velocity, &actor->acceleration);
    if ((contact = actor_landing_check(actor, 0, 0)) && contact != 1) {
        actor_set_action(actor, 6, 0);
        return;
    }
    if ((unsigned char)anim_channels_update_playback(actor))
        actor_return_to_neutral(actor);
}

void actor_anim14_turn_dispatch(LaunchActor *actor)
{
    switch (actor->phase) {
    case 0:
        actor_anim14_turn_launch(actor);
        break;
    case 1:
        actor_anim14_turn_flight(actor);
        break;
    }
}
