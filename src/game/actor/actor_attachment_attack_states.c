/* @unit 0c08e560-0c08e7b0 @fill 00 */
#include "ps2_actor.h"
#include "ps2_math.h"
typedef struct {
    char pad0[140];
    int *attachment;
} PlayerResource;
extern PlayerResource *player_effect_model_banks[];
extern char game_effect_0c1c5f68[], game_effect_0c1c5f74[];
extern char game_effect_0c1c5f80[], game_effect_0c1c5f8c[];
extern void actor_set_animation_pair(GamePlayer *, int, int, int, int, int, int);
extern int anim_channels_update_playback(GamePlayer *);
extern void anim_apply_root_motion_delta(GamePlayer *);
extern int actor_snap_floor_height_ahead(GamePlayer *);
extern void actor_integrate_fall_height(GamePlayer *);
extern int actor_landing_check(GamePlayer *, int, int);
extern void actor_set_action(GamePlayer *, int, int);
extern void actor_return_to_neutral(GamePlayer *);
extern void vector3_add_in_place(Vec3 *, const Vec3 *);
extern void player_sfx_play_footstep_variant(int, int);
extern void render_spawn_colored_attachment_effect(int, int, int, int, int, int, char *, char *);
extern void render_spawn_model_attachment_effect(int, int, int, int, int, int, char *, char *);

void actor_begin_timed_attachment_attack(GamePlayer *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 8, actor->player, 1, 8);
    actor->delay = 0;
}

void actor_tick_timed_attachment_attack(GamePlayer *actor)
{
    signed char player;
    actor->delay++;
    if (actor->delay == 12) {
        if (!actor->form) {
            render_spawn_colored_attachment_effect(actor->player, 1, 5, 1, 24, 82,
                                                   game_effect_0c1c5f68, game_effect_0c1c5f74);
        } else {
            render_spawn_model_attachment_effect(
                actor->player, 1, 5,
                *player_effect_model_banks[(player = actor->player)]->attachment, 24, 82,
                game_effect_0c1c5f80, game_effect_0c1c5f8c);
        }
    }
    if ((unsigned char)anim_channels_update_playback(actor) != 0) {
        actor_return_to_neutral(actor);
        return;
    }
    anim_apply_root_motion_delta(actor);
    actor_snap_floor_height_ahead(actor);
    actor_integrate_fall_height(actor);
}

void actor_begin_immediate_attachment_attack(GamePlayer *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 11, actor->player, 1, 11);
    if (!actor->form) {
        render_spawn_colored_attachment_effect(actor->player, 1, 5, 1, 20, 82, game_effect_0c1c5f68,
                                               game_effect_0c1c5f74);
    } else {
        signed char player;
        render_spawn_model_attachment_effect(
            actor->player, 1, 5, *player_effect_model_banks[(player = actor->player)]->attachment,
            20, 82, game_effect_0c1c5f80, game_effect_0c1c5f8c);
    }
}

void actor_tick_airborne_attachment_attack(GamePlayer *actor)
{
    if (!(actor->velocity.y > 0.0f)) {
        if (actor_landing_check(actor, 0, 0)) {
            actor_set_action(actor, 6, 0);
            return;
        }
    }
    vector3_add_in_place(&actor->position, &actor->velocity);
    vector3_add_in_place(&actor->velocity, &actor->acceleration);
    if ((unsigned char)anim_channels_update_playback(actor))
        actor_return_to_neutral(actor);
}

void actor_begin_attachment_recovery(GamePlayer *actor)
{
    actor_set_animation_pair(actor, -1, 2, 3, -1, 2, 3);
    player_sfx_play_footstep_variant(actor->player, 1);
}
