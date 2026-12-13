/* @unit 0c0c714c-0c0c7a9c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
/* Held-item action states: three staggered part interpolations with a five-frame
 * effect cycle, owner-state checks, and the item 62/63/66/67 effect emitters. */
typedef struct {
    signed char active;
    char pad1[107];
    Vec3 model_position;
    int model_rotation[3];
} Model;
typedef struct {
    signed char active, id;
    char pad2[19];
    signed char phase, stage;
    char pad17[5];
    short timer, frame, delay;
    char pad22[162];
    Model *models[16];
    char pad104[792];
    unsigned char kind;
    char pad41d[2];
    signed char variant;
    short charge;
} Item;
typedef struct {
    char pad0[22];
    signed char tall;
    char pad17[17];
    Vec3 position;
    int rotation[3];
    char pad40[14049];
    unsigned char held_kind;
    char pad3722[74];
    Item *holder;
    char pad3770[28];
    float scale;
    char pad3790[424];
} Player;

typedef struct {
    int word;
} RotWord;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern unsigned int game_frame_counter[];
extern Vec3 item_tracking_shot_path[];
extern float item_tracking_shot_segment_angles[];
extern void player_sfx_play(int, int);
extern int rand(void);
extern int item_owner_grip_lost(Item *);
extern void item_enter_state(Item *, int, int);
extern int item_animation_type_two_complete(Item *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void effect_spawn_path_tracking_shot(int, Vec3 *, int *, int);
extern void swinging_dual_part_projectile_spawn(int, Vec3 *, int *, int);
extern void oscillating_wave_projectile_spawn_series(int, Vec3 *, int *);
extern void effect_spawn_owner_aura_pulse(Item *, int);
extern void effect_spawn_heading_projectile_launcher(int, Vec3 *, int *, int);

void item_tracking_shot_begin(Item *e)
{
    unsigned off;
    signed char enabled;
    e->stage++;
    e->timer = 0;
    e->frame = 0;
    e->delay = 0;
    enabled = 1;
    off = 8;
    do {
        (*((Model **)(((char *)e->models) + off)))->active = enabled;
    } while ((off += 4) < 20);
    player_sfx_play(e->id, 66);
}

void item_tracking_shot_tick(Item *e)
{
    Player *p = &player_table[e->id];
    float scale;
    Vec3 pos;
    int frame, segment, tick;
    e->models[1]->model_rotation[2] += 0x2aab;
    if (game_frame_counter[0] & 1) {
        if ((++e->delay) >= 4)
            e->delay = 0;
        e->models[5]->active = 1;
        e->models[5]->model_rotation[2] = rand() % 65536;
    } else
        e->models[5]->active = 0;
    if ((++e->timer) >= 20)
        e->timer = 0;
    {
        frame = e->timer;
        segment = frame / 4;
        tick = frame % 4;
        e->models[2]->model_position.x =
            item_tracking_shot_path[segment].x +
            ((((&item_tracking_shot_path[segment])[1].x - item_tracking_shot_path[segment].x) /
              4.0f) *
             ((float)tick));
        e->models[2]->model_position.y =
            item_tracking_shot_path[segment].y +
            ((((&item_tracking_shot_path[segment])[1].y - item_tracking_shot_path[segment].y) /
              4.0f) *
             ((float)tick));
        e->models[2]->model_position.z =
            item_tracking_shot_path[segment].z +
            ((((&item_tracking_shot_path[segment])[1].z - item_tracking_shot_path[segment].z) /
              4.0f) *
             ((float)tick));
        ((RotWord *)&e->models[2]->model_rotation[0])->word =
            ((int)((((item_tracking_shot_segment_angles[segment] +
                      ((((&item_tracking_shot_segment_angles[segment])[1] -
                         item_tracking_shot_segment_angles[segment]) /
                        4.0f) *
                       ((float)tick))) *
                     65536.0f) /
                    360.0f) +
                   0.5f)) &
            0xffff;
    }
    {
        frame = (e->timer + 7) % 20;
        segment = frame / 4;
        tick = frame % 4;
        e->models[3]->model_position.x =
            item_tracking_shot_path[segment].x +
            ((((&item_tracking_shot_path[segment])[1].x - item_tracking_shot_path[segment].x) /
              4.0f) *
             ((float)tick));
        e->models[3]->model_position.y =
            item_tracking_shot_path[segment].y +
            ((((&item_tracking_shot_path[segment])[1].y - item_tracking_shot_path[segment].y) /
              4.0f) *
             ((float)tick));
        e->models[3]->model_position.z =
            item_tracking_shot_path[segment].z +
            ((((&item_tracking_shot_path[segment])[1].z - item_tracking_shot_path[segment].z) /
              4.0f) *
             ((float)tick));
        ((RotWord *)&e->models[3]->model_rotation[0])->word =
            ((int)((((item_tracking_shot_segment_angles[segment] +
                      ((((&item_tracking_shot_segment_angles[segment])[1] -
                         item_tracking_shot_segment_angles[segment]) /
                        4.0f) *
                       ((float)tick))) *
                     65536.0f) /
                    360.0f) +
                   0.5f)) &
            0xffff;
    }
    {
        frame = (e->timer + 14) % 20;
        segment = frame / 4;
        tick = frame % 4;
        e->models[4]->model_position.x =
            item_tracking_shot_path[segment].x +
            ((((&item_tracking_shot_path[segment])[1].x - item_tracking_shot_path[segment].x) /
              4.0f) *
             ((float)tick));
        e->models[4]->model_position.y =
            item_tracking_shot_path[segment].y +
            ((((&item_tracking_shot_path[segment])[1].y - item_tracking_shot_path[segment].y) /
              4.0f) *
             ((float)tick));
        e->models[4]->model_position.z =
            item_tracking_shot_path[segment].z +
            ((((&item_tracking_shot_path[segment])[1].z - item_tracking_shot_path[segment].z) /
              4.0f) *
             ((float)tick));
        ((RotWord *)&e->models[4]->model_rotation[0])->word =
            ((int)((((item_tracking_shot_segment_angles[segment] +
                      ((((&item_tracking_shot_segment_angles[segment])[1] -
                         item_tracking_shot_segment_angles[segment]) /
                        4.0f) *
                       ((float)tick))) *
                     65536.0f) /
                    360.0f) +
                   0.5f)) &
            0xffff;
    }
    if (!e->frame) {
        scale = p->scale;
        pos = p->position;
        pos.x += scale * (math_sin_angle16(p->rotation[1]) * 185.0f -
                          math_sin_angle16(p->rotation[1] + 0x4000) * 13.0f);
        pos.z += scale * (math_cos_angle16(p->rotation[1]) * 185.0f -
                          math_cos_angle16(p->rotation[1] + 0x4000) * 13.0f);
        if (p->tall == 0)
            pos.y += 80.0f * scale;
        else
            pos.y += 92.0f * scale;
        effect_spawn_path_tracking_shot(e->id, &pos, p->rotation, 5);
        if (item_animation_type_two_complete(e)) {
            item_enter_state(e, 6, e->id);
            return;
        }
    }
    if ((++e->frame) >= 5)
        e->frame = 0;
}

void item_tracking_shot_dispatch(Item *e)
{
    Player *p = &player_table[e->id];
    if (item_owner_grip_lost(e)) {
        item_enter_state(e, 6, e->id);
        return;
    }
    switch (e->stage) {
    case 0:
        item_tracking_shot_begin(e);
        break;
    case 1:
        item_tracking_shot_tick(e);
        break;
    }
    p->holder = e;
}

void item_held_kind_confirm(Item *e)
{
    Player *p = &player_table[e->id];
    if (p->held_kind != e->kind) {
        item_enter_state(e, 6, e->id);
        return;
    }
    item_enter_state(e, 5, e->id);
    p->holder = e;
}

void item_swing_projectile_states(Item *e)
{
    Player *p = &player_table[e->id];
    Vec3 pos;
    int frame, segment, tick;
    Vec3 *row;
    float *angle;
    if (item_owner_grip_lost(e)) {
        item_enter_state(e, 6, e->id);
        return;
    }
    switch (e->phase) {
    case 0:
        item_animation_type_two_complete(e);
        switch (e->kind) {
        case 66:
            pos = p->position;
            pos.x += 80.0f * (math_sin_angle16(p->rotation[1]) * p->scale);
            pos.y += 100.0f * p->scale;
            pos.z += 80.0f * (math_cos_angle16(p->rotation[1]) * p->scale);
            swinging_dual_part_projectile_spawn(e->id, &pos, p->rotation, 0);
            player_sfx_play(e->id, 103);
            e->timer = 20;
            e->frame = 0;
            e->phase++;
            break;
        case 67:
            pos = p->position;
            pos.x += 80.0f * (math_sin_angle16(p->rotation[1]) * p->scale);
            pos.y += 115.0f * p->scale;
            pos.z += 80.0f * (math_cos_angle16(p->rotation[1]) * p->scale);
            oscillating_wave_projectile_spawn_series(e->id, &pos, p->rotation);
            player_sfx_play(e->id, 112);
            item_enter_state(e, 5, e->id);
            break;
        }
        break;
    case 1:
        if ((e->timer % 3) == 0) {
            pos = p->position;
            pos.x += 80.0f * (math_sin_angle16(p->rotation[1]) * p->scale);
            pos.y += 100.0f * p->scale;
            pos.z += 80.0f * (math_cos_angle16(p->rotation[1]) * p->scale);
            if (!e->frame) {
                swinging_dual_part_projectile_spawn(e->id, &pos, p->rotation, 1);
                e->frame++;
            } else
                swinging_dual_part_projectile_spawn(e->id, &pos, p->rotation, 0);
        }
        if ((--e->timer) <= 0)
            item_enter_state(e, 5, e->id);
        break;
    }
    p->holder = e;
}

void item_burst_fire_states(Item *e)
{
    Player *p = &player_table[e->id];
    Vec3 pos;
    int frame, segment, tick;
    Vec3 *row;
    float *angle;
    switch (e->phase) {
    case 0:
        switch (e->kind) {
        case 62:
            effect_spawn_owner_aura_pulse(e, e->variant);
            player_sfx_play(e->id, 80);
            break;
        case 63:
            pos = p->position;
            pos.x += 100.0f * (math_sin_angle16(p->rotation[1]) * p->scale);
            pos.y += 140.0f * p->scale;
            pos.z += 100.0f * (math_cos_angle16(p->rotation[1]) * p->scale);
            effect_spawn_heading_projectile_launcher(e->id, &pos, p->rotation, 1);
            player_sfx_play(e->id, 83);
            e->timer = 5;
            e->frame = 6;
            break;
        }
        item_animation_type_two_complete(e);
        e->phase++;
        break;
    case 1:
        if (item_owner_grip_lost(e)) {
            if (!(e->charge > 0))
                item_enter_state(e, 6, e->id);
            else
                item_enter_state(e, 5, e->id);
            return;
        }
        if (e->kind == 63) {
            if ((--e->frame) <= 0) {
                e->frame = 6;
                pos = p->position;
                pos.x += 100.0f * (math_sin_angle16(p->rotation[1]) * p->scale);
                pos.y += 140.0f * p->scale;
                pos.z += 100.0f * (math_cos_angle16(p->rotation[1]) * p->scale);
                effect_spawn_heading_projectile_launcher(e->id, &pos, p->rotation, 0);
                if ((--e->timer) == 0)
                    item_enter_state(e, 5, e->id);
            }
        }
        break;
    }
    p->holder = e;
}
