/* @unit 0c072c6c-0c0733b0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* After the animation ends, launch upward along a clamped pitch toward the target height. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase;
    char pad16[6];
    short timer, timer1e, timer20, recover;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[0x3780 - 0x120];
    float range;
    char pad3784[0x3790 - 0x3784];
    float rise;
    char pad3794[0x37a0 - 0x3794];
    float fall_gravity;
    char pad37a4[0x37c8 - 0x37a4];
    float saved_accel_y;
    char pad37cc[0x380c - 0x37cc];
    Vec3 target;
} Actor;
typedef struct PlayerSlot {
    char *actor;
    char pad[0x3938 - 4];
} PlayerSlot;
extern PlayerSlot player_table_node2[];
extern int anim_channels_update_playback(void *);
extern int math_atan_angle16(float);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void matrix_extract_origin_thunk(char *, Vec3 *);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern void actor_select_player_animation(Actor *, int);

extern int actor_landing_check(void *, int, int);
extern void actor_set_action(void *, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void actor_return_to_neutral(void *);
extern int collision_body_rising(Actor *);
extern void actor_integrate_fall_height(Actor *);
void actor_launch_pitched_upward(Actor *p)
{
    float range;
    unsigned short angle;
    if ((unsigned char)anim_channels_update_playback(p)) {
        range = p->range;
        if (range >= 200.0f)
            range = 200.0f;
        if (range == 0.0f)
            range = 0.01f;
        p->rise = p->position.y - p->target.y + -50.0f;
        angle = math_atan_angle16(p->rise / range);
        angle += 0x4000;
        p->pitch = angle;
        if (p->pitch < 0x638e)
            p->pitch = 0x638e;
        p->velocity.y = math_cos_angle16(p->pitch) * 25.0f;
        p->rise = math_sin_angle16(p->pitch) * 25.0f;
        p->velocity.x = math_sin_angle16(p->heading) * p->rise;
        p->velocity.z = math_cos_angle16(p->heading) * p->rise;
        p->acceleration.y = p->acceleration.x = p->acceleration.z = 0.0f;
        matrix_extract_origin_thunk(player_table_node2[p->player].actor + 40, &p->position);
        actor_set_animation_pair(p, -1, 2, 29, -1, 2, 29);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        anim_channels_update_playback(p);
        actor_select_player_animation(p, 56);
        p->timer = 40;
        p->recover = 2;
        p->phase++;
    }
}

#define RESET_SCALES(p)                                                               \
    {                                                                                 \
        (p)->models[0]->blend9c = (p)->models[0]->blenda0 = (p)->models[1]->blend9c = \
            (p)->models[1]->blenda0 = 1.0f;                                           \
        (p)->models[0]->blend94 = (p)->models[1]->blend94 = (p)->models[0]->blend98 = \
            (p)->models[1]->blend98 = 1.0f;                                           \
    }
#define ANIMATE(p, group, frame) \
    actor_set_animation_pair((p), (p)->player, (group), (frame), (p)->player, (group), (frame))
void actor_tick_pitched_fall_transition(Actor *p)
{
    int result;
    anim_channels_update_playback(p);
    if ((result = actor_landing_check(p, 0, 0)) != 0) {
        if (result != 1) {
            actor_set_action(p, 6, 0);
            return;
        }
        p->spin = 0;
        p->pitch = 0;
        p->velocity.y = 0.0f;
        p->acceleration.y = p->fall_gravity;
        switch (p->kind) {
        case 1:
            ANIMATE(p, 2, 19);
            break;
        case 2:
            ANIMATE(p, 2, 22);
            break;
        case 3:
            ANIMATE(p, 2, 21);
            break;
        case 8:
            ANIMATE(p, 2, 28);
            break;
        case 5:
            ANIMATE(p, 2, 15);
            break;
        case 10:
        case 14:
            ANIMATE(p, 2, 16);
            break;
        case 11:
            ANIMATE(p, 2, 9);
            break;
        case 15:
            ANIMATE(p, 2, 16);
            break;
        default:
            ANIMATE(p, 2, 8);
            break;
        }
        RESET_SCALES(p);
        p->phase = 3;
        return;
    }
    if (--p->timer == 0) {
        p->velocity.x = -(math_sin_angle16(p->heading) * 2.8f);
        p->velocity.z = -(math_cos_angle16(p->heading) * 2.8f);
        p->acceleration.y = -2.0f;
        p->spin = 0;
        p->pitch = 0;
        ANIMATE(p, 0, 9);
        RESET_SCALES(p);
        p->phase++;
    }
    vector3_add_in_place(&p->position, &p->velocity);
}

void actor_tick_pitched_descent(Actor *p)
{
    anim_channels_update_playback(p);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        actor_set_action(p, 6, 0);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_tick_pitched_land_recover(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    if (p->kind != 8)
        vector3_add_in_place(&p->position, &p->velocity);
    actor_integrate_fall_height(p);
}

void actor_pitched_launch_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_launch_pitched_upward(p);
        break;
    case 1:
        actor_tick_pitched_fall_transition(p);
        break;
    case 2:
        actor_tick_pitched_descent(p);
        break;
    case 3:
        actor_tick_pitched_land_recover(p);
        break;
    }
}

void actor_start_pitched_launch(Actor *p)
{
    float g = -2.0f;
    if (collision_body_rising(p)) {
        actor_set_animation_pair(p, -1, 3, 220, -1, 3, 220);
        p->acceleration.z = 0.0f;
        p->acceleration.x = 0.0f;
        p->velocity.y = 0.0f;
        p->acceleration.y = g;
        p->recover = 0;
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 221, -1, 3, 221);
        p->saved_accel_y = p->acceleration.y;
        p->velocity.x /= 3.0f;
        p->velocity.z /= 3.0f;
        p->velocity.y /= 8.0f;
        if (p->acceleration.y > 1.0f)
            p->acceleration.y /= 16.0f;
        else
            p->acceleration.y = g;
        p->timer = 0;
        p->recover = 0;
        p->phase = 1;
    }
}

typedef ModelBlend MotionModel;
typedef struct Object {
    char pad0;
    signed char id, kind;
    char pad3[18];
    signed char phase;
    char pad22[6];
    short armed;
    char pad30[4];
    short counter;
    char pad36[4];
    Vec3 position;
    char pad52[4];
    int angle;
    char pad60[16];
    Vec3 velocity, acceleration;
    char pad100[180];
    MotionModel *model;
    char pad284[0x37c8 - 284];
    float drop_acceleration;
} Object;
void actor_linked_hit_spawn(Object *, int);
int actor_snap_floor_height_ahead(Object *);

void actor_frame_event_motion_tick(Object *p)
{
    register long t13;
    if (((unsigned char)anim_channels_update_playback(p)) != 0) {
        actor_return_to_neutral(p);
        return;
    }
    if (!p->counter) {
        if (p->model->frame >= 11.0f) {
            actor_linked_hit_spawn(p, 4);
            p->counter++;
        }
    }
    actor_snap_floor_height_ahead(p);
    {
        float vertical_velocity;
        if ((vertical_velocity = p->velocity.y) < 0.0f) {
            if ((t13 = actor_landing_check(p, 0, 0)) != 0) {
                p->velocity.y = 0.0f;
                p->acceleration.y = -2.0f;
            }
        }
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_frame_event_drop_land_tick(Object *p)
{
    int landing;
    if ((unsigned char)anim_channels_update_playback(p) != 0 && !p->armed) {
        p->armed++;
        p->acceleration.y = p->drop_acceleration;
    }
    if (!p->counter) {
        if (p->model->frame >= 9.0f) {
            actor_linked_hit_spawn(p, 5);
            p->counter++;
        }
    }
    if (p->velocity.y < 0.0f && (landing = actor_landing_check(p, 0, 0)) != 0) {
        if (landing != 1) {
            actor_set_action(p, 6, 0);
            return;
        }
        actor_set_animation_pair(p, -1, 3, 217, -1, 3, 217);
        p->velocity.y = 0.0f;
        p->acceleration.y = -2.0f;
        p->phase++;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_frame_event_motion_finish_tick(Object *p)
{
    if ((unsigned char)anim_channels_update_playback(p) != 0) {
        actor_return_to_neutral(p);
    }
}

void actor_frame_event_motion_dispatch(Object *p)
{
    switch (p->phase) {
    case 0:
        actor_frame_event_motion_tick(p);
        break;
    case 1:
        actor_frame_event_drop_land_tick(p);
        break;
    case 2:
        actor_frame_event_motion_finish_tick(p);
        break;
    }
}
