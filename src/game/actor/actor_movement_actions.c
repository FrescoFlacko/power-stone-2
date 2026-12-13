/* @unit 0c068acc-0c069a04 @fill 00 -extra=a=400 */
#include "ps2_render.h"
#include "ps2_camera.h"
typedef ModelBlend RenderScale;
typedef CameraHeading ControllerSlot;
typedef union {
    unsigned int word;
    unsigned short low;
} TargetHeading;
typedef struct CanonSound_Obj {
    unsigned char _l3p0[0x1];
    signed char id; /* +0x01 */
    signed char variant; /* +0x02 */
    unsigned char _l3p1[0x12];
    signed char subphase; /* +0x15 */
    signed char unk_16; /* +0x16 */
    unsigned char _l3p2[0x5];
    short timer; /* +0x1C */
    short frame; /* +0x1E */
    short delay; /* +0x20 */
    short index; /* +0x22 */
    unsigned char _l3p3[0x4];
    Vec3 position; /* +0x28 */
    unsigned char _l3p4[0x4];
    int rotation_y; /* +0x38 */
    unsigned char _l3p5[0x10];
    Vec3 velocity; /* +0x4C */
    Vec3 accel; /* +0x58 */
    unsigned char _l3p6[0xB4];
    RenderScale *unk_118; /* +0x118 */
    RenderScale *unk_11c; /* +0x11C */
    unsigned char _l3p7[0x48];
    float unk_168; /* +0x168 */
    unsigned char _l3p8[0x10];
    float unk_17c; /* +0x17C */
    unsigned char _l3p9[0x2AC];
    unsigned short input;
    unsigned char _input_pad[2];
    unsigned short unk_430; /* +0x430 */
    unsigned char _l3p10[0x32E5];
    signed char unk_3717; /* +0x3717 */
    signed char unk_3718; /* +0x3718 */
    unsigned char _l3p11[0x3];
    signed char unk_371c; /* +0x371C */
    signed char unk_371d; /* +0x371D */
    unsigned char _l3p12[0x3];
    signed char unk_3721; /* +0x3721 */
    unsigned char _l3p13[0x2];
    signed char unk_3724; /* +0x3724 */
    signed char unk_3725; /* +0x3725 */
    unsigned char _l3p14[0x62];
    float unk_3788; /* +0x3788 */
    unsigned char _l3p15[0x14];
    float unk_37a0; /* +0x37A0 */
    unsigned char _l3p16[0x1C];
    float unk_37c0; /* +0x37C0 */
    unsigned char _l3p17[0x54];
    short unk_3818; /* +0x3818 */
    unsigned char _l3p18[0x36];
    TargetHeading unk_3850; /* +0x3850 */
    unsigned char _l3p19[0x48];
    unsigned char unk_389c; /* +0x389C */
    unsigned char _l3p20[0x5];
    short unk_38a2; /* +0x38A2 */
    unsigned char _l3p21[0x38];
    signed char unk_38dc; /* +0x38DC */
    unsigned char _l3p22[0x2];
    signed char unk_38df; /* +0x38DF */
} CanonSound_Obj;
extern int actor_check_target_dash_direction(void *);
extern int actor_apply_special_grab_action(void *, int);
extern void actor_spawn_landing_surface_effect(void *);
extern int actor_resolve_attack_command(void *);
extern int actor_dispatch_context_action(void *, int);
extern void actor_apply_run_table_velocity(void *);
extern int actor_apply_respawn_mode(void *);
extern void actor_set_action(void *, int, int);
extern void effect_owner_pulse_envelope_spawn(void *, int);
extern int actor_button_100_pressed(void *);
extern int actor_consume_lock_release(void *);
extern int actor_enter_knockback_state(void *);
extern int actor_has_nearby_actor_in_front(void *);
extern int actor_landing_check(void *, int, int);
extern void actor_play_slot_animation(void *, int);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern int actor_stick_heading(void *);
extern int actor_stick_held(void *);
extern int actor_try_acquire_link_target(void *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void player_sfx_play(int, int);
extern void player_sfx_play_footstep_variant(int, int);
extern int rand(void);
extern ControllerSlot player_camera_headings[];

void actor_update_run_and_dash(CanonSound_Obj *p)
{
    int result, delta, limit;
    RenderScale *render;

    if (actor_consume_lock_release(p)) {
        p->unk_3717 = 2;
        p->unk_3718 = 0;
        actor_set_action(p, 2, 0);
        return;
    }
    if (actor_apply_respawn_mode(p))
        return;
    switch (p->unk_371d) {
    default:
        if (actor_resolve_attack_command(p)) {
            if (p->unk_168 + 50.0f > p->position.y) {
                p->position.y = p->unk_168;
                p->unk_17c = 1.0f;
            }
            if (actor_dispatch_context_action(p, 0))
                return;
        }
        if (actor_has_nearby_actor_in_front(p)) {
            if (--p->delay == 0) {
                p->unk_3717 = 37;
                p->unk_3718 = 0;
                actor_set_action(p, 37, 0);
                return;
            }
        } else
            p->delay = 5;
        break;
    case 3:
    case 5:
    case 6:
        if (actor_resolve_attack_command(p)) {
            if (actor_dispatch_context_action(p, 0))
                return;
        }
        break;
    }
    if (actor_button_100_pressed(p)) {
        p->unk_3717 = 5;
        p->unk_3718 = 2;
        actor_set_action(p, 5, 2);
        return;
    }
    if (!actor_stick_held(p)) {
        p->rotation_y = p->unk_3850.word;
        switch (p->unk_371d) {
        default:
            if (p->timer) {
                p->unk_3717 = 0;
                p->unk_3718 = 0;
                actor_set_action(p, 0, 0);
            } else {
                actor_apply_run_table_velocity(p);
                p->unk_3717 = 2;
                p->unk_3718 = 0;
                actor_set_action(p, 2, 0);
            }
            break;
        case 3:
        case 5:
        case 6:
            actor_apply_run_table_velocity(p);
            p->unk_3717 = 2;
            p->unk_3718 = 0;
            actor_set_action(p, 2, 0);
            break;
        }
        return;
    }
    if ((result = actor_landing_check(p, 1, 0)) != 0) {
        if (result == 2) {
            p->unk_3717 = 6;
            p->unk_3718 = 0;
            actor_set_action(p, 6, 0);
            return;
        }
    } else {
        p->unk_3717 = 5;
        p->unk_3718 = 7;
        actor_set_action(p, 5, 7);
        return;
    }
    switch (p->unk_371d) {
    default:
        if (p->timer) {
            delta = (unsigned short)(p->unk_3850.low - p->rotation_y);
            if (delta & 0x8000)
                delta |= 0xffff0000;
            p->rotation_y = delta / p->timer + p->rotation_y;
            p->velocity.x = math_sin_angle16(p->unk_3850.word) * 4.0f;
            p->velocity.z = math_cos_angle16(p->unk_3850.word) * 4.0f;
            if (--p->timer == 0)
                actor_play_slot_animation(p, 2);
            return;
        } else if (actor_stick_held(p)) {
            p->unk_3850.word =
                (unsigned short)(player_camera_headings[p->id].angle + actor_stick_heading(p));
            limit = 3640;
            if (p->variant == 11 && !p->unk_3721 && p->unk_371c)
                limit = 910;
            delta = (unsigned short)(p->unk_3850.low - p->rotation_y);
            if (delta & 0x8000)
                delta |= 0xffff0000;
            if (delta <= -limit) {
                p->rotation_y -= limit;
                if (p->variant == 11 && (unsigned short)p->unk_3818 != 25 && !p->unk_3721 &&
                    p->unk_371c) {
                    actor_set_animation_pair(p, p->id, 0, 25, p->id, 0, 25);
                    p->unk_118->blend94 = p->unk_118->blend98 = 30.0f;
                    p->unk_11c->blend94 = p->unk_11c->blend98 = 30.0f;
                }
            } else if (delta >= limit) {
                p->rotation_y += limit;
                if (p->variant == 11 && (unsigned short)p->unk_3818 != 24 && !p->unk_3721 &&
                    p->unk_371c) {
                    actor_set_animation_pair(p, p->id, 0, 24, p->id, 0, 24);
                    p->unk_118->blend94 = p->unk_118->blend98 = 30.0f;
                    p->unk_11c->blend94 = p->unk_11c->blend98 = 30.0f;
                }
            } else {
                p->rotation_y += delta / 2;
                if (p->variant == 11 && (unsigned short)p->unk_3818 != 23 && !p->unk_3721 &&
                    p->unk_371c) {
                    actor_set_animation_pair(p, p->id, 0, 23, p->id, 0, 23);
                    p->unk_118->blend94 = p->unk_118->blend98 = 30.0f;
                    p->unk_11c->blend94 = p->unk_11c->blend98 = 30.0f;
                }
            }
        }
        actor_apply_run_table_velocity(p);
        return;
    case 3:
        if (p->timer) {
            delta = (unsigned short)(p->unk_3850.low - p->rotation_y);
            if (delta & 0x8000)
                delta |= 0xffff0000;
            p->rotation_y = delta / p->timer + p->rotation_y;
            p->velocity.x = math_sin_angle16(p->unk_3850.word) * 4.0f;
            p->velocity.z = math_cos_angle16(p->unk_3850.word) * 4.0f;
            --p->timer;
            return;
        } else if (actor_stick_held(p)) {
            p->unk_3850.word =
                (unsigned short)(player_camera_headings[p->id].angle + actor_stick_heading(p));
            delta = (unsigned short)(p->unk_3850.low - p->rotation_y);
            if (delta & 0x8000)
                delta |= 0xffff0000;
            if (!p->frame) {
                if (delta <= -1820) {
                    p->rotation_y -= 1820;
                    if ((unsigned short)p->unk_3818 != 786) {
                        actor_set_animation_pair(p, -1, 3, 18, -1, 3, 18);
                        render = p->unk_118;
                        render->blend98 = 5.0f;
                        render->blend94 = 5.0f;
                        render = p->unk_11c;
                        render->blend98 = 5.0f;
                        render->blend94 = 5.0f;
                        player_sfx_play(p->id, 91);
                        p->index = rand() % 40 + 40;
                    }
                } else if (delta >= 1820) {
                    p->rotation_y += 1820;
                    if ((unsigned short)p->unk_3818 != 785) {
                        actor_set_animation_pair(p, -1, 3, 17, -1, 3, 17);
                        render = p->unk_118;
                        render->blend98 = 5.0f;
                        render->blend94 = 5.0f;
                        render = p->unk_11c;
                        render->blend98 = 5.0f;
                        render->blend94 = 5.0f;
                        player_sfx_play(p->id, 91);
                        p->index = rand() % 40 + 40;
                    }
                } else {
                    p->rotation_y += delta / 2;
                    if ((unsigned short)p->unk_3818 != 930) {
                        actor_set_animation_pair(p, -1, 3, 162, -1, 3, 162);
                        render = p->unk_118;
                        render->blend98 = 5.0f;
                        render->blend94 = 5.0f;
                        render = p->unk_11c;
                        render->blend98 = 5.0f;
                        render->blend94 = 5.0f;
                        p->index = rand() % 40 + 40;
                    }
                }
                if (p->index && --p->index <= 0) {
                    player_sfx_play(p->id, 91);
                    p->index = rand() % 40 + 40;
                }
            } else {
                if (delta <= -1820)
                    p->rotation_y -= 1820;
                else if (delta >= 1820)
                    p->rotation_y += 1820;
                else
                    p->rotation_y += delta / 2;
            }
        }
        actor_apply_run_table_velocity(p);
        return;
    case 5:
        if (p->timer) {
            delta = (unsigned short)(p->unk_3850.low - p->rotation_y);
            if (delta & 0x8000)
                delta |= 0xffff0000;
            p->rotation_y = delta / p->timer + p->rotation_y;
            p->velocity.x = math_sin_angle16(p->unk_3850.word) * 4.0f;
            p->velocity.z = math_cos_angle16(p->unk_3850.word) * 4.0f;
            --p->timer;
            return;
        } else if (actor_stick_held(p)) {
            p->unk_3850.word =
                (unsigned short)(player_camera_headings[p->id].angle + actor_stick_heading(p));
            limit = 910;
            delta = (unsigned short)(p->unk_3850.low - p->rotation_y);
            if (delta & 0x8000)
                delta |= 0xffff0000;
            if (delta <= -limit) {
                p->rotation_y -= limit;
                if ((unsigned short)p->unk_3818 != 961) {
                    actor_set_animation_pair(p, -1, 3, 193, -1, 3, 193);
                    p->unk_118->blend94 = p->unk_118->blend98 = 30.0f;
                    p->unk_11c->blend94 = p->unk_11c->blend98 = 30.0f;
                    player_sfx_play(p->id, 100);
                    p->index = rand() % 40 + 40;
                }
            } else if (delta >= limit) {
                p->rotation_y += limit;
                if ((unsigned short)p->unk_3818 != 962) {
                    actor_set_animation_pair(p, -1, 3, 194, -1, 3, 194);
                    p->unk_118->blend94 = p->unk_118->blend98 = 30.0f;
                    p->unk_11c->blend94 = p->unk_11c->blend98 = 30.0f;
                    player_sfx_play(p->id, 100);
                    p->index = rand() % 40 + 40;
                }
            } else {
                p->rotation_y += delta / 2;
                if ((unsigned short)p->unk_3818 != 959) {
                    actor_set_animation_pair(p, -1, 3, 191, -1, 3, 191);
                    p->unk_118->blend94 = p->unk_118->blend98 = 30.0f;
                    p->unk_11c->blend94 = p->unk_11c->blend98 = 30.0f;
                    p->index = rand() % 40 + 40;
                }
            }
            if (p->index && --p->index <= 0) {
                player_sfx_play(p->id, 100);
                p->index = rand() % 40 + 40;
            }
        }
        actor_apply_run_table_velocity(p);
        return;
    case 6:
        if (p->timer) {
            delta = (unsigned short)(p->unk_3850.low - p->rotation_y);
            if (delta & 0x8000)
                delta |= 0xffff0000;
            p->rotation_y = delta / p->timer + p->rotation_y;
            p->velocity.x = math_sin_angle16(p->unk_3850.word) * 4.0f;
            p->velocity.z = math_cos_angle16(p->unk_3850.word) * 4.0f;
            --p->timer;
            return;
        } else if (actor_stick_held(p)) {
            p->unk_3850.word =
                (unsigned short)(player_camera_headings[p->id].angle + actor_stick_heading(p));
            limit = 910;
            delta = (unsigned short)(p->unk_3850.low - p->rotation_y);
            if (delta & 0x8000)
                delta |= 0xffff0000;
            if (delta <= -limit)
                p->rotation_y -= limit;
            else if (delta >= limit)
                p->rotation_y += limit;
            else
                p->rotation_y += delta / 2;
        }
        actor_apply_run_table_velocity(p);
        return;
    }
}


void actor_step_idle_ground(CanonSound_Obj *p)
{
    int result;

    if (actor_consume_lock_release(p)) {
        p->unk_3717 = 0;
        p->unk_3718 = 0;
        actor_set_action(p, 0, 0);
        return;
    }
    switch (p->unk_371d) {
    default:
        if (actor_resolve_attack_command(p)) {
            if (actor_dispatch_context_action(p, 0))
                return;
        }
        goto done;
    case 3:
    case 5:
    case 6:
        if (actor_resolve_attack_command(p)) {
            if (actor_dispatch_context_action(p, 0))
                return;
        }
        break;
    }
done:
    if (actor_button_100_pressed(p)) {
        p->unk_3717 = 4;
        p->unk_3718 = 0;
        actor_set_action(p, 4, 0);
        return;
    }
    if (actor_stick_held(p)) {
        actor_enter_knockback_state(p);
        return;
    }
    if ((result = actor_landing_check(p, 1, 0)) != 0) {
        if (result == 2) {
            p->unk_3717 = 6;
            p->unk_3718 = 0;
            actor_set_action(p, 6, 0);
            return;
        }
    } else {
        p->unk_3717 = 5;
        p->unk_3718 = 7;
        actor_set_action(p, 5, 7);
        return;
    }
}

void actor_step_run_ground(CanonSound_Obj *p)
{
    int interaction, result;
    if (actor_consume_lock_release(p)) {
        p->unk_3717 = 3;
        p->unk_3718 = 0;
        actor_set_action(p, 3, 0);
        return;
    }
    if (actor_resolve_attack_command(p)) {
        if (actor_dispatch_context_action(p, 0))
            return;
    }
    if ((interaction = actor_check_target_dash_direction(p)) != 0) {
        actor_apply_special_grab_action(p, interaction);
        return;
    }
    if (actor_button_100_pressed(p)) {
        p->unk_3717 = 5;
        p->unk_3718 = 2;
        actor_set_action(p, 5, 2);
        return;
    }
    if (!actor_stick_held(p)) {
        p->rotation_y = p->unk_3850.word;
        p->unk_3717 = 0;
        p->unk_3718 = 0;
        actor_set_action(p, 0, 0);
        return;
    }
    if ((result = actor_landing_check(p, 1, 0)) != 0) {
        if (result == 2) {
            p->unk_3717 = 6;
            p->unk_3718 = 0;
            actor_set_action(p, 6, 0);
            return;
        }
    } else {
        p->unk_3717 = 5;
        p->unk_3718 = 7;
        actor_set_action(p, 5, 7);
        return;
    }
}

void actor_step_jump_startup(CanonSound_Obj *p)
{
    if (actor_apply_respawn_mode(p))
        return;
    if ((unsigned short)p->input & 0x100) {
        if (++p->timer < 4)
            return;
    }
    p->unk_3717 = 5;
    p->unk_3718 = 0;
    actor_set_action(p, 5, 0);
}
void actor_step_airborne_state(CanonSound_Obj *p)
{
    int ground, character;
    signed char count;

    if (actor_consume_lock_release(p)) {
        p->accel.y = p->unk_37a0;
        actor_play_slot_animation(p, 9);
    }
    if (actor_apply_respawn_mode(p))
        return;
    switch (p->unk_371d) {
    default:
        if (!(p->velocity.y > 0.0f) && (ground = actor_landing_check(p, 0, 0)) != 0) {
            p->unk_3724 = 0;
            if (ground == 2 || !actor_stick_held(p)) {
                p->unk_3717 = 6;
                p->unk_3718 = 0;
                actor_set_action(p, 6, 0);
                return;
            }
            actor_spawn_landing_surface_effect(p);
            actor_enter_knockback_state(p);
            return;
        } else {
            if (actor_resolve_attack_command(p) && p->unk_3724 < 3) {
                if (actor_dispatch_context_action(p, 2)) {
                    ++p->unk_3724;
                    return;
                }
            }
            if (actor_try_acquire_link_target(p)) {
                p->unk_3717 = 44;
                p->unk_3718 = 0;
                actor_set_action(p, 44, 0);
                return;
            }
            if (!(p->unk_3721) && (p->unk_389c) == 120) {
                ++(p->unk_38a2);
                if (!p->unk_38dc) {
                    if (p->unk_38a2 > 40) {
                        if (((p->unk_430) & 0x100) || ((p->unk_38df) != 0 && (p->unk_38df) < 10)) {
                            (p->unk_38df) = 0;
                            actor_play_slot_animation(p, 6);
                            player_sfx_play_footstep_variant((p->id), 1);
                            (p->timer) = 4;
                            (p->subphase) = 1;
                            (p->unk_16) = 1;
                            (p->unk_38a2) = 0;
                            ++(p->unk_38dc);
                            return;
                        }
                    }
                } else if (p->unk_38dc < 4 && p->unk_38a2 > 30) {
                    if (((p->unk_430) & 0x100) || ((p->unk_38df) != 0 && (p->unk_38df) < 10)) {
                        (p->unk_38df) = 0;
                        actor_play_slot_animation(p, 6);
                        player_sfx_play_footstep_variant((p->id), 1);
                        (p->timer) = 4;
                        (p->subphase) = 1;
                        (p->unk_16) = 1;
                        (p->unk_38a2) = 0;
                        ++(p->unk_38dc);
                        return;
                    }
                }
            }
            character = (p->variant);
            if (character != 0 && character != 6 && (p->unk_389c) != 74 &&
                (character != 14 || !(p->unk_371c)))
                return;
            if (!(!p->unk_3721 &&
                  (p->position.y - p->unk_3788 > 100.0f || p->position.y - p->unk_168 > 100.0f) &&
                  (p->unk_430 & 0x100)))
                return;
            count = (p->unk_3725);
            if (!count || (p->unk_389c == 74 && count < 2) ||
                (p->variant == 14 && p->unk_371c && count < 2) ||
                ((p->variant == 0 || p->variant == 6) && p->unk_389c == 74 && count < 3)) {
                switch (p->variant) {
                case 0:
                case 6:
                    actor_set_animation_pair(p, p->id, 0, 20, p->id, 0, 20);
                    break;
                default:
                    actor_play_slot_animation(p, 6);
                    break;
                }
                player_sfx_play_footstep_variant(p->id, 1);
                p->unk_38df = 0;
                p->timer = 4;
                ++p->unk_3725;
                p->unk_37c0 = 0.0f;
                p->subphase = 1;
                p->unk_16 = 0;
                if (p->variant == 0 && p->unk_371c)
                    effect_owner_pulse_envelope_spawn(p, 2);
                return;
            }
            return;
        }
    case 2:
        if (!(p->velocity.y < 0.0f))
            return;
        if ((ground = actor_landing_check(p, 0, 0)) == 0)
            return;
        p->unk_3724 = 0;
        if (ground != 2)
            p->unk_371d = 0;
        p->unk_3717 = 6;
        p->unk_3718 = 0;
        actor_set_action(p, 6, 0);
        return;
    case 3:
    case 5:
    case 6:
        if (p->velocity.y < 0.0f && (ground = actor_landing_check(p, 0, 0)) != 0) {
            p->unk_3717 = 6;
            p->unk_3718 = 0;
            actor_set_action(p, 6, 0);
            return;
        }
        if (actor_resolve_attack_command(p)) {
            if (actor_dispatch_context_action(p, 0))
                return;
        }
        return;
    }
}

void actor_airborne_subphase_noop(void)
{
}

void actor_dispatch_airborne_subphase(CanonSound_Obj *p)
{
    switch (p->subphase) {
    case 0:
        actor_step_airborne_state(p);
        return;
    case 1:
        actor_airborne_subphase_noop();
        return;
    }
}
