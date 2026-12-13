/* @unit 0c0ab058-0c0ab246 @fill 00 */
#include "ps2_actor_cues.h"

/* Entity action dispatchers and animation transition helpers. */
extern unsigned char anim_channels_update_playback(char *);
extern void anim_apply_root_motion_delta(char *);
extern void actor_set_animation_pair(char *, int, int, int, int, int, int);
extern void actor_return_to_neutral(char *);
extern void actor_hop_leap_dispatch(char *);
extern void vector3_add_in_place(char *, char *);
extern void player_sfx_play_on_model_level(char *, int, int);
extern void player_voice_play_on_model_level(char *, int, int);
extern void actor_anim13_target_launch(char *);
extern void actor_land_anim4_scene_cue(char *);
extern void actor_end_after_anim(char *);
extern void actor_turn_launch_anim22(char *);
extern void actor_launch_beam_flight_tick(char *);
extern void actor_variant_end_after_anim(char *);
extern void actor_anim22_leap_start(char *);
extern void actor_anim22_leap_tick(char *);
extern void actor_anim22_turn_settle_tick(char *);
extern void actor_turn_burst_anim14_start(char *);
extern void actor_turn_burst_lean_tick(char *);
extern void actor_turn_burst_anim15_start(char *);
extern void actor_steer_lean_fan_frame16(char *);
extern void actor_turn_burst_fall_land_tick(char *);
extern void actor_turn_burst_recover_tick(char *);
extern void actor_spinning_hop_enter(char *);
extern void actor_spinning_hop_launch(char *);
extern void actor_spinning_hop_update(char *);
extern void actor_spinning_hop_enter_alt(char *);
extern void actor_pose22_hold_enter(char *);
extern void actor_pose22_hold_wait(char *);
extern void actor_pose22_hold_release(char *);
extern void actor_pose22_fall_land_tick(char *);
extern void actor_pose22_finish_tick(char *);
extern void actor_anim6_pose6_start(char *);
extern void actor_anim6_pose6_wait(char *);
extern void actor_model_phase_init(char *);
extern void actor_update_knockdown_motion(char *);
extern void actor_knockdown_slide_tick(char *);
extern void actor_turnaround_push_start(char *);
extern void actor_knockback_flight_tick(char *);
extern void actor_knockback_slide_tick(char *);
extern void actor_homing_leap_launch(char *);
extern void actor_homing_leap_airborne_tick(char *);
extern void actor_homing_leap_followup_fall(char *);
extern void actor_homing_leap_recover_tick(char *);
extern void actor_targeted_hop_prepare(char *);
extern void actor_targeted_hop_airborne(char *);
extern void actor_targeted_hop_retry(char *);
extern void actor_targeted_hop_recover(char *);
extern void actor_target_hop_turn_tick(char *);
extern void actor_target_hop_air_tick(char *);
extern void actor_target_hop_land_tick(char *);

/* manual: Advance the action after the current animation completes. */
void actor_advance_to_anim5(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_target_launch_dispatch(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_anim22_leap_dispatch(char *e);

/* manual: Choose the alternate animation dispatcher from the entity flag. */
void actor_anim22_leap_entry(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_turn_burst_anim14_dispatch(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_turn_burst_anim15_dispatch(char *e);

/* manual: Clear the action accumulator, then release a completed action. */
void actor_spinning_hop_finish(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_spinning_hop_dispatch(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_spinning_hop_alt_dispatch(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_pose22_hold_dispatch(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_anim6_pose6_state(char *e);

/* manual: Keep the partner link only while the partner is in phase two. */
void actor_grab_suplex_partner_hold(char *e);

/* manual: Select animation frame events, reloading the animation after calls. */
void actor_dispatch_animation_frame_events(char *e)
{
    if (((ActorCueView *)e)->cue_mute == -1)
        return;
    switch (((ActorCueView *)e)->motion) {
    case 0x100:
        player_sfx_play_on_model_level(e, 5, 7);
        break;
    case 0x101:
        player_sfx_play_on_model_level(e, 9, 8);
        break;
    case 0x102:
        player_sfx_play_on_model_level(e, 8, 9);
        break;
    case 0x103:
        player_sfx_play_on_model_level(e, 13, 10);
        break;
    case 0x10a:
        player_sfx_play_on_model_level(e, 5, 7);
        break;
    case 0x10b:
        player_sfx_play_on_model_level(e, 5, 10);
        break;
    case 0x109:
        player_sfx_play_on_model_level(e, 5, 9);
        break;
    case 0x108:
        player_sfx_play_on_model_level(e, 5, 9);
        break;
    case 0x104:
        player_sfx_play_on_model_level(e, 5, 7);
        break;
    case 0x105:
        player_sfx_play_on_model_level(e, 9, 8);
        break;
    case 0x107:
        player_sfx_play_on_model_level(e, 11, 9);
        break;
    case 0x106:
        player_sfx_play_on_model_level(e, 12, 10);
        break;
    case 0x606:
        player_sfx_play_on_model_level(e, 11, 7);
        player_sfx_play_on_model_level(e, 37, 7);
        player_sfx_play_on_model_level(e, 62, 7);
        break;
    }
    switch (((ActorCueView *)e)->motion) {
    case 0x100:
        player_voice_play_on_model_level(e, 10, 0);
        break;
    case 0x101:
        player_voice_play_on_model_level(e, 10, 1);
        break;
    case 0x102:
        player_voice_play_on_model_level(e, 8, 2);
        break;
    case 0x103:
        player_voice_play_on_model_level(e, 14, 2);
        break;
    case 0x104:
        player_voice_play_on_model_level(e, 10, 0);
        break;
    case 0x105:
        player_voice_play_on_model_level(e, 10, 1);
        break;
    case 0x107:
        player_voice_play_on_model_level(e, 12, 2);
        break;
    case 0x106:
        player_voice_play_on_model_level(e, 10, 2);
        break;
    case 0x10a:
        player_voice_play_on_model_level(e, 10, 0);
        break;
    case 0x10b:
        player_voice_play_on_model_level(e, 10, 2);
        break;
    case 0x109:
        player_voice_play_on_model_level(e, 10, 2);
        break;
    case 0x108:
        player_voice_play_on_model_level(e, 10, 2);
        break;
    case 0x600:
        player_voice_play_on_model_level(e, 0, 19);
        player_voice_play_on_model_level(e, 10, 52);
        player_voice_play_on_model_level(e, 64, 52);
        break;
    case 0x601:
        player_voice_play_on_model_level(e, 0, 28);
        break;
    case 0x602:
        player_voice_play_on_model_level(e, 0, 19);
        break;
    }
}

/* manual: Apply velocity and release the action when its animation ends. */
void actor_knockdown_bounce_tick(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_knockdown_phase_dispatch(char *e);

/* manual: Apply velocity and release the action when its animation ends. */
void actor_knockback_hop_tick(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_knockback_stage_dispatch(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_homing_leap_state_dispatch(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_targeted_hop_dispatch(char *e);

/* manual: Preserve each state byte branch and its default action. */
void actor_target_hop_phase_dispatch(char *e);
