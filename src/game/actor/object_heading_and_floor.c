/* @unit 0c16d304-0c16dd24 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
#include "ps2_actor.h"
/* GamePlayer-following stage object: state transitions by player distance/state and timer, heading and fall helpers,
   and the wait and follow state handlers that use them. */
typedef struct Timer {
    short flags, timer;
} Timer;
typedef struct Object {
    char pad0;
    signed char player, subtype;
    char pad3[17];
    signed char mode, state, phase, subphase;
    char pad24[4];
    short life;
    char pad30[2];
    short timer;
    char pad34[6];
    Vec3 position;
    struct {
        int x, y, z;
    } rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 acceleration;
    char pad64[298 - 100];
    short masks[3];
    char pad304[1];
    signed char contact;
    char pad306[1052 - 306];
    Timer timing;
} Object;
extern GamePlayer player_table[];
extern StageControl stage_control;
extern void collision_body_config_set(Object *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void object_destroy_and_unlink(Object *);
extern const Vec3 object_yaw_depth_point;
extern float vector3_point_distance(Vec3 *, Vec3 *);
extern void matrix_load_extension_identity(void);
extern void matrix_rotate_xz_by_angle(int);
extern void matrix_transform_point_xyz(Vec3 *, Vec3 *);
extern int math_atan2_angle16(float, float);
extern int collision_body_rising(Object *);
extern int collision_regions_facing_max_top_y(Object *, float *, int, int, int);
extern void anim_channel_start_animation(Object *, int, int, int, int);
extern unsigned char anim_channels_update_playback(Object *);
extern void anim_apply_root_motion_delta(Object *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void actor_select_default_animation(Object *, int);
extern void player_sfx_play_at(int, int, Vec3 *);

int object_finish_zero_timer(Object *p)
{
    Timer *timing = &p->timing;
    if (!timing->timer) {
        p->state = 4;
        p->phase = 0;
        p->subphase = 0;
        timing->timer = p->subtype ? 180 : 180;
        return 1;
    }
    return 0;
}

int object_transition_near_player(Object *p)
{
    GamePlayer *player = &player_table[p->player];
    if (vector3_point_distance(&p->position, &player->position) < (p->subtype ? 100.0f : 100.0f)) {
        p->state = 1;
        p->phase = 0;
        p->subphase = 0;
        return 1;
    }
    return 0;
}

int object_transition_far_player(Object *p)
{
    GamePlayer *player = &player_table[p->player];
    if (vector3_point_distance(&p->position, &player->position) > (p->subtype ? 300.0f : 300.0f)) {
        p->state = 2;
        p->phase = 0;
        p->subphase = 0;
        return 1;
    }
    return 0;
}

int object_transition_player_state_five(Object *p)
{
    GamePlayer *player = &player_table[p->player];
    if (player->action == 5) {
        p->state = 3;
        p->phase = 0;
        p->subphase = 0;
        return 1;
    }
    return 0;
}

void object_get_yaw_depth_point(Object *p, float amount, Vec3 *out)
{
    Vec3 point;
    point = object_yaw_depth_point;
    point.z = amount;
    matrix_load_extension_identity();
    matrix_rotate_xz_by_angle(p->rotation.y);
    matrix_transform_point_xyz(&point, out);
}

void object_turn_toward_point(Object *p, Vec3 *target)
{
    Vec3 d;
    int angle;
    d.x = target->x - p->position.x;
    d.y = target->y - p->position.y;
    d.z = target->z - p->position.z;
    if (d.z == 0.0f)
        d.z = 1e-6f;
    angle = math_atan2_angle16(d.x, d.z) & 0xffff;
    if (angle - p->rotation.y > 0x8000)
        angle -= 0x10000;
    if (angle - p->rotation.y < -0x8000)
        angle += 0x10000;
    p->rotation.y += (angle - p->rotation.y) / 10;
}

void object_integrate_fall_speed(Object *p)
{
    if (collision_body_rising(p))
        p->velocity.y = 0.0f;
    if (-10.0f > p->velocity.y)
        p->velocity.y = -10.0f;
    p->acceleration.y = -2.0f;
    p->position.y += p->velocity.y;
    p->velocity.y += p->acceleration.y;
}

float object_probe_floor_height(Object *p, float height)
{
    float floor_y = p->position.y;
    if (collision_regions_facing_max_top_y(p, &floor_y, 240, p->rotation.y, 0x8000)) {
        if (p->position.y + height > floor_y)
            return floor_y;
    }
    return -1.0f;
}

void object_idle_near_player_tick(Object *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        anim_channel_start_animation(p, 0, -1, 7, 3);
        p->velocity.x = p->velocity.z = 0.0f;
    }
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    object_transition_far_player(p);
    object_transition_player_state_five(p);
    object_finish_zero_timer(p);
    object_integrate_fall_speed(p);
}

void object_follow_player_tick(Object *p)
{
    Vec3 step;
    float floor_y;
    switch (p->phase) {
    case 0:
        p->phase++;
        anim_channel_start_animation(p, 0, -1, 7, 5);
    case 1:
        anim_channels_update_playback(p);
        anim_apply_root_motion_delta(p);
        object_transition_near_player(p);
        object_transition_player_state_five(p);
        object_finish_zero_timer(p);
        object_turn_toward_point(p, &player_table[p->player].position);
        object_get_yaw_depth_point(p, 10.0f, &step);
        p->velocity.x = step.x;
        p->velocity.z = step.z;
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        if ((floor_y = object_probe_floor_height(p, 60.0f)) != -1.0f) {
            if (20.0f > floor_y - p->position.y) {
                p->position.y = floor_y;
            } else {
                p->state = 3;
                p->phase = 0;
                p->subphase = 0;
                p->velocity.y = floor_y - p->position.y;
                object_get_yaw_depth_point(p, 2.0f, &step);
                p->velocity.x = step.x;
                p->velocity.z = step.z;
            }
        }
        object_integrate_fall_speed(p);
        break;
    default:
        p->state = 1;
        p->phase = 0;
        break;
    }
}

void object_hop_land_tick(Object *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->subphase = 0;
        anim_channel_start_animation(p, 0, -1, 7, 6);
        p->velocity.y = 20.0f;
        p->acceleration.y = -1.0f;
    case 1:
        switch (p->subphase) {
        case 0:
            if (anim_channels_update_playback(p)) {
                p->subphase++;
                anim_channel_start_animation(p, 0, -1, 7, 7);
            }
            anim_apply_root_motion_delta(p);
            break;
        case 1:
            anim_channels_update_playback(p);
            anim_apply_root_motion_delta(p);
            if (collision_body_rising(p)) {
                p->velocity.y = 0.0f;
                p->subphase++;
                anim_channel_start_animation(p, 0, -1, 7, 8);
            }
            break;
        case 2:
            if (anim_channels_update_playback(p))
                p->phase++;
            break;
        }
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        break;
    default:
        p->state = 2;
        p->phase = 0;
        break;
    }
}

void object_lunge_attack_tick(Object *p)
{
    Vec3 step;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->subphase = 0;
        anim_channel_start_animation(p, 0, -1, 7, 4);
        p->timer = 60;
    case 1:
        switch (p->subphase) {
        case 0:
            anim_channels_update_playback(p);
            anim_apply_root_motion_delta(p);
            object_turn_toward_point(p, &player_table[p->player].aim);
            if (--p->timer <= 0) {
                p->subphase++;
                anim_channel_start_animation(p, 0, -1, 7, 6);
            }
            break;
        case 1:
            if (anim_channels_update_playback(p)) {
                p->subphase++;
                anim_channel_start_animation(p, 0, -1, 7, 7);
                object_get_yaw_depth_point(p, p->subtype ? 20.0f : 40.0f, &step);
                p->velocity.x = step.x;
                p->velocity.z = step.z;
                p->timer = 20;
                actor_select_default_animation(p, p->subtype ? 143 : 120);
                p->masks[0] = ~(1 << p->player);
                player_sfx_play_at(p->player, 85, &p->position);
            }
            anim_apply_root_motion_delta(p);
            break;
        case 2:
            if (p->contact) {
                p->velocity.x = p->velocity.z = 0.0f;
                p->masks[0] = 0;
            }
            if (--p->timer <= 0) {
                p->subphase++;
                anim_channel_start_animation(p, 0, -1, 7, 8);
                p->masks[0] = 0;
            }
            anim_channels_update_playback(p);
            vector3_add_in_place(&p->position, &p->velocity);
            vector3_add_in_place(&p->velocity, &p->acceleration);
            break;
        case 3:
            if (anim_channels_update_playback(p))
                p->phase++;
            anim_apply_root_motion_delta(p);
            break;
        }
        break;
    default:
        p->state = 2;
        p->phase = 0;
        break;
    }
}

void object_anim9_10_sequence_tick(Object *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        anim_channel_start_animation(p, 0, -1, 7, 9);
    case 1:
        if (anim_channels_update_playback(p)) {
            p->phase++;
            anim_channel_start_animation(p, 0, -1, 7, 10);
        }
        anim_apply_root_motion_delta(p);
        break;
    case 2:
        if (anim_channels_update_playback(p))
            p->phase++;
        anim_apply_root_motion_delta(p);
        break;
    default:
        p->state = 1;
        p->phase = 0;
        break;
    }
}

void object_anim3_once_tick(Object *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        anim_channel_start_animation(p, 0, -1, 7, 3);
    case 1:
        if (anim_channels_update_playback(p))
            p->phase++;
        anim_apply_root_motion_delta(p);
        break;
    default:
        p->state = 1;
        p->phase = 0;
        break;
    }
}

void object_anim3_once_alt_tick(Object *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        anim_channel_start_animation(p, 0, -1, 7, 3);
    case 1:
        if (anim_channels_update_playback(p))
            p->phase++;
        anim_apply_root_motion_delta(p);
        break;
    default:
        p->state = 1;
        p->phase = 0;
        break;
    }
}

/* 1 unless the object is above the stage floor height and the stage is not frozen. */
int object_below_stage_floor_check(Object *p)
{
    if (!(p->position.y > stage_control.camera_a))
        return 1;
    if (stage_control.busy)
        return 1;
    return 0;
}

/* Counts the life timer down; 1 once it runs out or the owning player's vitality is no longer positive. */
int object_life_expired_check(Object *p)
{
    GamePlayer *player = &player_table[p->player];
    if (--p->life <= 0 || !(player->health > 0.0f))
        return 1;
    return 0;
}

/* Top-level update: runs the sub-state handler, refreshes the collision box, despawns or starts the shrink fade. */
void object_player_follower_tick(Object *p)
{
    Timer *timing = &p->timing;
    switch (p->mode) {
    case 0:
        p->mode++;
        p->state = 0;
        p->life = p->subtype ? 1080 : 1080;
    case 1:
        if (timing->timer)
            timing->timer--;
        switch (p->state) {
        case 1:
            object_idle_near_player_tick(p);
            break;
        case 2:
            object_follow_player_tick(p);
            break;
        case 3:
            object_hop_land_tick(p);
            break;
        case 4:
            object_lunge_attack_tick(p);
            break;
        case 5:
            object_anim9_10_sequence_tick(p);
            break;
        case 6:
            object_anim3_once_tick(p);
            break;
        case 0:
        default:
            object_anim3_once_alt_tick(p);
            break;
        }
        collision_body_config_set(p, 3, 59, 0, 64, p->masks[0], 0, 240);
        if (object_below_stage_floor_check(p))
            p->mode = 99;
        else if (object_life_expired_check(p))
            p->mode++;
        break;
    case 2:
        p->scale.y += 0.05f;
        p->scale.z -= 0.1f;
        if (!(p->scale.z > 0.0f)) {
            p->scale.z = 0.0f;
            p->mode++;
        }
        p->scale.x = p->scale.z;
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
