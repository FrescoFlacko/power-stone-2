/* @unit 0c115120-0c115d96 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Menu actor (the player record at player_table): mode changes, the per-mode
   initializers and state handlers, and the walk/turn helpers toward the goal point. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char reserved[1];
    signed char player;
    char pad2[18];
    signed char phase, step;
    char pad22[6];
    short count;
    char pad30[10];
    Vec3 position;
    char pad34[4];
    int angle;
    char pad3c[4];
    float scale_x, scale_y, scale_z;
    float speed_x, speed_y, speed_z;
    char pad58[0x118 - 0x58];
    Model *models[2];
    char pad120[0x3715 - 0x120];
    signed char mode, prev;
    char pad3717[0x3850 - 0x3717];
    int turn;
} Actor;
extern Actor player_table;
extern Vec3 menu_actor_goal;
extern Ang3 menu_actor_goal_rotation;
extern Vec3 zero_vector;
extern int menu_actor_mode_four_trigger_frame[1];
extern int menu_actor_mode_four_scale;
extern int menu_actor_mode_six_end_frame[1];
extern float menu_actor_run_params[7];
extern float menu_actor_walk_params[6];
extern void actor_set_matched_animation_pair(Actor *, int, int, int);
extern unsigned char anim_channels_update_playback(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern void heading_step_toward_angle(int *, int, int, int);
extern int math_atan2_angle16(float, float);
extern float vector3_length(Vec3 *);
extern float math_floor(float);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
void menu_actor_enter_mode_one(void);
void menu_actor_enter_mode_two(void);
void menu_actor_enter_mode_three(void);
void menu_actor_enter_mode_four(void);
void menu_actor_enter_mode_five(void);
void menu_actor_enter_mode_six(void);
void menu_actor_enter_mode_seven(void);
void menu_actor_enter_mode_eight(void);
void menu_actor_enter_mode_nine(void);

#define DEG_TO_ANGLE(d) ((int)((d)*65536.0f / 360.0f + 0.5f) & 0xffff)
#define SCALE_MODELS(s, v)                                                         \
    ((s)->models[0]->blend9c = (s)->models[0]->blenda0 = (s)->models[1]->blend9c = \
         (s)->models[1]->blenda0 = (v));                                           \
    ((s)->models[0]->blend94 = (s)->models[1]->blend94 = (s)->models[0]->blend98 = \
         (s)->models[1]->blend98 = (v))

static void dispatch_mode(void);

void menu_actor_set_mode(int mode)
{
    player_table.prev = player_table.mode;
    player_table.mode = mode;
    dispatch_mode();
}

static void dispatch_mode(void)
{
    Actor *s = &player_table;
    switch (s->mode) {
    case 0:
        break;
    case 1:
        switch (s->prev) {
        default:
            menu_actor_enter_mode_one();
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            menu_actor_enter_mode_one();
            break;
        }
        break;
    case 2:
        switch (s->prev) {
        case 1:;
        }
        menu_actor_enter_mode_two();
        break;
    case 3:
        switch (s->prev) {
        default:
            menu_actor_enter_mode_three();
            break;
        case 8:
        case 1:
            menu_actor_enter_mode_three();
            break;
        }
        break;
    case 4:
        switch (s->prev) {
        case 1:;
        }
        menu_actor_enter_mode_four();
        break;
    case 5:
        switch (s->prev) {
        case 1:;
        }
        menu_actor_enter_mode_five();
        break;
    case 6:
        switch (s->prev) {
        case 1:;
        }
        menu_actor_enter_mode_six();
        break;
    case 7:
        switch (s->prev) {
        case 1:;
        }
        menu_actor_enter_mode_seven();
        break;
    case 8:
        switch (s->prev) {
        default:
            menu_actor_enter_mode_eight();
            break;
        case 8:
            if (s->phase >= 2) {
                menu_actor_enter_mode_eight();
                s->models[0]->blend94 = s->models[0]->blend98 = 5.0f;
                s->models[1]->blend94 = s->models[1]->blend98 = 5.0f;
            }
            break;
        }
        break;
    case 9:
        switch (s->prev) {
        default:;
        }
        menu_actor_enter_mode_nine();
        break;
    case 10:
    case 11:
    case 12:
        break;
    }
}

void menu_actor_mode_zero_tick(void)
{
    Actor *s = &player_table;
    switch (s->phase) {
    case 0:
        if (anim_channels_update_playback(s))
            s->phase = 99;
        break;
    case 99:
        s->phase = 0;
        anim_channels_update_playback(s);
        break;
    }
}

void menu_actor_enter_mode_one(void)
{
    Actor *s = &player_table;
    s->phase = 0;
    actor_set_matched_animation_pair(s, s->player, 6, 48);
}

void menu_actor_mode_one_tick(void)
{
    Actor *s = &player_table;
    switch (s->phase) {
    case 0:
        if (anim_channels_update_playback(s)) {
            menu_actor_set_mode(1);
            SCALE_MODELS(s, 1.0f);
        }
        break;
    }
}

void menu_actor_enter_mode_two(void)
{
    Actor *s = &player_table;
    s->phase = 0;
    actor_set_matched_animation_pair(s, s->player, 6, 49);
}

void menu_actor_mode_two_tick(void)
{
    Actor *s = &player_table;
    switch (s->phase) {
    case 0:
        if (anim_channels_update_playback(s))
            menu_actor_set_mode(1);
        break;
    }
}

void menu_actor_enter_mode_three(void)
{
    Actor *s = &player_table;
    s->phase = 0;
    actor_set_matched_animation_pair(s, s->player, 6, 63);
}

void menu_actor_mode_three_tick(void)
{
    Actor *s = &player_table;
    switch (s->phase) {
    case 0:
        if (anim_channels_update_playback(s)) {
            s->phase++;
            actor_set_matched_animation_pair(s, s->player, 6, 53);
        }
        break;
    case 1:
        if (anim_channels_update_playback(s))
            menu_actor_set_mode(1);
        break;
    }
}

void menu_actor_enter_mode_four(void)
{
    Actor *s = &player_table;
    s->phase = 0;
    actor_set_matched_animation_pair(s, s->player, 6, 52);
}

void menu_actor_mode_four_tick(void)
{
    Actor *s = &player_table;
    int frame;
    switch (s->phase) {
    case 0:
        anim_channels_update_playback(s);
        frame = s->models[0]->frame;
        if (frame == menu_actor_mode_four_trigger_frame[0]) {
            s->phase++;
            actor_set_matched_animation_pair(s, s->player, 6, 50);
            s->models[0]->blend94 = s->models[0]->blend98 = menu_actor_mode_four_scale;
            s->models[1]->blend94 = s->models[1]->blend98 = menu_actor_mode_four_scale;
        }
        break;
    case 1:
        if (anim_channels_update_playback(s)) {
            s->phase++;
            actor_set_matched_animation_pair(s, s->player, 6, 51);
        }
        break;
    case 2:
        if (anim_channels_update_playback(s))
            menu_actor_set_mode(1);
        break;
    }
}

void menu_actor_enter_mode_five(void)
{
    Actor *s = &player_table;
    s->phase = 0;
}

void menu_actor_mode_five_tick(void)
{
    Actor *s = &player_table;
    switch (s->phase) {
    case 0:
        if (anim_channels_update_playback(s)) {
            s->phase++;
            actor_set_matched_animation_pair(s, s->player, 6, 55);
        }
        break;
    case 1:
        if (anim_channels_update_playback(s))
            menu_actor_set_mode(1);
        break;
    case 99:
        break;
    }
}

void menu_actor_enter_mode_six(void)
{
    Actor *s = &player_table;
    s->phase = 0;
    actor_set_matched_animation_pair(s, s->player, 6, 54);
}

void menu_actor_mode_six_tick(void)
{
    Actor *s = &player_table;
    int frame;
    switch (s->phase) {
    case 0:
        anim_channels_update_playback(s);
        frame = s->models[0]->frame;
        if (frame > menu_actor_mode_six_end_frame[0]) {
            s->phase++;
            actor_set_matched_animation_pair(s, s->player, 6, 57);
            SCALE_MODELS(s, 1.0f);
        }
        break;
    case 1:
        if (anim_channels_update_playback(s))
            menu_actor_set_mode(1);
        break;
    }
}

void menu_actor_enter_mode_seven(void)
{
    Actor *s = &player_table;
    s->phase = 0;
    actor_set_matched_animation_pair(s, s->player, 6, 56);
}

void menu_actor_steer_toward_goal(Actor *a, float rate)
{
    Vec3 d;
    int heading;
    d = zero_vector;
    d.x = menu_actor_goal.x - a->position.x;
    d.z = menu_actor_goal.z - a->position.z;
    heading = math_atan2_angle16(d.x, d.z);
    heading_step_toward_angle(&a->angle, heading, a->angle, DEG_TO_ANGLE(rate));
}

int menu_actor_within_goal_range(Actor *a, float range)
{
    Vec3 d;
    int near;
    d = zero_vector;
    d.x = menu_actor_goal.x - a->position.x;
    d.z = menu_actor_goal.z - a->position.z;
    if (range > vector3_length(&d))
        return 1;
    return 0;
}

void menu_actor_mode_seven_tick(void)
{
    Actor *s = &player_table;
    Vec3 d;
    float distance, ratio;
    s->count++;
    switch (s->phase) {
    case 0:
        switch (s->step) {
        case 0:
            s->step++;
            s->turn = 0;
        case 1:
            menu_actor_steer_toward_goal(s, menu_actor_run_params[1]);
            if (anim_channels_update_playback(s)) {
                actor_set_matched_animation_pair(s, s->player, 6, 59);
                SCALE_MODELS(s, 1.0f);
                d.x = menu_actor_goal.x - s->position.x;
                d.y = 0.0f;
                d.z = menu_actor_goal.z - s->position.z;
                distance = vector3_length(&d) - menu_actor_run_params[6];
                ratio = math_floor(distance / (menu_actor_run_params[0] * 1.5f));
                if (!(0.1f > ratio) && !(ratio > -0.1f)) {
                    ratio = distance / (menu_actor_run_params[0] * ratio);
                    s->speed_x = ratio;
                    s->speed_z = ratio;
                } else {
                    s->speed_x = 1.5f;
                    s->speed_z = 1.5f;
                }
                s->phase++;
                s->step = 0;
                return;
            }
            anim_apply_root_motion_delta(s);
            break;
        }
        break;
    case 1:
        menu_actor_steer_toward_goal(s, menu_actor_run_params[2]);
        s->position.x += math_sin_angle16(s->angle) * s->speed_x;
        s->position.z += math_cos_angle16(s->angle) * s->speed_z;
        anim_channels_update_playback(s);
        if (menu_actor_within_goal_range(s, 10.0f)) {
            s->phase++;
            s->turn = 0;
        }
        break;
    case 2:
        s->turn += 6;
        heading_step_toward_angle(&s->angle, menu_actor_goal_rotation.y, s->angle, s->turn);
        if (anim_channels_update_playback(s)) {
            if (s->angle == menu_actor_goal_rotation.y) {
                actor_set_matched_animation_pair(s, s->player, 6, 60);
                SCALE_MODELS(s, 1.0f);
                s->phase++;
            }
        }
        break;
    case 3:
        s->turn += 5;
        heading_step_toward_angle(&s->angle, menu_actor_goal_rotation.y, s->angle, s->turn);
        if (anim_channels_update_playback(s))
            s->phase++;
        break;
    case 4:
        heading_step_toward_angle(&s->angle, menu_actor_goal_rotation.y, s->angle, s->turn);
        if (s->angle == menu_actor_goal_rotation.y) {
            menu_actor_set_mode(1);
            SCALE_MODELS(s, 1.0f);
        }
        break;
    }
}

void menu_actor_enter_mode_eight(void)
{
    Actor *s = &player_table;
    s->phase = 0;
    s->count = 0;
    actor_set_matched_animation_pair(s, s->player, 6, 58);
}

void menu_actor_mode_eight_tick(void)
{
    Actor *s = &player_table;
    s->count++;
    switch (s->phase) {
    case 0:
        menu_actor_steer_toward_goal(s, menu_actor_walk_params[1]);
        if (anim_channels_update_playback(s)) {
            s->phase++;
            actor_set_matched_animation_pair(s, s->player, 6, 59);
            SCALE_MODELS(s, 1.0f);
            return;
        }
        anim_apply_root_motion_delta(s);
        break;
    case 1:
        menu_actor_steer_toward_goal(s, menu_actor_walk_params[2]);
        s->position.x += math_sin_angle16(s->angle) * menu_actor_walk_params[0];
        s->position.z += math_cos_angle16(s->angle) * menu_actor_walk_params[0];
        anim_channels_update_playback(s);
        if (menu_actor_within_goal_range(s, 10.0f))
            s->phase++;
        break;
    case 2:
        heading_step_toward_angle(&s->angle, menu_actor_goal_rotation.y, s->angle,
                                  DEG_TO_ANGLE(menu_actor_walk_params[3]));
        if (anim_channels_update_playback(s)) {
            s->phase++;
            actor_set_matched_animation_pair(s, s->player, 6, 60);
            SCALE_MODELS(s, 1.0f);
        }
        break;
    case 3:
        heading_step_toward_angle(&s->angle, menu_actor_goal_rotation.y, s->angle,
                                  DEG_TO_ANGLE(menu_actor_walk_params[4]));
        if (anim_channels_update_playback(s))
            s->phase++;
        break;
    case 4:
        heading_step_toward_angle(&s->angle, menu_actor_goal_rotation.y, s->angle,
                                  DEG_TO_ANGLE(menu_actor_walk_params[5]));
        if (s->angle == menu_actor_goal_rotation.y) {
            menu_actor_set_mode(1);
            s->models[0]->blend94 = s->models[0]->blend98 = 8.0f;
            s->models[1]->blend94 = s->models[1]->blend98 = 8.0f;
        }
        break;
    }
}

void menu_actor_enter_mode_nine(void)
{
    Actor *s = &player_table;
    s->phase = 0;
    s->count = 0;
    actor_set_matched_animation_pair(s, s->player, 6, 58);
}

extern void actor_tick_timeline_events(Actor *);
extern void anim_blend_active_player_poses(void);
extern void anim_compose_all_player_channels(void);
typedef struct {
    char pad[20];
    signed char phase;
} ShopTask;
extern void object_destroy_and_unlink(ShopTask *);

void menu_actor_tick_current_mode(void)
{
    Actor *s = &player_table;

    switch (s->mode) {
    case 1:
        goto mode_zero;
    case 2:
        menu_actor_mode_one_tick();
        break;
    case 3:
        menu_actor_mode_two_tick();
        break;
    case 4:
        menu_actor_mode_three_tick();
        break;
    case 5:
        menu_actor_mode_four_tick();
        break;
    case 6:
        menu_actor_mode_five_tick();
        break;
    case 7:
        menu_actor_mode_six_tick();
        break;
    case 8:
        menu_actor_mode_seven_tick();
        break;
    case 9:
        menu_actor_mode_eight_tick();
        break;
    case 10:
    case 11:
    case 12:
    mode_zero:
        menu_actor_mode_zero_tick();
        break;
    }
    actor_tick_timeline_events(s);
}

void shop_intro_actor_tick(ShopTask *p)
{
    Actor *s = &player_table;
    int i;

    switch (p->phase) {
    case 0:
        p->phase++;
        s->mode = 1;
        s->prev = 1;
        s->scale_x = 1.05f;
        s->scale_y = 1.05f;
        s->scale_z = 1.05f;
        s->position.x = -73.0f;
        s->position.y = 0.0f;
        s->position.z = 128.0f;
        s->angle = 0xd200;
        menu_actor_set_mode(1);
        i = 50;
        do {
            anim_channels_update_playback(s);
            anim_blend_active_player_poses();
            anim_compose_all_player_channels();
        } while (--i);
        if (0U) {
            s->angle = i;
            s->angle = i;
            s->angle = i;
            anim_blend_active_player_poses();
        }
    case 1:
        menu_actor_tick_current_mode();
        anim_blend_active_player_poses();
        anim_compose_all_player_channels();
        return;
    case 99:
        object_destroy_and_unlink(p);
        return;
    }
}
