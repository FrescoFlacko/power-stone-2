/* @unit 0c06bfd4-0c06cae4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_camera.h"
/* Capture-point cues: every 36 frames save the owner's hand point for kind-2 grabs (two hands, half a cycle apart)
   and play the grab cue; plus the animation-frame cue counter. */
typedef struct Model {
    char reserved[0x28];
    Vec3 position;
    char pad34[0x8c - 0x34];
    float frame;
} Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[0x15 - 3];
    signed char action_phase, action_flag;
    char pad17[0x1c - 0x17];
    short timer, countdown, w20, cue_timer;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[0x4c - 0x40];
    Vec3 velocity, acceleration;
    char pad64[0xc4 - 0x64];
    Model *parts[21];
    Model *models[2];
    char pad120[0x135 - 0x120];
    signed char grab_kind;
    char pad136[0x42c - 0x136];
    unsigned short held;
    char pad42e[2];
    unsigned short buttons;
    char pad432[0x446 - 0x432];
    signed char landing_cue;
    char pad447[0x3715 - 0x447];
    signed char state;
    char pad3716[0x371a - 0x3716];
    signed char dashing;
    char pad371b;
    signed char locked, mode;
    char pad371e[0x3721 - 0x371e];
    unsigned char grab_state;
    char pad3722;
    signed char exit_mode;
    char pad3724[3];
    signed char jump_phase;
    char pad3728[0x37a0 - 0x3728];
    float jump_speed, rise_speed;
    char pad37a8[0x37c4 - 0x37a8];
    Vec3 point;
    char pad37d0[0x3818 - 0x37d0];
    unsigned short motion;
    char pad381a[0x3850 - 0x381a];
    union {
        int full;
        short half;
    } steer;
    char pad3854[0x389c - 0x3854];
    unsigned char special;
    char pad389d[0x3938 - 0x389d];
} Actor;
extern Actor player_table[];
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void effect_spawn_at_position(int, Vec3 *);
extern void player_env_cue_play_bank2(int, int, int);
extern void player_sfx_play(int, int);
extern unsigned int game_frame_counter;
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void smoke_puff_spawn_quad_burst(int, Vec3 *, int);
extern void effect_start_chain_model_links(Actor *, int);
typedef CameraHeading AngleEntry;
extern AngleEntry player_camera_headings[];
extern int actor_snap_floor_height_ahead(Actor *);
extern unsigned char anim_channels_update_playback(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void actor_rise_step(Actor *);
extern void actor_return_to_neutral(Actor *);
extern int actor_stick_held(Actor *);
extern int actor_stick_heading(Actor *);
extern void actor_set_run_velocity_from_heading(Actor *, int);
extern void actor_set_action(Actor *, int, int);
extern void actor_apply_uniform_model_scale(Actor *, float);
extern void actor_play_slot_animation(Actor *, int);
extern int round_mode_is_mode1_sub6(void);
extern void actor_stick_ground_move(Actor *, int);
extern void actor_apply_elevated_jump_velocity(Actor *);
extern int collision_body_rising(Actor *);
void actor_spawn_charge_sparks(Actor *p);

void actor_grab_hand_point_cue_tick(Actor *p)
{
    if (p->grab_state == 0) {
        if (p->locked && ((p->kind == 8) || (p->kind == 11)))
            return;
    }
    if (!p->cue_timer) {
        if (p->grab_kind == 2) {
            matrix_extract_origin_thunk(&player_table[p->player].parts[15]->position, &p->point);
            p->point.y = p->position.y;
            effect_spawn_at_position(0, &p->point);
        }
        player_env_cue_play_bank2(p->player, p->grab_kind, 0);
        p->cue_timer = 36;
    }
    if (p->cue_timer == 18) {
        if (p->grab_kind == 2) {
            matrix_extract_origin_thunk(&player_table[p->player].parts[18]->position, &p->point);
            p->point.y = p->position.y;
            effect_spawn_at_position(0, &p->point);
        }
        player_env_cue_play_bank2(p->player, p->grab_kind, 1);
    }
    p->cue_timer--;
}

void actor_grab_frame_cue_counter(Actor *p)
{
    switch (p->cue_timer) {
    case 0:
        if (!(12.0f > p->models[0]->frame)) {
            player_sfx_play(p->player, 92);
            p->cue_timer++;
        }
        break;
    case 1:
        if (!(p->models[0]->frame < 30.0f)) {
            player_sfx_play(p->player, 92);
            p->cue_timer++;
        }
        break;
    case 2:
        if (12.0f > p->models[0]->frame)
            p->cue_timer = 0;
        break;
    }
}

void actor_spawn_charge_sparks(Actor *p)
{
    Vec3 pos;
    if (p->kind == 8 && p->locked && !p->grab_state && !(game_frame_counter & 3)) {
        pos = p->position;
        pos.x += 40.0f * math_sin_angle16(p->heading + 0x4000);
        pos.z += 40.0f * math_cos_angle16(p->heading + 0x4000);
        smoke_puff_spawn_quad_burst(p->player, &pos, 2);
        pos = p->position;
        pos.x += 40.0f * math_sin_angle16(p->heading - 0x4000);
        pos.z += 40.0f * math_cos_angle16(p->heading - 0x4000);
        smoke_puff_spawn_quad_burst(p->player, &pos, 2);
    }
    if (p->state == 1 && p->kind == 11 && p->locked && !p->grab_state &&
        game_frame_counter % 40 == 0) {
        effect_start_chain_model_links(p, 15);
        effect_start_chain_model_links(p, 18);
    }
}

void actor_grab_update_playback(Actor *p)
{
    actor_snap_floor_height_ahead(p);
    switch (p->mode) {
    default:
        actor_grab_hand_point_cue_tick(p), actor_spawn_charge_sparks(p),
            anim_channels_update_playback(p);
        break;
    case 3:
        if (p->countdown) {
            if (anim_channels_update_playback(p)) {
                player_sfx_play(p->player, 91);
                p->countdown--;
                switch (p->countdown) {
                case 1:
                    actor_set_animation_pair(p, -1, 3, 157, -1, 3, 157);
                    break;
                case 0:
                    actor_set_animation_pair(p, -1, 3, 162, -1, 3, 162);
                    break;
                }
            }
        } else
            anim_channels_update_playback(p);
        break;
    case 5:
        if (p->countdown) {
            if (anim_channels_update_playback(p) && --p->countdown == 0) {
                actor_set_animation_pair(p, -1, 3, 191, -1, 3, 191);
                player_sfx_play(p->player, 100);
            }
        } else
            goto playback;
        break;
    case 6:
        actor_grab_frame_cue_counter(p);
        if (p->countdown) {
            if (anim_channels_update_playback(p) && --p->countdown == 0)
                actor_set_animation_pair(p, -1, 3, 177, -1, 3, 177);
        } else {
        playback:
            anim_channels_update_playback(p);
        }
    }
    vector3_add_in_place(&p->position, &p->velocity);
    actor_rise_step(p);
}

void actor_grab_finish_on_motion_end(Actor *p)
{
    if (p->timer) {
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        p->timer--;
    }
    actor_rise_step(p);
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    if (p->motion == 906 && --p->countdown <= 0)
        actor_return_to_neutral(p);
}

void actor_grab_update_steered_motion(Actor *p)
{
    int d;
    actor_snap_floor_height_ahead(p);
    anim_channels_update_playback(p);
    if (p->timer) {
        d = (p->steer.half - p->heading) & 0xffff;
        if (d & 0x8000)
            d |= 0xffff0000;
        p->heading = (unsigned short)(p->heading + d / p->timer);
        p->timer--;
    } else
        p->heading = p->steer.full;
    if (actor_stick_held(p)) {
        p->steer.full =
            (unsigned short)(player_camera_headings[p->player].angle + actor_stick_heading(p));
        actor_set_run_velocity_from_heading(p, p->steer.full);
        if (p->buttons & 0x3c00)
            p->timer = 10;
    } else {
        p->heading = p->steer.full;
        actor_set_action(p, 0, 0);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    actor_rise_step(p);
}

void actor_grab_tick_animation(Actor *p)
{
    anim_channels_update_playback(p);
}

void actor_grab_step_stick_heading(Actor *p, int step)
{
    int d;
    if (actor_stick_held(p)) {
        d = (player_camera_headings[p->player].angle + actor_stick_heading(p) - p->heading) &
            0xffff;
        if (d & 0x8000)
            d |= 0xffff0000;
        if (d <= -step)
            p->heading -= step;
        else if (d >= step)
            p->heading += step;
        else
            p->heading += d / 2;
        p->heading &= 0xffff;
    }
}


void actor_grab_release_jump_tick(Actor *p)
{
    switch (p->exit_mode) {
    case 6:
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        break;
    default:
        if (!p->grab_state && !p->special &&
            !((p->kind == 10 && !p->dashing) || (p->kind == 14 && !p->dashing)))
            goto integrate;
        if (p->grab_state == 25 || p->grab_state == 26 || p->grab_state == 27) {
            switch (p->jump_phase) {
            default:
                goto finish;
            case 0:
                if (p->velocity.y < 0.0f && (p->held & 0x100)) {
                    actor_set_animation_pair(p, -1, 3, 15, -1, 3, 15);
                    actor_apply_uniform_model_scale(p, 2.5f);
                    p->jump_phase = 1;
                    player_sfx_play(p->player, 15);
                }
                goto integrate;
            case 1:
                if (p->motion == 0x30f && p->models[0]->frame > 30.0f) {
                    if (!(p->held & 0x100)) {
                        actor_play_slot_animation(p, 9);
                        p->velocity.y = 0.0f;
                        p->acceleration.y = p->jump_speed;
                        p->jump_phase = 2;
                    }
                    switch (p->grab_state) {
                    case 26:
                        p->position.y -= -(p->acceleration.y / 33.0f * 60.0f);
                        break;
                    case 25:
                        p->position.y -= -(p->acceleration.y / 27.0f * 60.0f);
                        break;
                    case 27:
                        p->position.y -= -(p->acceleration.y / 15.0f * 60.0f);
                        break;
                    }
                    goto finish;
                }
                goto integrate;
            case 2:
                vector3_add_in_place(&p->position, &p->velocity);
            position_stepped:
                goto step_velocity;
            }
        }
        if (!p->grab_state) {
            if (p->special == 74 || (p->kind == 14 && p->dashing)) {
                if (p->velocity.y < 0.0f && (p->held & 0x100)) {
                    p->position.y -= 5.0f;
                    actor_grab_step_stick_heading(p, 0x444);
                    goto finish;
                }
                goto integrate;
            }
        }
        if ((p->kind == 14 && !round_mode_is_mode1_sub6()) || p->kind == 10) {
            if (p->dashing || p->grab_state)
                goto integrate;
            switch (p->jump_phase) {
            default:
                goto finish;
            case 0:
                if (p->velocity.y < 0.0f && (p->held & 0x100)) {
                    actor_set_animation_pair(p, p->player, 0, 39, p->player, 0, 39);
                    p->jump_phase = 1;
                }
                goto integrate;
            case 1:
                if (p->motion == 39) {
                    if (p->models[0]->frame == 10.0f) {
                        p->landing_cue = 2;
                        player_sfx_play(p->player, 15);
                    }
                    if (p->motion == 39 && p->models[0]->frame > 10.0f) {
                        if (!(p->held & 0x100)) {
                            actor_play_slot_animation(p, 9);
                            p->velocity.y = 0.0f;
                            p->acceleration.y = p->jump_speed;
                            p->landing_cue = 1;
                            p->jump_phase = 2;
                        }
                        if (p->kind == 14)
                            p->position.y -= 3.142857f;
                        else
                            p->position.y -= 2.5384617f;
                        goto finish;
                    }
                }
                goto integrate;
            case 2:
                vector3_add_in_place(&p->position, &p->velocity);
            step_velocity:
                vector3_add_in_place(&p->velocity, &p->acceleration);
            velocity_stepped:
                goto finish;
            }
        }
    integrate:
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
    finish:
        if (p->motion == 0x30f) {
            anim_channels_update_playback(p);
            actor_stick_ground_move(p, 0);
            actor_grab_step_stick_heading(p, 0x444);
        } else {
            anim_channels_update_playback(p);
            actor_stick_ground_move(p, p->exit_mode);
        }
    }
}

void actor_grab_release_countdown_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (--p->timer == 0) {
        if (p->action_flag)
            actor_apply_elevated_jump_velocity(p);
        else
            actor_apply_elevated_jump_velocity(p);
        p->action_phase = 0;
    }
}

void actor_grab_release_state_dispatch(Actor *p)
{
    p->cue_timer++;
    switch (p->action_phase) {
    case 0:
        actor_grab_release_jump_tick(p);
        break;
    case 1:
        actor_grab_release_countdown_tick(p);
        break;
    }
}

void actor_grab_neutral_drift_tick(Actor *p)
{
    switch (p->action_phase) {
    case 0:
        switch (p->mode) {
        case 2:
            actor_return_to_neutral(p);
            break;
        default:
            anim_channels_update_playback(p);
            if (--p->timer <= 0)
                actor_return_to_neutral(p);
            break;
        }
        break;
    case 1:
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        p->position.x += p->velocity.x;
        p->position.z += p->velocity.z;
        p->velocity.x += p->acceleration.x;
        p->velocity.z += p->acceleration.z;
        break;
    }
    if (collision_body_rising(p))
        p->rise_speed = 0.0f;
    actor_rise_step(p);
}
