/* @unit 0c06a264-0c06ada4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_camera.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
/* Approach the saved capture point, then snap to it beside the held target and start the contact animation;
   plus the periodic and closing capture effects, the held-capture states and the airborne capture exit. */
typedef ModelBlend Model;
typedef struct Actor Actor;
struct Actor {
    signed char tag, player, kind, type;
    char pad4[0x15 - 4];
    signed char phase;
    char pad16[0x1b - 0x16];
    signed char effect_on;
    short timer, timer2, timer3, timer4;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[0x4c - 0x40];
    Vec3 velocity, acceleration;
    char pad64[0xa8 - 0x64];
    unsigned char visible;
    char padA9[0x118 - 0xa9];
    Model *models[2];
    char pad120[0x160 - 0x120];
    float health;
    char pad164[0x168 - 0x164];
    float ground_y;
    char pad16c[0x41c - 0x16c];
    signed char owner_slot;
    char pad41d[0x420 - 0x41d];
    short charges;
    char pad422[0x430 - 0x422];
    unsigned short buttons;
    char pad432[0x3717 - 0x432];
    signed char next_state, next_sub;
    char pad3719[0x3721 - 0x3719];
    signed char capture_slot;
    char pad3722[0x372c - 0x3722];
    signed char fall_sub;
    char pad372d[0x374a - 0x372d];
    unsigned char guard;
    signed char busy;
    char pad374c;
    signed char stones;
    char pad374e[0x3756 - 0x374e];
    unsigned char invuln;
    char pad3757[0x375d - 0x3757];
    unsigned char hidden;
    char pad375e[0x376c - 0x375e];
    Actor *held;
    char pad3770[0x3790 - 0x3770];
    float approach_speed;
    char pad3794[0x37c4 - 0x3794];
    Vec3 point;
    char pad37d0[0x37dc - 0x37d0];
    Vec3 restore;
    char pad37e8[0x382e - 0x37e8];
    short hit_count;
    short hold_time;
    char pad3832[0x3850 - 0x3832];
    int stick_angle;
    char pad3854[0x3938 - 0x3854];
};
typedef struct {
    int yaw;
    char pad4[0x3938 - 4];
} PlayerYaw;
extern PlayerYaw player_table_yaw[];
extern signed char boss_player_index;
typedef CameraHeading AngleEntry;
extern AngleEntry player_camera_headings[];
extern float stage_fall_out_y;
extern GameState game_state;
extern int actor_get_held_item_anchor_position(Actor *, Vec3 *);
extern int vec_heading_toward(Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void item_enter_state(Actor *, int, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern int actor_select_held_item_attack(Actor *);
extern void actor_set_action(Actor *, int, int);
extern int collision_region_find_by_kind(Actor *, int);
extern int actor_stick_held(Actor *);
extern int actor_stick_heading(Actor *);
extern void vib_actor_start_pattern(Actor *, int);
extern void item_enter_state_seven(Actor *, int, int);
extern int actor_landing_check(Actor *, int, int);
extern void actor_release_held_item_flagged(Actor *);
extern int actor_heading_to_target(Actor *);
extern void actor_release_held_stones(Actor *, int, int);
extern void effect_spawn_player_particle_pair(Actor *, int);
extern void player_sfx_play(int, int);
extern void actor_play_slot_animation(Actor *, int);

void actor_capture_approach_step(Actor *e)
{
    long delta;
    int angle;
    e->busy = 1;
    actor_get_held_item_anchor_position(e, &e->point);
    if ((e->velocity.y < 0.0f) && (!(e->position.y > (e->point.y + 50.0f)))) {
        actor_get_held_item_anchor_position(e, &e->point);
        if (e->held->type == 4) {
            e->position.x = e->point.x - (math_sin_angle16(e->heading) * 100.0f);
            e->position.z = e->point.z - (math_cos_angle16(e->heading) * 100.0f);
            e->position.y = e->point.y;
        } else {
            e->position.x = e->point.x;
            e->position.z = e->point.z;
            e->position.y = e->point.y + 50.0f;
        }
        e->timer = 0;
        e->timer2 = 0;
        e->timer3 = 0;
        e->timer4 = 0;
        e->effect_on = 0;
        e->heading = e->held->heading;
        actor_set_animation_pair(e, -1, 2, 35, -1, 2, 35);
        item_enter_state(e->held, 5, e->player);
        e->hold_time = 240;
        e->busy = 1;
        e->phase++;
        return;
    }
    {
        angle = vec_heading_toward(&e->position, &e->point);
        e->velocity.x = -(math_sin_angle16(angle) * e->approach_speed);
        e->velocity.z = -(math_cos_angle16(angle) * e->approach_speed);
        if (e->held->type == 4)
            delta = (unsigned short)(e->heading - player_table_yaw[boss_player_index].yaw);
        else
            delta = (unsigned short)(e->heading - e->held->heading);
        if (0x8000 & delta)
            delta |= 0xffff0000;
        e->heading += delta / e->timer;
    }
}

void actor_capture_pulse_effect(Actor *e)
{
    register GameState *g = &game_state;
    if ((g->frame % 14) == 0) {
        if (g->stage == 0)
            audio_send_indexed_command_pair(0x51, &e->position);
        else
            audio_send_indexed_command_pair(0x4d, &e->position);
        e->effect_on = 1;
    }
}

void actor_capture_close_effect(Actor *e)
{
    if (e->effect_on) {
        if (!game_state.stage)
            audio_send_indexed_command_pair(0x52, &e->position);
        else
            audio_send_indexed_command_pair(0x4e, &e->position);
        e->effect_on = 0;
    }
}

void actor_capture_hold_step(Actor *e)
{
    int v;
    int region;
    long delta;
    Vec3 pos;
    e->busy = 1;
    if (actor_select_held_item_attack(e)) {
        e->next_state = 26;
        e->next_sub = 0;
        actor_set_action(e, 26, 0);
        return;
    }
    if ((v = e->buttons) & 0x100 || v & 0x80 ||
        (region = collision_region_find_by_kind(e, 2)) != 0 || (!e->timer2 && !e->held->charges) ||
        (e->held->type == 4 && e->timer3 >= 3) ||
        (e->held->type == 4 && e->timer4 >= 300 && !e->timer)) {
        if (game_state.stage == 0 && game_state.position_set == 0 && e->held->type == 1) {
            if (e->position.x > 0.0f)
                e->heading = 0x4000;
            else
                e->heading = 0xc000;
        }
        switch (e->held->type) {
        default:
            e->velocity.y = 30.0f;
            e->acceleration.y = -2.5f;
            e->velocity.x = -(math_sin_angle16(e->heading) * 5.0f);
            e->velocity.z = -(math_cos_angle16(e->heading) * 5.0f);
            e->acceleration.x = e->acceleration.z = 0.0f;
            break;
        case 4:
            e->velocity.y = 34.0f;
            e->acceleration.y = -2.0f;
            e->velocity.x = -(math_sin_angle16(e->heading) * 15.0f);
            e->velocity.z = -(math_cos_angle16(e->heading) * 15.0f);
            e->acceleration.x = e->acceleration.z = 0.0f;
            break;
        }
        e->busy = 1;
        e->position.y += 50.0f;
        actor_set_animation_pair(e, e->player, 0, 8, e->player, 0, 8);
        actor_capture_close_effect(e);
        e->capture_slot = 0;
        e->phase++;
        return;
    }
    switch (e->held->type) {
    case 0:
    case 1:
    case 3:
    case 2:
        if (actor_stick_held(e)) {
            e->stick_angle =
                (unsigned short)(player_camera_headings[e->player].angle + actor_stick_heading(e));
            delta = (unsigned short)(e->stick_angle - e->heading);
            if (0x8000 & delta)
                delta |= 0xffff0000;
            if (delta <= -364) {
                e->heading -= 364;
                actor_capture_pulse_effect(e);
            } else if (delta >= 364) {
                e->heading += 364;
                actor_capture_pulse_effect(e);
            } else
                e->heading += delta / 2;
            if (game_state.frame % 20 == 0)
                vib_actor_start_pattern(e, 32);
        } else
            actor_capture_close_effect(e);
        break;
    case 4:
        e->heading = player_table_yaw[boss_player_index].yaw;
        break;
    }
    switch (e->held->type) {
    case 0:
    case 1:
    case 3:
    default:
        if (e->timer) {
            if (--e->timer == 0) {
                actor_set_animation_pair(e, -1, 2, 35, -1, 2, 35);
                e->models[0]->blend94 = e->models[0]->blend98 = 10.0f;
                e->models[1]->blend94 = e->models[1]->blend98 = 10.0f;
            }
        }
        if (!e->timer2) {
            if ((e->buttons & 0x200) && e->held->charges) {
                item_enter_state_seven(e->held, e->player, 0);
                vib_actor_start_pattern(e, 33);
                actor_set_animation_pair(e, -1, 2, 36, -1, 2, 36);
                e->timer = 8;
                if (++e->timer3 < 3)
                    e->timer2 = 10;
                else
                    e->timer2 = 45;
                e->timer4 = 30;
            }
        } else
            e->timer2--;
        if (e->timer4-- == 0) {
            e->timer4 = e->timer3 = 0;
        }
        actor_get_held_item_anchor_position(e, &pos);
        e->position.x = pos.x - math_sin_angle16(e->heading) * 30.0f;
        e->position.z = pos.z - math_cos_angle16(e->heading) * 30.0f;
        e->position.y = pos.y + 50.0f;
        break;
    case 2:
        if (e->timer) {
            if (--e->timer == 0) {
                actor_set_animation_pair(e, -1, 2, 35, -1, 2, 35);
                e->models[0]->blend94 = e->models[0]->blend98 = 10.0f;
                e->models[1]->blend94 = e->models[1]->blend98 = 10.0f;
            }
        }
        if (!e->timer2) {
            if (!e->timer3) {
                if ((e->buttons & 0x200) && e->held->charges) {
                    item_enter_state_seven(e->held, e->player, 0);
                    vib_actor_start_pattern(e, 33);
                    actor_set_animation_pair(e, -1, 2, 36, -1, 2, 36);
                    e->timer = 8;
                    e->timer2 = 5;
                    e->timer3 = 2;
                    e->held->charges--;
                    audio_send_indexed_command_pair(70, &e->position);
                }
            } else if (e->held->charges) {
                item_enter_state_seven(e->held, e->player, 0);
                actor_set_animation_pair(e, -1, 2, 36, -1, 2, 36);
                e->timer = 8;
                e->timer2 = 5;
                e->timer3--;
                e->held->charges--;
            } else
                e->timer3 = 0;
        } else
            e->timer2--;
        actor_get_held_item_anchor_position(e, &pos);
        e->position.x = pos.x - math_sin_angle16(e->heading) * 30.0f;
        e->position.z = pos.z - math_cos_angle16(e->heading) * 30.0f;
        e->position.y = pos.y + 50.0f;
        break;
    case 4:
        if (e->timer) {
            if (--e->timer == 0) {
                actor_set_animation_pair(e, -1, 2, 35, -1, 2, 35);
                e->models[0]->blend94 = e->models[0]->blend98 = 10.0f;
                e->models[1]->blend94 = e->models[1]->blend98 = 10.0f;
            }
        }
        if (!e->timer2) {
            if ((e->buttons & 0x200) && e->held->charges) {
                item_enter_state_seven(e->held, e->player, 0);
                vib_actor_start_pattern(e, 33);
                actor_set_animation_pair(e, -1, 2, 36, -1, 2, 36);
                e->timer = 80;
                e->timer2 = 120;
                e->timer3++;
                e->held->charges--;
                audio_send_indexed_command_pair(70, &e->position);
            }
        } else
            e->timer2--;
        e->timer4++;
        actor_get_held_item_anchor_position(e, &pos);
        e->position.x = pos.x - math_sin_angle16(e->heading) * 100.0f;
        e->position.z = pos.z - math_cos_angle16(e->heading) * 100.0f;
        e->position.y = pos.y;
        break;
    }
}

void actor_capture_exit_landing_step(Actor *e)
{
    int landed;
    if (e->velocity.y < 0.0f && (landed = actor_landing_check(e, 0, 0)) != 0) {
        actor_release_held_item_flagged(e);
        e->next_state = 6;
        e->next_sub = 0;
        actor_set_action(e, 6, 0);
    }
}

void actor_capture_state_update(Actor *e)
{
    Actor *h = e->held;
    if ((!h || h->owner_slot != e->capture_slot) && e->phase != 2) {
        e->next_state = 64;
        e->next_sub = 0;
        actor_set_action(e, 64, 0);
        return;
    }
    switch (e->phase) {
    case 0:
        actor_capture_approach_step(e);
        break;
    case 1:
        actor_capture_hold_step(e);
        break;
    case 2:
        actor_capture_exit_landing_step(e);
        break;
    }
}

void actor_capture_noop_a(void)
{
}

void actor_capture_noop_b(void)
{
}

void actor_capture_aim_step(Actor *e)
{
    switch (e->phase) {
    case 0:
        e->heading = actor_heading_to_target(e);
        break;
    case 1:
        break;
    }
}

void actor_respawn_state_update(Actor *e)
{
    int landed;
    switch (e->phase) {
    case 0:
        e->invuln = 1;
        e->visible = 0;
        e->hit_count = 0;
        e->guard = 60;
        e->hidden = 1;
        if (--e->timer > 0)
            break;
        if (e->ground_y < stage_fall_out_y) {
            actor_set_action(e, 22, 0);
            break;
        }
        e->position = e->restore;
        e->position.y = e->ground_y + -1.0f;
        e->hidden = 0;
        e->timer = 120;
        if (e->stones < 3)
            actor_release_held_stones(e, 3, 2);
        effect_spawn_player_particle_pair(e, 1);
        player_sfx_play(e->player, 49);
        e->phase++;
        break;
    case 1:
        e->guard = 60;
        e->invuln = 1;
        e->visible = 0;
        if (--e->timer > 0)
            break;
        e->invuln = 60;
        if (e->health) {
            e->next_state = 64;
            e->next_sub = 0;
            actor_set_action(e, 64, 0);
        } else {
            e->next_state = 14;
            e->next_sub = e->fall_sub;
            actor_set_action(e, 14, e->fall_sub);
        }
        break;
    case 2:
        if (e->velocity.y < 0.0f && (landed = actor_landing_check(e, 0, 0)) != 0) {
            e->invuln = 60;
            e->guard = 60;
            e->hit_count = 0;
            actor_play_slot_animation(e, 8);
            e->phase++;
        }
        break;
    case 3:
        break;
    case 4:
        e->hit_count = 0;
        e->guard = 60;
        e->hidden = 1;
        break;
    }
}
