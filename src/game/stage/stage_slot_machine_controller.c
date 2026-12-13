/* @unit 0c0e1080-0c0e1b20 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    char pad[128];
    int angle;
} RotPart;
typedef struct {
    char pad[27];
    signed char timer;
    char rest[168];
    RotPart *parts[16];
} RotActor;
typedef struct {
    char pad[22];
    signed char mode;
    char more[277];
    short mask;
    char skip[3];
    unsigned char byte305, byte306;
} State;
extern int stage_slot_reel_spin_steps[];
void audio_send_indexed_command_pair(int, int);
void stage_model_control_reset(int actor)
{
    State *p = (State *)actor;
    p->mode = p->byte305 = p->byte306 = 0;
    p->mask = -241;
}
int stage_model_control_is_done(int actor)
{
    if (*(signed char *)(actor + 306))
        return 1;
    return 0;
}
void stage_model_parts_rotate(RotActor *p, int first, int last)
{
    int i;
    for (i = first; i <= last; i++) {
        p->parts[i]->angle = p->parts[i]->angle - stage_slot_reel_spin_steps[i];
    }
    p->timer++;
    if ((p->timer & 31) == 0)
        audio_send_indexed_command_pair(85, (int)p + 40);
}
typedef struct {
    char pad0[6];
    short mask;
    char pad8[16];
    float sx, sy, sz;
    char pad36[76];
    float spin;
    char pad116[12];
    int angle;
} Part;
typedef struct {
    char pad0[24];
    signed char pick;
    char pad25[3];
    short step;
    short timers[3];
    char pad36[136];
    short mask;
    char pad174[6];
    float sx, sy, sz;
    char pad192[4];
    Part *parts[8];
} Obj;
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);

#define WOBBLE(n)                                                                              \
    if (f <= n && l >= n && o->timers[n] > 0) {                                                \
        Part *part;                                                                            \
        o->timers[n]--;                                                                        \
        part = o->parts[n];                                                                    \
        part->spin =                                                                           \
            (float)o->timers[n] / 30.0f * math_sin_angle16((short)o->timers[n] << 13) * 30.0f; \
    }

void stage_slot_reels_wobble_tick(Obj *o, int first, int last)
{
    int f = first, l = last;
    WOBBLE(0)
    WOBBLE(1)
    WOBBLE(2)
}

void stage_slot_reel_snap_target(Obj *o, int idx, int base, int extra)
{
    Part *part = o->parts[idx];
    int b = base;
    int turn = 0x10000;
    int u = part->angle;
    int diff, d;
    u = (unsigned short)u;
    diff = u - b;
    if (u >= b)
        d = b - diff;
    else
        d = diff;
    d += turn;
    if (d / stage_slot_reel_spin_steps[idx] < 10)
        d += turn;
    d += extra << 16;
    o->step = d / stage_slot_reel_spin_steps[idx];
    part->angle = b + o->step * stage_slot_reel_spin_steps[idx];
}

void stage_slot_aura_show_reset(Obj *o)
{
    o->mask |= 0x200;
    o->sx = o->sy = o->sz = 1.0f;
    o->parts[3]->mask |= 0x200;
    o->parts[3]->sx = o->parts[3]->sy = o->parts[3]->sz = 1.0f;
    o->timers[2] = 0;
}

void stage_slot_aura_pulse_tick(Obj *o)
{
    o->timers[2]++;
    o->sx = 0.7f + 0.3f * math_cos_angle16(o->timers[2] << 13);
    o->sy = 0.7f + 0.3f * math_sin_angle16(o->timers[2] << 13);
    o->sz = 0.7f + 0.3f * math_cos_angle16(o->timers[2] << 14);
}

void stage_slot_aura_hide(Obj *o)
{
    o->mask &= 0xfdff;
    o->parts[3]->mask &= 0xfdff;
}

void stage_slot_reels_reset_pick(Obj *o)
{
    o->timers[0] = 0;
    o->timers[1] = 0;
    o->pick = rand() % 4;
}

typedef struct {
    signed char category, bonus, reel[3];
} SlotResult;
typedef struct {
    int delay;
    float z;
    int kind;
} SlotDrop;
typedef struct {
    char pad0[108];
    Vec3 angle;
} SlotPart;
typedef struct {
    char pad0[20];
    signed char phase;
    signed char state;
    signed char result;
    signed char sub;
    signed char pick;
    char pad19[2];
    signed char rotate_timer;
    short timer;
    short drop_index;
    short drop_tick;
    short wobble;
    char pad24[4];
    Vec3 position;
    char pad34[116];
    signed char visible;
    char pada9[3];
    short mask;
    char padae[6];
    float sx, sy, sz;
    char padc0[4];
    SlotPart *parts[8];
    char pade4[72];
    short done;
    short flags;
} SlotMachine;
typedef struct {
    char pad0[21];
    signed char mode;
} RoundState;

extern SlotResult stage_slot_machine_results[];
extern SlotDrop *stage_slot_machine_drop_tables[];
extern int stage_slot_machine_drop_rewards[][8];
extern int stage_slot_machine_drop_types[][6];
extern int stage_slot_machine_part_models[];
extern Vec3 stage_slot_machine_position;
extern Vec3 stage_slot_machine_part_angles[];
extern int stage_slot_reel_angles[];
extern int stage_slot_machine_result_count;
extern signed char stage_item_queue_count;
extern signed char stage_area;
extern int common_model_bank;
extern RoundState *stage_anchor_objects[];

extern void *item_spawn_by_type(int, int, int, Vec3 *, int);
extern void *item_toss_spawn_reward(int, int, Vec3 *, int);
extern int stage_item_pool_pop_queued(void);
extern void stage_slot_enqueue_pending_value(int);
extern void audio_play_default_positioned_effect(int, Vec3 *);
extern int round_stage_selection_enabled(void);
extern void object_destroy_and_unlink(SlotMachine *);
extern void object_attach_pool_d_parts(SlotMachine *, int);
extern int model_bank_bind_single_part(SlotPart *, int, int, int);
extern int round_is_active_stage_three(void);
extern int round_is_stage_three_battle_sub(void);
extern void stage_object_set_state(SlotMachine *, int);
extern void round_request_push(SlotMachine *, Vec3);

void stage_slot_machine_spawn_drop(SlotMachine *p)
{
    SlotDrop *drop = &stage_slot_machine_drop_tables[stage_slot_machine_results[p->result].category]
                                                    [p->drop_index];
    Vec3 pos;
    int handle;
    void *obj;

    p->drop_tick++;
    if (p->drop_tick < drop->delay)
        return;
    pos.x = -1070.0f;
    pos.y = -19230.0f;
    pos.z = drop->z;
    switch (stage_slot_machine_results[p->result].category) {
    case 0:
        if (stage_item_queue_count > 0) {
            handle = stage_item_pool_pop_queued();
            obj = item_spawn_by_type(193, handle, drop->kind, &pos, -1);
            if (!obj)
                stage_slot_enqueue_pending_value(handle);
            else
                audio_play_default_positioned_effect(17, &pos);
        } else if (round_stage_selection_enabled()) {
            item_toss_spawn_reward(stage_slot_machine_drop_rewards[p->pick][p->drop_index],
                                   drop->kind, &pos, 0);
        }
        break;
    case 1:
        item_toss_spawn_reward(stage_slot_machine_drop_rewards[p->pick][p->drop_index], drop->kind,
                               &pos, 0);
        break;
    case 2:
        item_spawn_by_type(stage_slot_machine_drop_types[p->pick][p->drop_index], 0, drop->kind,
                           &pos, -1);
        break;
    case 3:
        item_spawn_by_type(10, 0, drop->kind, &pos, -1);
        break;
    }
    p->drop_index++;
}

void stage_slot_machine_update(SlotMachine *p)
{
    int i;
    SlotPart *part;
    SlotPart *aura;
    Vec3 *src;
    int st;

    if (stage_area != 2) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->phase) {
    case 0:
        p->phase++;
        object_attach_pool_d_parts(p, 4);
        src = stage_slot_machine_part_angles;
        for (i = 0; i < 4; i++) {
            part = p->parts[i];
            model_bank_bind_single_part(part, 0, stage_slot_machine_part_models[i],
                                        common_model_bank);
            part->angle = *src++;
        }
        p->visible = 1;
        p->mask = 15;
        p->sx = p->sy = p->sz = 1.0f;
        p->position = stage_slot_machine_position;
        p->timer = 60;
        p->flags = 0;
        stage_model_control_reset((int)p);
    case 1:
        if (!round_is_active_stage_three())
            return;
        switch (p->state) {
        case 0:
            if (stage_model_control_is_done((int)p)) {
                stage_object_set_state(p, 1);
                p->result = rand() % stage_slot_machine_result_count;
                if (round_is_stage_three_battle_sub() &&
                    stage_slot_machine_results[p->result].category == 2)
                    p->result = stage_slot_machine_result_count - 1;
                if (!round_stage_selection_enabled() &&
                    stage_slot_machine_results[p->result].category == 1)
                    p->result = stage_slot_machine_result_count - 1;
                p->sub = 0;
                p->done = 0;
            } else {
                round_request_push(p, p->position);
            }
            break;
        case 1:
            switch (p->sub) {
            case 0:
                p->sub++;
                p->timer = 15;
                p->rotate_timer = 0;
            case 1:
                stage_model_parts_rotate((RotActor *)p, 0, 0);
                if (--p->timer <= 0) {
                    p->sub++;
                    p->timer = 15;
                }
                break;
            case 2:
                stage_model_parts_rotate((RotActor *)p, 0, 1);
                if (--p->timer <= 0) {
                    stage_object_set_state(p, 2);
                    p->sub = 0;
                    p->timer = 30;
                }
                break;
            }
            break;
        case 2:
            stage_model_parts_rotate((RotActor *)p, 0, 2);
            if (--p->timer <= 0)
                stage_object_set_state(p, 3);
            break;
        case 3:
            switch (p->sub) {
            case 0:
                p->sub++;
                stage_slot_reel_snap_target(
                    (Obj *)p, 0,
                    stage_slot_reel_angles[stage_slot_machine_results[p->result].reel[0]], 0);
                p->wobble = 0;
                p->drop_tick = 0;
                p->drop_index = 0;
            case 1:
                stage_model_parts_rotate((RotActor *)p, 0, 2);
                if (--p->timer <= 0) {
                    stage_slot_reel_snap_target(
                        (Obj *)p, 1,
                        stage_slot_reel_angles[stage_slot_machine_results[p->result].reel[1]], 0);
                    p->drop_index = 30;
                    audio_send_indexed_command_pair(87, (int)&p->position);
                    p->sub++;
                }
                break;
            case 2:
                stage_model_parts_rotate((RotActor *)p, 1, 2);
                stage_slot_reels_wobble_tick((Obj *)p, 0, 0);
                if (--p->timer <= 0) {
                    audio_send_indexed_command_pair(87, (int)&p->position);
                    if (stage_slot_machine_results[p->result].bonus)
                        stage_slot_reel_snap_target(
                            (Obj *)p, 2,
                            stage_slot_reel_angles[stage_slot_machine_results[p->result].reel[2]],
                            2);
                    else
                        stage_slot_reel_snap_target(
                            (Obj *)p, 2,
                            stage_slot_reel_angles[stage_slot_machine_results[p->result].reel[2]],
                            0);
                    p->drop_tick = 30;
                    p->sub++;
                }
                break;
            case 3:
                stage_model_parts_rotate((RotActor *)p, 2, 2);
                stage_slot_reels_wobble_tick((Obj *)p, 0, 1);
                if (--p->timer <= 0) {
                    p->sub++;
                    p->wobble = 30;
                    audio_send_indexed_command_pair(87, (int)&p->position);
                }
                break;
            case 4:
                stage_slot_reels_wobble_tick((Obj *)p, 0, 2);
                if (p->wobble <= 0) {
                    stage_object_set_state(p, 4);
                    p->sub = 0;
                }
                break;
            }
            break;
        case 4:
            switch (p->sub) {
            case 0:
                if (stage_slot_machine_results[p->result].category >= 0) {
                    stage_slot_aura_show_reset((Obj *)p);
                    p->timer = 30;
                } else {
                    p->timer = 10;
                }
                p->sub++;
            case 1:
                if (stage_slot_machine_results[p->result].category >= 0)
                    stage_slot_aura_pulse_tick((Obj *)p);
                if (--p->timer <= 0) {
                    p->sub = 0;
                    if (stage_slot_machine_results[p->result].category < 0) {
                        st = 5;
                        goto set_timed;
                    } else if (stage_slot_machine_results[p->result].category == 4) {
                        st = 7;
                    set_timed:
                        stage_object_set_state(p, st);
                        p->timer = 120;
                    } else {
                        stage_object_set_state(p, 6);
                    }
                }
                break;
            }
            break;
        case 5:
            if (--p->timer <= 0) {
                stage_object_set_state(p, 0);
                stage_model_control_reset((int)p);
            }
            break;
        case 6:
            aura = p->parts[3];
            switch (p->sub) {
            case 0:
                p->sub++;
                p->timer = 50;
                stage_slot_reels_reset_pick((Obj *)p);
            case 1:
                stage_slot_aura_pulse_tick((Obj *)p);
                aura->angle.y += 5.0f;
                p->timer--;
                if (p->timer < 10)
                    stage_slot_machine_spawn_drop(p);
                if (p->timer == 0) {
                    p->sub++;
                    p->timer = 20;
                }
                break;
            case 2:
                stage_slot_aura_pulse_tick((Obj *)p);
                p->timer--;
                stage_slot_machine_spawn_drop(p);
                if (p->timer == 0) {
                    p->sub++;
                    p->timer = 50;
                    stage_slot_aura_hide((Obj *)p);
                }
                break;
            case 3:
                aura->angle.y -= 5.0f;
                p->timer--;
                if (p->timer > 40)
                    stage_slot_machine_spawn_drop(p);
                if (p->timer == 0) {
                    stage_object_set_state(p, 0);
                    stage_model_control_reset((int)p);
                    p->sub = 0;
                }
                break;
            }
            break;
        case 7:
            switch (p->sub) {
            case 0:
                p->sub++;
            case 1:
                stage_slot_aura_pulse_tick((Obj *)p);
                if (stage_anchor_objects[4]->mode == 5) {
                    stage_slot_aura_hide((Obj *)p);
                    p->sub++;
                }
                break;
            case 2:
                if (stage_anchor_objects[4]->mode != 5) {
                    stage_object_set_state(p, 0);
                    stage_model_control_reset((int)p);
                }
                break;
            }
            break;
        }
        break;
    }
}
