/* @unit 0c068170-0c068acc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
typedef unsigned char u8;
typedef signed char s8;
typedef struct {
    signed char type;
    char pad;
    short initial, time, limit;
} ActorTimer;
typedef struct CanonActor {
    unsigned char pad_0000[0x1];
    signed char player; /* +0001 */
    signed char kind; /* +0002 */
    unsigned char pad_0003[0x11];
    signed char phase_14; /* +0014 */
    unsigned char pad_0015[0xf];
    short serial; /* +0024 */
    unsigned char pad_0026[0x2];
    Vec3 position; /* +0028 */
    unsigned char pad_0034[0x70];
    void *attachment; /* +00a4 */
    signed char visible; /* +00a8 */
    unsigned char pad_00a9[0x3];
    unsigned short flags; /* +00ac */
    unsigned char pad_00ae[0x7c];
    short angles[3]; /* +012a */
    unsigned char pad_0130[0x30];
    float special_measure; /* +0160 */
    unsigned char pad_0164[0x2b8];
    unsigned char kind_41c; /* +041c */
    signed char mode_41d; /* +041d */
    unsigned char pad_041e[0x32f7];
    signed char action; /* +3715 */
    unsigned char pad_3716[0x1];
    signed char knock; /* +3717 */
    signed char phase_3718; /* +3718 */
    unsigned char pad_3719[0x1];
    signed char airborne; /* +371a */
    unsigned char pad_371b[0x1];
    signed char launch; /* +371c */
    signed char mode_371d; /* +371d */
    unsigned char pad_371e[0x3];
    unsigned char grab_kind; /* +3721 */
    unsigned char pad_3722[0x9];
    signed char attached; /* +372b */
    unsigned char pad_372c[0x17];
    unsigned char subtype; /* +3743 */
    unsigned char pad_3744[0x9];
    signed char queued; /* +374d */
    signed char queue[3]; /* +374e */
    unsigned char pad_3751[0x1];
    signed char flag; /* +3752 */
    unsigned char pad_3753[0x3];
    signed char locked_3756; /* +3756 */
    signed char guard_3757; /* +3757 */
    unsigned char pad_3758[0x1];
    signed char guard; /* +3759 */
    unsigned char pad_375a[0x3];
    signed char done; /* +375d */
    unsigned char pad_375e[0xe];
    void *held; /* +376c */
    struct CanonActor *partner; /* +3770 */
    unsigned char pad_3774[0x34];
    float timer_scale; /* +37a8 */
    unsigned char pad_37ac[0x8];
    float ground; /* +37b4 */
    float glow; /* +37b8 */
    float stun; /* +37bc */
    float ledge_y; /* +37c0 */
    unsigned char pad_37c4[0x3c];
    Vec3 previous_position; /* +3800 */
    unsigned char pad_380c[0x12];
    short timer_381e; /* +381e */
    short timer_3820; /* +3820 */
    unsigned char pad_3822[0x8];
    short valid; /* +382a */
    unsigned char pad_382c[0x6];
    short held_serial; /* +3832 */
    unsigned char pad_3834[0x4];
    short hitstop; /* +3838 */
    unsigned char pad_383a[0x4];
    short pending; /* +383e */
    short revive; /* +3840 */
    short ledge[2]; /* +3842 */
    unsigned char pad_3846[0x56];
    ActorTimer timers[6]; /* +389c */
} Actor;
extern GameState game_state;
extern signed char round_rule_revive_enabled, round_rule_glow_flag, game_mode;
extern const float character_max_stun[];
extern void (*const actor_kind_tick_handlers[])(Actor *);
extern void (*const actor_ground_action_handlers[])(Actor *);
extern int round_is_active_stage_three(void);
extern int round_is_active_stage_four();
extern int actor_release_held_stones();
extern int actor_check_target_dash_direction();
extern int actor_apply_special_grab_action();
extern int actor_try_pickup_nearby_collectible();
extern int actor_find_nearest_enemy_and_ally();
extern int actor_resolve_attack_command();
extern int actor_dispatch_context_action();
extern void actor_set_action(Actor *, int, int);
extern int actor_return_to_neutral();
extern int item_select_player_pickup_target();
extern int effect_rising_model_ring_spawn();
extern int actor_apply_respawn_mode();
extern int actor_below_floor_check();
extern int actor_button_100_pressed();
extern int actor_consume_lock_release();
extern int actor_consume_special_request();
extern int actor_enter_knockback_state();
extern int actor_flash_palette_tick();
extern int actor_is_stalled_falling();
extern int actor_landing_check();
extern int actor_release_held_item_flagged();
extern int actor_snap_to_ground_shape();
extern int actor_stick_held();
extern int collision_body_rising();
extern int effect_spawn_layered_spark_models();
extern int player_reload_form_model();
extern int player_sfx_play();
extern int round_mode_is_mode1_sub6();
extern void stage_slot_enqueue_pending_value(int);
void actor_phase1_noop();
void actor_phase2_noop();
void actor_phase3_noop();
void actor_end_launch_form(Actor *);
void actor_kind_tick_noop();
void actor_update_frame(Actor *);
void actor_dispatch_ground_action(Actor *);
void actor_step_ground_recovery(Actor *);
void actor_phase1_noop()
{
}
void actor_phase2_noop()
{
}
void actor_phase3_noop()
{
}
void actor_end_launch_form(Actor *p)
{
    int kind;
    actor_release_held_stones(p, 2, 1);
    effect_spawn_layered_spark_models(p);
    if (p->queued) {
        p->queued = 0;
        stage_slot_enqueue_pending_value(p->queue[0]);
        p->queue[0] = 0;
    }
    if (p->kind != 14) {
        if (p->airborne) {
            p->airborne = 0;
            p->launch = 0;
            p->glow = 0.0f;
            player_reload_form_model(p);
            kind = p->kind;
            if (kind == 8 || kind == 11 || kind == 10) {
                if (!p->action)
                    actor_set_action(p, 0, 0);
                if (p->action == 1)
                    actor_set_action(p, 1, 1);
            }
            if (p->action == 24) {
                actor_set_action(p, 0, 0);
                return;
            }
        }
    } else {
        p->airborne = 0;
        p->launch = 0;
        p->glow = 0.0f;
    }
}
void actor_kind_tick_noop()
{
}
void actor_update_frame(Actor *p)
{
    Actor *item;
    int kind, i;
    GameState *work;
    int (*in_round)(void);
    void (*set_action)(Actor *, int, int);
    int two = 2;
    kind = p->kind;
    work = &game_state;
    in_round = round_is_active_stage_three;
    if (kind == 12 || kind == 13)
        return;
    p->knock = 99;
    if (p->locked_3756) {
        p->locked_3756--;
        p->visible = ((u8)p->locked_3756 & 3) ? 1 : 0;
    } else
        p->visible = 1;
    set_action = actor_set_action;
    if (in_round() && p->revive != 9999 && round_rule_revive_enabled && work->phase >= two &&
        p->mode_371d != 4 && p->action != 23) {
        if (--p->revive <= 0) {
            p->revive = 0;
            if (p->action != 41) {
                set_action(p, 41, 0);
                return;
            }
        }
    }
    if (actor_below_floor_check(p)) {
        set_action(p, 22, 0);
        return;
    }
    actor_find_nearest_enemy_and_ally(p);
    item_select_player_pickup_target(p);
    if (!p->phase_14 && p->action != 22 &&
        (round_is_active_stage_three() || round_mode_is_mode1_sub6())) {
        if ((actor_try_pickup_nearby_collectible(p) || !p->launch) && !p->launch &&
            p->queued >= 3 && p->action != 25 && p->action != 23 && p->special_measure) {
            set_action(p, 25, 0);
            return;
        }
    }
    p->grab_kind = 0;
    p->held_serial = 0;
    if (p->held) {
        item = p->held;
        kind = item->mode_41d;
        if (kind == 4 || kind == 5 || kind == 7) {
            p->grab_kind = ((Actor *)p->held)->kind_41c;
            p->held_serial = ((Actor *)p->held)->serial;
        }
    }
    if (p->phase_14 != 3) {
        if (p->partner) {
            if (p->partner->phase_14 == 3) {
                if (p->mode_371d == 1) {
                    p->held = p->partner;
                    p->grab_kind = 192;
                }
            } else if (p->mode_371d == 1) {
                p->mode_371d = 0;
                if (p->phase_14 != 1)
                    goto update_air_mode;
            }
        } else if (p->mode_371d == 1) {
            p->mode_371d = 0;
            if (p->phase_14 != 1) {
            update_air_mode:
                actor_return_to_neutral(p);
            }
        }
    }
    if (p->timer_381e)
        p->timer_381e--;
    if (p->timer_3820)
        p->timer_3820--;
    if (p->phase_14 != 1) {
        if (!p->hitstop) {
            p->stun += 0.4166666567325592f;
            if (p->stun > character_max_stun[p->kind])
                p->stun = character_max_stun[p->kind];
        } else
            p->hitstop--;
    }
    if (p->pending) {
        two = (p->valid = (p->subtype = p->guard_3757, two), two);
        if (--p->pending == 0) {
            p->subtype = 0;
            p->valid = 0;
        }
    } else
        p->guard_3757 = 0;
    actor_flash_palette_tick(p);
    if (p->launch) {
        if (in_round() && p->mode_371d != 4) {
            if (!(p->glow > 0.0f && p->queued >= 3) && !p->phase_14 && p->action != 7 &&
                p->action != 26 && p->action != 23 && p->action != 25) {
                actor_end_launch_form(p);
                player_sfx_play(p->player, 19);
                return;
            }
            if (p->glow > 0.0f && work->phase >= two && (round_rule_glow_flag || game_mode == 2)) {
                p->glow -= 0.0555555559694767f;
                if (p->glow < 0.0f)
                    p->glow = 0.0f;
            }
        }
        if (p->visible && in_round() && (work->frame + p->player) % 20u == 0)
            effect_rising_model_ring_spawn(p->player);
    } else if (p->queued >= two && p->visible && in_round() && (work->frame + p->player) % 20u == 0)
        effect_rising_model_ring_spawn(p->player);
    for (i = 0; i < 6; ++i) {
        if (p->timers[i].type) {
            if (--p->timers[i].time <= 0) {
                p->timers[i].type = 0;
                p->timers[i].initial = p->timers[i].time = p->timers[i].limit = 0;
            }
        }
    }
    p->timer_scale = 1.0f;
    if ((unsigned char)p->timers[1].type == 36 && p->timers[1].time)
        p->timer_scale = 2.0f;
    if (!collision_body_rising(p) && actor_is_stalled_falling(p) && !(p->ledge_y > p->position.y)) {
        p->ledge_y = p->position.y;
        p->ledge[0] = (int)p->position.x;
        p->ledge[1] = (int)p->position.z;
    }
    p->previous_position = p->position;
    p->angles[0] = -1;
    p->angles[1] = -1;
    p->angles[2] = -1;
    p->attached = 0;
    p->attachment = 0;
    p->guard = 0;
    p->flags &= 0xfbff;
    p->done = 0;
    actor_kind_tick_handlers[p->kind](p);
    switch (p->phase_14) {
    case 0:
        actor_dispatch_ground_action(p);
        return;
    case 1:
        actor_phase1_noop(p);
        return;
    case 2:
        actor_phase2_noop(p);
        return;
    case 3:
        actor_phase3_noop(p);
        return;
    }
}
void actor_dispatch_ground_action(Actor *p)
{
    if (p->flag && p->action != 26 && round_is_active_stage_three())
        return;
    actor_ground_action_handlers[p->action](p);
}
void actor_step_ground_recovery(Actor *p)
{
    int r;
    int (*landing)();
    if (actor_consume_lock_release(p))
        goto clear_knock;
    if (actor_apply_respawn_mode(p))
        return;
    switch ((landing = actor_landing_check, p->mode_371d)) {
    case 2:
        if (actor_button_100_pressed(p)) {
            p->knock = 5;
            p->phase_3718 = 6;
            actor_set_action(p, 5, 6);
            return;
        }
        if (actor_stick_held(p)) {
            p->knock = 13;
            p->phase_3718 = 0;
            actor_set_action(p, 13, 0);
            break;
        }
        if (landing(p, 0, 0) != 2 || _builtin_fabsf(p->position.y - p->ground) > 10.0f) {
            p->mode_371d = 0;
            p->knock = 0;
            p->phase_3718 = 0;
            actor_set_action(p, 0, 0);
        }
        actor_snap_to_ground_shape(p);
        return;
    case 3:
    case 5:
    case 6:
        if ((actor_stick_held(p) ? 1 : 0) != 0)
            goto knockback;
        if (actor_resolve_attack_command(p) && actor_dispatch_context_action(p, 0))
            return;
        if (actor_button_100_pressed(p))
            goto jump;
        if (!(r = landing(p, 0, 0)))
            goto bounce;
        switch (r) {
        case 2:
        clear_knock:
            p->knock = 0;
            p->phase_3718 = 0;
            actor_set_action(p, 0, 0);
            break;
        }
        goto finish;
    bounce:
        p->knock = 5;
        p->phase_3718 = 7;
        actor_set_action(p, 5, 7);
    bounce_finish_label:
        goto finish;
    default:
        if (actor_resolve_attack_command(p) && actor_dispatch_context_action(p, 0))
            return;
        if ((r = actor_check_target_dash_direction(p)) != 0) {
            actor_apply_special_grab_action(p, r);
            return;
        }
        if (actor_button_100_pressed(p)) {
        jump:
            p->knock = 4;
            p->phase_3718 = 0;
            actor_set_action(p, 4, 0);
            break;
        }
        if ((actor_stick_held(p) ? 1 : 0)) {
        knockback:
            actor_enter_knockback_state(p);
            return;
        }
        if (actor_consume_special_request(p)) {
            p->knock = 24;
            p->phase_3718 = 0;
            actor_set_action(p, 24, 0);
            break;
        }
        if (!(r = landing(p, 0, 0)))
            goto bounce_default;
        if (r == 2) {
            p->knock = 0;
            p->phase_3718 = 0;
            actor_set_action(p, 0, 0);
        }
        goto after_landing;
    bounce_default:
        p->knock = 5;
        p->phase_3718 = 7;
        actor_set_action(p, 5, 7);
    after_landing:
        if (round_is_active_stage_four() && p->grab_kind)
            actor_release_held_item_flagged(p);
        return;
    }
finish:;
}
