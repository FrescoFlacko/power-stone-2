/* @unit 0c079244-0c07ac90 @fill 00:EE -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player; /* 0x01 */
    signed char kind; /* 0x02 */
    char pad_3[18];
    signed char substep; /* 0x15 */
    signed char phase; /* 0x16 */
    signed char step; /* 0x17 */
    char pad_18[4];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    short field_20; /* 0x20 */
    short field_22; /* 0x22 */
    char pad_24[4];
    Vec3 position; /* 0x28 */
    int pitch; /* 0x34 */
    int heading; /* 0x38 */
    int spin; /* 0x3c */
    char pad_40[4];
    float drift; /* 0x44 */
    char pad_48[4];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    EffectPart *nodes[2]; /* 0x118 */
    char pad_120[0x130 - 0x120];
    signed char held; /* 0x130 */
    signed char pending; /* 0x131 */
    char pad_132[0x135 - 0x132];
    signed char b135; /* 0x135 */
    char pad_136[0x160 - 0x136];
    float field_160; /* 0x160 */
    char pad_164[0x168 - 0x164];
    float field_168; /* 0x168 */
    char pad_16c[0x17c - 0x16c];
    float field_17c; /* 0x17c */
    char pad_180[0x418 - 0x180];
    struct {
        char pad[8];
        unsigned char subtype;
    } * item; /* 0x418 */
    unsigned char b41c; /* 0x41c */
    char pad_41d[0x446 - 0x41d];
    signed char flag_446; /* 0x446 */
    signed char flag_447; /* 0x447 */
    char pad_448[0x3715 - 0x448];
    signed char field_3715; /* 0x3715 */
    char pad_3716[0x371a - 0x3716];
    signed char airborne; /* 0x371a */
    char pad_371b;
    signed char field_371c; /* 0x371c */
    char pad_371d[0x3726 - 0x371d];
    signed char field_3726; /* 0x3726 */
    char pad_3727;
    signed char field_3728; /* 0x3728 */
    char pad_3729;
    signed char field_372a; /* 0x372a */
    char pad_372b;
    signed char field_372c; /* 0x372c */
    char pad_372d[0x3739 - 0x372d];
    signed char field_3739; /* 0x3739 */
    char pad_373a;
    signed char field_373b; /* 0x373b */
    char pad_373c;
    signed char field_373d; /* 0x373d */
    signed char field_373e; /* 0x373e */
    signed char field_373f; /* 0x373f */
    char pad_3740[0x3744 - 0x3740];
    signed char counters[3]; /* 0x3744 */
    char pad_3747[0x3749 - 0x3747];
    signed char field_3749; /* 0x3749 */
    signed char field_374a; /* 0x374a */
    signed char active; /* 0x374b */
    char pad_374c[0x3751 - 0x374c];
    signed char field_3751; /* 0x3751 */
    char pad_3752[0x3756 - 0x3752];
    signed char field_3756; /* 0x3756 */
    char pad_3757[0x375a - 0x3757];
    signed char mode_375a; /* 0x375a */
    char pad_375b[0x3774 - 0x375b];
    Actor *carrier; /* 0x3774 */
    char pad_3778[0x378c - 0x3778];
    float field_378c; /* 0x378c */
    char pad_3790[0x37a0 - 0x3790];
    float fall_gravity; /* 0x37a0 */
    char pad_37a4[0x37c0 - 0x37a4];
    float field_37c0; /* 0x37c0 */
    Vec3 anchor; /* 0x37c4 */
    char pad_37d0[0x380c - 0x37d0];
    Vec3 goal; /* 0x380c */
    char pad_3818[0x382a - 0x3818];
    short field_382a; /* 0x382a */
    short field_382c; /* 0x382c */
    short field_382e; /* 0x382e */
    char pad_3830[0x3850 - 0x3830];
    int field_3850; /* 0x3850 */
    char pad_3854[0x3864 - 0x3854];
    int field_3864; /* 0x3864 */
};
typedef struct {
    Actor *actor;
    char pad4[0x3938 - 4];
} OwnerSlot;
extern OwnerSlot player_table_node2[];
extern GamePlayer player_table[];
extern unsigned char anim_channels_update_playback(Actor *);
extern void player_voice_play(Actor *, int);
extern void player_hit_reenter_command_state(GamePlayer *, int);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void effect_spawn_parent_state_model(Actor *);
extern int actor_tick_press_counter(Actor *, signed char *);
extern float vector3_length(Vec3 *);
extern int actor_velocity_heading_angle16(Actor *);
extern int collision_regions_heading_wall_probe(Actor *, float, int, int, int *);
extern void player_env_cue_play_fixed5(int);
extern void effect_spawn_growing_burst(Vec3 *, int);
extern void actor_play_cycled_sound(Actor *);
extern void vib_actor_start_pattern(Actor *, int);
extern void actor_spawn_heavy_landing_effect(Actor *);
extern void actor_clear_valid_unless_subtype32(Actor *);
extern void effect_spawn_pop_shrink(Vec3 *, int);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void actor_hit_compute_launch_velocity(Actor *);
extern int actor_launch_check_landing(Actor *);
extern signed char actor_launch_check_wall_bounce(Actor *);
extern void player_hit_apply_suppressed_damage(Actor *, int, char *);
extern void actor_set_action(Actor *, int, int);
extern int actor_hit_try_tech_recovery(Actor *);
extern void actor_snap_to_ground_shape(Actor *);
extern void camera_slot_start_shake(int, int, int, int, int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void anim_apply_root_motion_delta(Actor *);
extern void actor_end_launch_form(Actor *);
typedef struct {
    float rise, speed, gravity;
} LaunchParams;
extern LaunchParams actor_kind_hop_launch_params[];
extern char *player_hit_row_tables[];
void actor_bounce_land_impact(Actor *);
void actor_landing_enter_snap(Actor *);
void actor_landing_dispatch(Actor *);

extern void particle_effect_spawn_by_kind(Actor *, Vec3 *, int);
extern int actor_landing_check(Actor *, int, int);
extern void actor_return_to_neutral(Actor *);
extern void player_sfx_play(int, int);
extern void smoke_puff_spawn_player_ring(int, Vec3 *);
extern void player_restore_display_state(Actor *);
extern int rand(void);
extern void actor_distance_attachment_spawn(Actor *);
extern void actor_hit_step_knockback_velocity(Actor *, short *);
extern int collision_body_rising(Actor *);
extern void particle_effect_spawn_by_kind(Actor *, Vec3 *, int);
extern float math_sin_angle16(int);
extern Vec3 stage_player_start_points[];
extern float *anim_step_distance_tables[];
extern signed char actor_combo_level_timers[][6];

void actor_ability_dive_strike_begin(Actor *p)
{
    if (collision_body_rising(p)) {
        actor_set_animation_pair(p, -1, 4, 84, -1, 4, 84);
        actor_play_cycled_sound(p);
        p->velocity.y = 0.0f;
        p->acceleration.y = p->fall_gravity;
        p->phase = 4;
    } else {
        actor_hit_compute_launch_velocity(p);
        matrix_extract_origin_thunk(&((Actor *)player_table_node2[p->player].actor)->position,
                                    &p->position);
        actor_set_animation_pair(p, -1, 4, 39, -1, 4, 39);
        p->nodes[0]->scale_x = p->nodes[0]->scale_y = p->nodes[1]->scale_x = p->nodes[1]->scale_y =
            1.0f;
        p->nodes[0]->width = p->nodes[1]->width = p->nodes[0]->height = p->nodes[1]->height = 1.0f;
        p->field_22 = 0;
        p->phase++;
    }
    p->timer = 180;
    p->counters[0] = 28;
    particle_effect_spawn_by_kind(p, &p->position, p->item->subtype == 1 ? 5 : 13);
}

void actor_ability_dive_strike_air_tick(Actor *p)
{
    switch (actor_launch_check_landing(p)) {
    case 1:
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32(p);
        if (p->b135 != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        p->field_372c = 0;
        actor_set_animation_pair(p, -1, 4, 42, -1, 4, 42);
        p->phase++;
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    }
    if (p->velocity.y < 0.0f && !p->field_22) {
        actor_set_animation_pair(p, -1, 4, 41, -1, 4, 41);
        p->nodes[0]->width = p->nodes[0]->height = 8.0f;
        p->nodes[1]->width = p->nodes[1]->height = 8.0f;
        p->field_22++;
    }
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_ability_dive_strike_land_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, -1, 4, 55, -1, 4, 55);
        p->phase++;
    }
}

void actor_ability_dive_strike_drop_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, -1, 4, 84, -1, 4, 84);
        p->phase++;
    }
}

/* Circle while airborne: orbit speed from the part's scale, gravity, land or end the move. */
void actor_tick_airborne_spin(Actor *a)
{
    float speed;
    anim_channels_update_playback(a);
    if (!(a->nodes[0]->scale.z > 7.0f) || !(a->nodes[0]->scale.z < 26.0f)) {
        speed = 1.305f;
    } else {
        speed = 2.61f;
    }
    a->heading = (unsigned short)(a->heading + 504);
    a->position.x += math_sin_angle16(a->heading) * speed;
    a->position.z += math_cos_angle16(a->heading) * speed;
    switch (actor_landing_check(a, 0, 0)) {
    case 1:
        a->velocity.y = 0.0f;
        break;
    case 2:
        actor_landing_enter_snap(a);
        return;
    }
    a->velocity.y += a->fall_gravity;
    a->position.y += a->velocity.y;
    if (--a->timer <= 0)
        goto end_spin;
    if (actor_tick_press_counter(a, a->counters))
        return;
end_spin:
    actor_return_to_neutral(a);
}

void actor_ability_dive_strike_dispatch(Actor *p)
{
    if (p->phase > 0 && p->held)
        return;
    switch (p->phase) {
    case 0:
        actor_ability_dive_strike_begin(p);
        return;
    case 1:
        actor_ability_dive_strike_air_tick(p);
        return;
    case 2:
        actor_ability_dive_strike_land_tick(p);
        return;
    case 3:
        actor_ability_dive_strike_drop_tick(p);
        return;
    case 4:
        actor_tick_airborne_spin(p);
        return;
    }
}

void actor_snap_onto_carrier(Actor *p)
{
    if (p->carrier) {
        if (p->carrier->b41c == 55) {
            p->position = p->carrier->position;
            p->position.y -= 5.0f;
            p->timer = 30;
            particle_effect_spawn_by_kind(p, &p->position, 7);
            p->phase++;
            return;
        }
    }
    actor_return_to_neutral(p);
}

void actor_follow_linked_cue_tick(Actor *actor)
{
    if (actor->carrier) {
        if (actor->carrier->b41c == 55) {
            actor->position = actor->carrier->position;
            actor->position.y -= 5.0f;
        }
    }
    if (--actor->timer <= 0) {
        actor->timer = 10;
        player_sfx_play(actor->player, 89);
        player_voice_play(actor, 4);
        smoke_puff_spawn_player_ring(actor->player, &actor->position);
        actor->phase++;
    }
}

void actor_follow_linked_drift_tick(Actor *actor)
{
    if (actor->carrier) {
        if (actor->carrier->b41c == 55) {
            actor->position = actor->carrier->position;
            actor->position.y -= 5.0f;
        }
    }
    actor->drift *= 0.5f;
    if (--actor->timer <= 0) {
        actor->timer = 60;
        actor->phase++;
    }
}

void actor_carried_warp_drop_tick(Actor *p)
{
    p->field_3756 = 1;
    if (--p->timer <= 0) {
        actor_set_animation_pair(p, -1, 5, 47, -1, 5, 47);
        p->acceleration.x = p->acceleration.z = 0.0f;
        p->velocity.y = p->velocity.x = p->velocity.z = 0.0f;
        p->acceleration.y = -2.0f;
        player_restore_display_state(p);
        p->position = stage_player_start_points[rand() % 4];
        p->position.y += 500.0f;
        p->phase++;
    }
}

void actor_carried_warp_fall_tick(Actor *p)
{
    switch (actor_launch_check_landing(p)) {
    case 1:
        actor_bounce_land_impact(p);
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    }
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_carried_warp_dispatch(Actor *p)
{
    if (p->phase > 0 && p->held)
        return;
    switch (p->phase) {
    case 0:
        actor_snap_onto_carrier(p);
        return;
    case 1:
        actor_follow_linked_cue_tick(p);
        return;
    case 2:
        actor_follow_linked_drift_tick(p);
        return;
    case 3:
        actor_carried_warp_drop_tick(p);
        return;
    case 4:
        actor_carried_warp_fall_tick(p);
        return;
    }
}

void actor_attach_hold_start(Actor *p)
{
    p->phase++;
    p->field_382a = 180;
    p->timer2 = 0;
    actor_distance_attachment_spawn(p);
    p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
        p->acceleration.y = 0.0f;
    p->acceleration.y = -2.0f;
    player_voice_play(p, 63);
    p->counters[2] = 35;
}

void actor_attach_hold_fall_tick(Actor *p)
{
    int landed;
    if (!p->field_382a) {
        player_hit_reenter_command_state(&player_table[p->field_373f], p->player);
        return;
    }
    if (p->velocity.y < 0.0f && (landed = actor_landing_check(p, 0, 0)) != 0) {
        if (landed == 2) {
            actor_landing_enter_snap(p);
            return;
        }
        p->velocity.y = 0.0f;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_attach_hold_dispatch(Actor *p)
{
    p->field_382c = 0;
    p->field_3749 = 2;
    if (p->phase > 0 && p->held)
        return;
    if (p->phase && !actor_tick_press_counter(p, &p->counters[2])) {
        p->field_382a = 0;
        actor_return_to_neutral(p);
        return;
    }
    switch (p->phase) {
    case 0:
        actor_attach_hold_start(p);
        break;
    case 1:
        actor_attach_hold_fall_tick(p);
        break;
    }
}

void actor_attach_angle_start(Actor *p)
{
    actor_distance_attachment_spawn(p);
    p->counters[2] = 30;
    p->timer2 = 0;
    if (p->timer2 <= 0)
        p->timer2 = 1;
    p->field_22 = 0;
    if (p->carrier)
        p->field_3850 = p->field_3864 - (int)((float)p->field_373d * 737280.0f / 360.0f);
    else
        p->field_3850 = p->heading - (int)((float)p->field_373d * 737280.0f / 360.0f);
    p->field_3850 &= 0xffff;
    p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
        p->acceleration.y = 0.0f;
    p->acceleration.y = -2.0f;
    player_voice_play(p, 63);
    p->phase++;
}

void actor_attach_angle_path_tick(Actor *p)
{
    if (!(anim_step_distance_tables[p->field_373e][p->field_22] < 0.0f)) {
        actor_hit_step_knockback_velocity(p, &p->field_22);
    } else {
        p->phase++;
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    }
}

void actor_attach_angle_fall_tick(Actor *p)
{
    int landed;
    if (!p->field_382a) {
        p->field_382a = 0;
        player_hit_reenter_command_state(&player_table[p->field_373f], p->player);
        return;
    }
    if (p->velocity.y < 0.0f && (landed = actor_landing_check(p, 0, 0)) != 0) {
        if (landed == 2) {
            actor_landing_enter_snap(p);
            return;
        }
        p->velocity.y = 0.0f;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_attach_angle_dispatch(Actor *p)
{
    p->field_382c = 0;
    p->field_3749 = 2;
    if (p->phase > 0 && p->held)
        return;
    if (p->phase && !actor_tick_press_counter(p, &p->counters[2])) {
        p->field_382a = 0;
        actor_return_to_neutral(p);
        return;
    }
    switch (p->phase) {
    case 0:
        actor_attach_angle_start(p);
        break;
    case 1:
        actor_attach_angle_path_tick(p);
        break;
    case 2:
        actor_attach_angle_fall_tick(p);
        break;
    }
}

void actor_item_pose_start(Actor *p)
{
    p->timer = actor_combo_level_timers[p->field_373b][p->item->subtype - 1];
    actor_set_animation_pair(p, -1, 4, p->timer, -1, 4, p->timer);
    p->nodes[0]->scale_x = p->nodes[0]->scale_y = p->nodes[1]->scale_x = p->nodes[1]->scale_y =
        1.0f;
    p->nodes[0]->width = p->nodes[1]->width = p->nodes[0]->height = p->nodes[1]->height = 1.0f;
    anim_channels_update_playback(p);
    p->timer = 60;
    p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
        p->acceleration.y = 0.0f;
    p->counters[2] = 25;
    p->phase++;
}

void actor_item_pose_wait_tick(Actor *p)
{
    if (!player_table[p->field_373f].power_change) {
        p->field_382a = 0;
        p->timer = 3;
        p->phase++;
        return;
    }
    if (--p->timer <= 0) {
        p->field_382a = 0;
        player_hit_reenter_command_state(&player_table[p->field_373f], p->player);
    }
}

void actor_item_pose_end_tick(Actor *p)
{
    if (--p->timer <= 0)
        player_hit_reenter_command_state(&player_table[p->field_373f], p->player);
}

void actor_item_pose_dispatch(Actor *p)
{
    if (p->phase > 0 && p->held)
        return;
    if (p->phase && !actor_tick_press_counter(p, &p->counters[2])) {
        p->field_382a = 0;
        actor_return_to_neutral(p);
        return;
    }
    switch (p->phase) {
    case 0:
        actor_item_pose_start(p);
        break;
    case 1:
        actor_item_pose_wait_tick(p);
        break;
    case 2:
        actor_item_pose_end_tick(p);
        break;
    }
}

void actor_spin_drop_start(Actor *a)
{
    actor_set_animation_pair(a, -1, 4, 95, -1, 4, 95);
    a->nodes[0]->scale_x = a->nodes[0]->scale_y = a->nodes[1]->scale_x = a->nodes[1]->scale_y =
        1.0f;
    a->nodes[0]->width = a->nodes[1]->width = a->nodes[0]->height = a->nodes[1]->height = 1.0f;
    anim_channels_update_playback(a);
    player_voice_play(a, 63);
    a->timer = 180;
    a->timer2 = 0;
    a->velocity.x = a->velocity.z = a->velocity.y = a->acceleration.x = a->acceleration.z =
        a->acceleration.y = 0.0f;
    a->acceleration.y = -2.0f;
    a->counters[2] = 35;
    effect_spawn_parent_state_model(a);
    a->phase++;
}

void actor_spin_drop_tick(Actor *a)
{
    if (--a->timer <= 0) {
        a->field_382a = 0;
        a->field_3739 = 0;
        player_hit_reenter_command_state(&player_table[a->field_373f], a->player);
        return;
    }
    if (a->velocity.y < 0.0f && a->field_168 > a->position.y - a->field_378c * 30.0f) {
        a->position.y = a->field_168 + 30.0f * a->field_378c;
        a->velocity.y = 0.0f;
        return;
    }
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
}

void actor_spin_drop_dispatch(Actor *a)
{
    if (a->phase > 0 && a->held)
        return;
    if (a->phase && !actor_tick_press_counter(a, &a->counters[2])) {
        a->field_3739 = 0;
        player_hit_reenter_command_state(&player_table[a->field_373f], a->player);
        return;
    }
    switch (a->phase) {
    case 0:
        actor_spin_drop_start(a);
        break;
    case 1:
        actor_spin_drop_tick(a);
        break;
    }
}

int actor_far_from_anchor(Actor *a)
{
    Vec3 d;
    float distance;
    d.x = a->anchor.x - a->position.x;
    d.y = a->anchor.y - a->position.y;
    d.z = a->anchor.z - a->position.z;
    distance = vector3_length(&d);
    if (distance > 2000.0f)
        return 1;
    return 0;
}

int actor_bounce_reflect_check(Actor *p)
{
    int angle;
    if (collision_regions_heading_wall_probe(p, 0.0f, actor_velocity_heading_angle16(p), 0x4000,
                                             &angle)) {
        p->timer2--;
        player_env_cue_play_fixed5(p->player);
        effect_spawn_growing_burst(&p->position, angle);
        actor_play_cycled_sound(p);
        vib_actor_start_pattern(p, 11);
        switch ((angle + 0x2000) & 0xc000) {
        case 0:
        case 0x8000:
            p->velocity.x *= 1.0f;
            p->velocity.z *= -1.0f;
            break;
        case 0x4000:
        case 0xc000:
            p->velocity.x *= -1.0f;
            p->velocity.z *= 1.0f;
            break;
        }
        return 1;
    }
    if (p->field_17c != 0.0f) {
        p->timer2--;
        p->velocity.y *= -1.0f;
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32(p);
        if (p->b135 != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        return 1;
    }
    return 0;
}

void actor_bounce_float_start(Actor *p)
{
    matrix_extract_origin_thunk(&((Actor *)player_table[p->player].models[2])->position,
                                &p->position);
    actor_hit_compute_launch_velocity(p);
    p->acceleration.y /= 10.0f;
    actor_set_animation_pair(p, -1, 4, 48, -1, 4, 48);
    anim_channels_update_playback(p);
    p->field_372c = 0;
    p->field_3726 = 0;
    p->timer = 120;
    p->timer2 = 3;
    p->anchor = p->position;
    p->phase++;
}

void actor_bounce_float_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (--p->timer <= 0 || (actor_bounce_reflect_check(p) && p->timer2 <= 0) ||
        actor_far_from_anchor(p)) {
        p->acceleration.y = -2.0f;
        p->phase++;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_bounce_drop_tick(Actor *p)
{
    anim_channels_update_playback(p);
    switch (actor_launch_check_landing(p)) {
    case 1:
        actor_bounce_land_impact(p);
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_bounce_float_dispatch(Actor *p)
{
    if (p->phase > 0 && p->held)
        return;
    switch (p->phase) {
    case 0:
        actor_bounce_float_start(p);
        break;
    case 1:
        actor_bounce_float_tick(p);
        break;
    case 2:
        actor_bounce_drop_tick(p);
        break;
    }
}

void actor_kind_hop_start(Actor *p)
{
    p->velocity.y = actor_kind_hop_launch_params[p->kind].rise;
    p->anchor.x = actor_kind_hop_launch_params[p->kind].speed;
    p->velocity.x = math_sin_angle16(p->heading) * p->anchor.x;
    p->velocity.z = math_cos_angle16(p->heading) * p->anchor.x;
    p->acceleration.x = p->acceleration.z = 0.0f;
    p->acceleration.y = actor_kind_hop_launch_params[p->kind].gravity;
    actor_set_animation_pair(p, -1, 5, 33, -1, 5, 33);
    p->timer = 0;
    p->active = 5;
    p->phase++;
}

void actor_kind_hop_tick(Actor *p)
{
    if (actor_launch_check_wall_bounce(p)) {
        player_hit_apply_suppressed_damage(p, p->player, player_hit_row_tables[0] + 400);
        return;
    }
    anim_channels_update_playback(p);
    switch (actor_launch_check_landing(p)) {
    case 1:
        if (p->timer == 0)
            player_hit_apply_suppressed_damage(p, p->player, player_hit_row_tables[0] + 400);
        if (++p->timer >= 2) {
            p->heading = (p->heading + 0xc000) & 0xffff;
            actor_set_action(p, 14, 0);
            return;
        }
        p->velocity.y = 13.0f;
        p->anchor.x = 10.0f;
        p->velocity.x = math_sin_angle16(p->heading) * p->anchor.x;
        p->velocity.z = math_cos_angle16(p->heading) * p->anchor.x;
        break;
    case 2:
        p->heading = (p->heading + 0xc000) & 0xffff;
        actor_landing_enter_snap(p);
        break;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_kind_hop_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_kind_hop_start(p);
        break;
    case 1:
        actor_kind_hop_tick(p);
        break;
    }
}

void actor_landing_anim_start(Actor *p)
{
    if (p->field_372c == 0) {
        actor_set_animation_pair(p, -1, 4, 42, -1, 4, 42);
    } else {
        actor_set_animation_pair(p, -1, 4, 52, -1, 4, 52);
    }
    p->phase++;
}

void actor_landing_anim_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_clear_valid_unless_subtype32(p);
        actor_set_action(p, 14, p->field_372c);
        return;
    }
    if (actor_hit_try_tech_recovery(p))
        return;
}

void actor_ground_snap_anim_start(Actor *p)
{
    actor_set_animation_pair(p, -1, 4, 88, -1, 4, 88);
    actor_snap_to_ground_shape(p);
    p->phase++;
}

void actor_ground_snap_anim_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_clear_valid_unless_subtype32(p);
        p->field_372c = 0;
        actor_set_action(p, 14, p->field_372c);
    }
}

void actor_bounce_land_impact(Actor *p)
{
    camera_slot_start_shake(3, 1, 20, 10, 20, 0);
    actor_spawn_heavy_landing_effect(p);
    actor_clear_valid_unless_subtype32(p);
    if (p->b135 != 2)
        effect_spawn_pop_shrink(&p->position, p->heading);
    p->phase = 0;
    p->field_3739 = 17;
    actor_landing_dispatch(p);
}

void actor_landing_enter_snap(Actor *p)
{
    p->phase = 2;
    p->field_3739 = 17;
    actor_landing_dispatch(p);
}

void actor_landing_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_landing_anim_start(p);
        break;
    case 1:
        actor_landing_anim_tick(p);
        break;
    case 2:
        actor_ground_snap_anim_start(p);
        break;
    case 3:
        actor_ground_snap_anim_tick(p);
        break;
    }
}

/* Item-break drop: counts the hold timer down, then waits for the landing test (1: end animation, 2: finish). */
void actor_hold_drop_wait_tick(Actor *p)
{
    if (p->timer) {
        p->timer--;
        if (p->timer2)
            anim_channels_update_playback(p);
        p->timer2--;
    } else {
        anim_channels_update_playback(p);
        switch (actor_launch_check_landing(p)) {
        case 1:
            actor_set_animation_pair(p, -1, 4, 59, -1, 4, 59);
            p->phase++;
            return;
        case 2:
            actor_clear_valid_unless_subtype32(p);
            actor_set_action(p, 14, 0);
            return;
        }
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
    }
}

/* Plays the end animation and finishes the action when it ends. */
void actor_hold_drop_end_tick(Actor *p)
{
    anim_apply_root_motion_delta(p);
    if (anim_channels_update_playback(p)) {
        actor_clear_valid_unless_subtype32(p);
        actor_set_action(p, 14, 0);
    }
}

/* Item-break drop dispatcher; while in the first phase counts field_20 down or runs actor_hit_try_tech_recovery. */
void actor_hold_drop_dispatch(Actor *p)
{
    p->field_382e = 0;
    p->field_374a = 2;
    switch (p->phase) {
    case 0:
        actor_hold_drop_wait_tick(p);
        break;
    case 1:
        actor_hold_drop_end_tick(p);
        break;
    }
    if (!p->phase) {
        if (!p->field_20) {
            if (actor_hit_try_tech_recovery(p))
                return;
        } else if (--p->field_20 <= 0) {
            p->field_3751 = 0;
        }
    }
}

/* Selects the item-throw animation from the held item's subtype, resets both model scales, faces the owner. */
void actor_subtype_anim_launch_start(Actor *p)
{
    unsigned char animation;
    actor_hit_compute_launch_velocity(p);
    p->field_372c = 0;
    switch (p->item->subtype) {
    case 0:
    default:
        animation = 39;
        break;
    case 1:
        animation = 49;
        p->field_372c = 1;
        break;
    case 2:
        animation = 39;
        p->heading = (unsigned short)(p->heading + 0x8000);
        break;
    case 3:
        animation = 49;
        p->heading = (unsigned short)(p->heading + 0x8000);
        p->field_372c = 1;
        break;
    case 4:
        animation = 40;
        break;
    case 5:
        animation = 24;
        p->heading = (unsigned short)(p->heading + 0x8000);
        break;
    case 6:
        animation = 48;
        break;
    }
    actor_set_animation_pair(p, -1, 4, animation, -1, 4, animation);
    p->nodes[0]->scale_x = p->nodes[0]->scale_y = p->nodes[1]->scale_x = p->nodes[1]->scale_y =
        1.0f;
    p->nodes[0]->width = p->nodes[1]->width = p->nodes[0]->height = p->nodes[1]->height = 1.0f;
    matrix_extract_origin_thunk(&((Actor *)player_table[p->player].models[2])->position,
                                &p->position);
    if (!(p->field_160 > 0.0f) && p->field_371c)
        actor_end_launch_form(p);
    p->step++;
}

/* Waits for the landing test (1: impact, 2: ground snap) while integrating the fall. */
void actor_subtype_anim_fall_tick(Actor *p)
{
    if (actor_launch_check_wall_bounce(p))
        return;
    switch (actor_launch_check_landing(p)) {
    case 1:
        actor_bounce_land_impact(p);
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    }
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

/* Dispatches the two item-throw steps. */
void actor_subtype_anim_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_subtype_anim_launch_start(p);
        break;
    case 1:
        actor_subtype_anim_fall_tick(p);
        break;
    }
}

/* Finishes the action with the stored landing flag. */
void actor_finish_with_landing_flag(Actor *p)
{
    actor_set_action(p, 14, p->field_372c);
}

void actor_pop_launch_start(Actor *p)
{
    actor_set_animation_pair(p, -1, 4, 44, -1, 4, 44);
    p->nodes[0]->scale_x = p->nodes[0]->scale_y = p->nodes[1]->scale_x = p->nodes[1]->scale_y =
        1.0f;
    p->nodes[0]->width = p->nodes[1]->width = p->nodes[0]->height = p->nodes[1]->height = 1.0f;
    camera_slot_start_shake(3, 1, 20, 10, 20, 0);
    actor_hit_compute_launch_velocity(p);
    p->velocity.y = 16.666666f;
    p->acceleration.y = -1.3888888f;
    p->position.y = p->field_168 + -5.0f;
    p->timer = 0;
    p->step++;
}

void actor_pop_launch_tick(Actor *p)
{
    if (!p->timer) {
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32(p);
        if (p->b135 != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        p->timer++;
    }
    if (actor_launch_check_wall_bounce(p))
        return;
    switch (actor_launch_check_landing(p)) {
    case 1:
        p->velocity.x *= 0.5f;
        p->velocity.z *= 0.5f;
        p->velocity.y = 11.6f;
        p->acceleration.y = -0.97f;
        actor_set_animation_pair(p, -1, 4, 52, -1, 4, 52);
        p->step++;
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32(p);
        if (p->b135 != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    }
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

extern int actor_landing_check(Actor *, int, int);

void actor_pop_bounce_fall_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0))
        actor_set_action(p, 14, 1);
}

void actor_pop_launch_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_pop_launch_start(p);
        break;
    case 1:
        actor_pop_launch_tick(p);
        break;
    case 2:
        actor_pop_bounce_fall_tick(p);
        break;
    }
}
