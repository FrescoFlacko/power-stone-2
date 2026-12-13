/* @unit 0c0e9a88-0c0ea298 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
/* Object setup, state handlers, and movement helpers. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define U(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

/* manual: test the three active objects for state 2, stopping at the first match. */
int stage_anchor_trio_any_ready(void);

/* manual: consume a countdown and enable the unit velocity, or finish the object. */
void effect_joint_hit_flash_tick(char *e);

/* manual: this sibling uses the countdown twelve bytes farther into object state. */
void stage_part_countdown_glow_tick(char *e);

/* manual: the original is an unconditional zero-return stub. */

/* manual: the original is a second unconditional zero-return stub. */


extern int item_apply_model_and_clear_masks(char *, int);
extern void stage_piece_notify_and_show_children(char *, int, int);
extern char *object_create_with_initializer(int, int, int);

extern int model_bank_bind_part_origin(char *, int, int, int);
extern void object_destroy_and_unlink(char *);
extern void camera_slots_set_script_limits(int, int, int);
extern void stage_shuffle_player_starts(void);
extern void menu_countdown_digits_tick(char *);
extern int shop_scene_is_first_visit(void);
extern int shop_scene_event_should_trigger(void);
extern void shop_intro_first_visit_update(char *);
extern void shop_intro_event_sequence_update(char *);
extern void shop_intro_return_visit_update(char *);
extern void menu_state_set_stage_three(char *);
extern int rand(void);
typedef Vec3i Triple;
extern Triple stage_progress_lift_offsets[];
extern int common_model_bank;

typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[16];
    float sx, sy, sz;
} Model;
typedef struct Obj {
    char pad0[20];
    signed char phase, step, sub;
    char pad23[5];
    short life, timer, count;
    char pad34[6];
    float x, y, z;
    char pad52[28];
    float vy;
    char pad84[4];
    float hx, hy, hz;
    char pad100[68];
    signed char enabled;
    char pad169[3];
    short flags;
    char pad174[6];
    float scx, scy, scz;
    int model_count;
    Model *models[5];
    char pad216[1052 - 216];
    int angle;
} Obj;
extern StageControl stage_control;
extern signed char stage_area;
extern void audio_send_indexed_command_pair(int, float *);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern float math_cos_angle16(int);
extern void game_spawn_model_object_at_slot(int, int);

/* Steps the fade value of model slot i by d, clamped to [0,1]; hides the model at 0. */
void stage_model_scale_step(Obj *e, int i, float d)
{
    Model *m = e->models[i];
    if (0.0f > d) {
        if (!(m->sz > 0.0f))
            return;
    } else {
        if (!(1.0f > m->sz))
            return;
    }
    if (!((m->sz += d) > 0.0f)) {
        m->sz = 0.0f;
        m->active = 0;
    } else if (!(1.0f > m->sz))
        m->sz = 1.0f;
    m->sx = m->sy = m->sz;
}

/* StageControl-driven model object: follows the stage progress byte through rise, wobble and settle phases. */
#define SLOT(e, o) (*(Model **)((char *)(e) + (o)))
void stage_progress_lift_tick(Obj *e)
{
    int i;
    float amount;
    Model *part;
    int selected;
    Model *tail;
    int s;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->step = 0;
        *(Triple *)&e->hx = *(Triple *)&e->x;
        e->timer = 0;
        e->count = 0;
        e->models[0]->active = 1;
        e->flags = 1;
        for (i = 1; i < e->model_count; i++)
            e->models[i]->flags |= 512;
        e->models[1]->active = 1;
        part = e->models[1];
        part->sx = part->sy = part->sz = 1.0f;
        if (0U) {
            e->y = 1.0f;
            e->y = 1.0f;
        }
    case 1:
        switch (e->step) {
        case 0:
            if (stage_control.subphase >= 14) {
                e->step = 10;
                e->sub = 0;
            } else
                e->step++;
            break;
        case 1:
            e->y = -150.0f;
            if ((s = stage_control.subphase) == 4 && s <= 14) {
                e->step++;
                e->timer = 3;
                game_spawn_model_object_at_slot(0, 600);
            }
            break;
        case 2:
            if (e->timer & 2)
                e->x += 5.0f;
            else
                e->x -= 5.0f;
            if (e->timer & 4)
                e->z += 2.0f;
            else
                e->z -= 2.0f;
            e->timer++;
            if (stage_control.subphase == 5) {
                e->step++;
                e->sub = 0;
                e->x = e->hx;
                e->z = e->hz;
                e->timer = 0;
                e->vy = 3.0f;
                audio_send_indexed_command_pair(64, &e->x);
                e->models[4]->active = 1;
                part = e->models[4];
                part->sz = 0.0f;
                part->sy = 0.0f;
                part->sx = 0.0f;
            }
            break;
        case 3:
            switch (e->sub) {
            case 0:
                e->sub++;
                e->count = 300;
                if (0U)
                    e->count = 2;
            case 1:
                if (--e->count <= 0)
                    e->sub++;
                e->y += 0.75f;
                break;
            case 2:
                e->y += 3.0f;
                break;
            }
            e->timer++;
            e->timer &= 63;
            if (e->timer == 1)
                e->x += 5.0f;
            else if (e->timer == 2)
                e->x -= 5.0f;
            else if (e->timer == 6)
                e->z += 5.0f;
            else if (e->timer == 7)
                e->z -= 5.0f;
            stage_model_scale_step(e, 1, -0.02f);
            stage_model_scale_step(e, 4, 0.02f);
            if (stage_control.subphase == 8) {
                e->step++;
                e->timer = 90;
                e->count = 4;
                e->y = 3350.0f;
                audio_send_indexed_command_pair(65, &e->x);
                e->models[2]->active = 1;
                part = e->models[2];
                part->sx = part->sy = part->sz = 0.0f;
                camera_all_slots_start_shake(2, 20, 256, 30, 0);
            }
            break;
        case 4:
            stage_model_scale_step(e, 4, -0.02f);
            stage_model_scale_step(e, 2, 0.02f);
            amount = (float)e->timer;
            amount /= 10.0f;
            if (e->count >= 0) {
                e->y += amount;
                e->timer -= e->count;
            } else {
                e->y -= amount;
                e->timer += e->count;
            }
            e->count = -e->count;
            if (e->timer <= 0) {
                e->step++;
                e->y = 3350.0f;
            }
            break;
        case 5:
            stage_model_scale_step(e, 4, -0.02f);
            stage_model_scale_step(e, 2, 0.02f);
            e->y = 3350.0f;
            if ((s = stage_control.subphase) == 9 && s <= 14) {
                e->step++;
                e->timer = 3;
                game_spawn_model_object_at_slot(1, 600);
            }
            break;
        case 6:
            if (e->timer & 2)
                e->x += 5.0f;
            else
                e->x -= 5.0f;
            if (e->timer & 4)
                e->z += 2.0f;
            else
                e->z -= 2.0f;
            e->timer++;
            if (stage_control.subphase == 10) {
                e->step++;
                e->sub = 0;
                e->x = e->hx;
                e->z = e->hz;
                e->timer = 0;
                e->vy = 3.0f;
                audio_send_indexed_command_pair(64, &e->x);
                e->models[4]->active = 1;
                tail = e->models[4];
                tail->sx = tail->sy = tail->sz = 0.0f;
            }
            break;
        case 7:
            switch (e->sub) {
            case 0:
                e->sub++;
                e->count = 300;
            case 1:
                if (--e->count <= 0)
                    e->sub++;
                e->y += 0.75f;
                break;
            case 2:
                e->y += 3.0f;
                break;
            }
            stage_model_scale_step(e, 2, -0.02f);
            stage_model_scale_step(e, 4, 0.02f);
            e->timer++;
            e->timer &= 63;
            if (e->timer == 1)
                e->x += 5.0f;
            else if (e->timer == 2)
                e->x -= 5.0f;
            else if (e->timer == 6)
                e->z += 5.0f;
            else if (e->timer == 7)
                e->z -= 5.0f;
            if (stage_control.subphase == 13) {
                e->step++;
                e->timer = 90;
                e->count = 4;
                e->y = 7850.0f;
                audio_send_indexed_command_pair(65, &e->x);
                e->models[3]->active = 1;
                part = e->models[3];
                part->sx = part->sy = part->sz = 0.0f;
                camera_all_slots_start_shake(2, 20, 256, 30, 0);
            }
            break;
        case 8:
            amount = (float)e->timer;
            amount /= 10.0f;
            if (e->count >= 0) {
                e->y += amount;
                e->timer -= e->count;
            } else {
                e->y -= amount;
                e->timer += e->count;
            }
            stage_model_scale_step(e, 4, -0.02f);
            stage_model_scale_step(e, 3, 0.02f);
            e->count = -e->count;
            if (e->timer <= 0) {
                e->step++;
                e->y = 7850.0f;
            }
            break;
        case 9:
            stage_model_scale_step(e, 4, -0.02f);
            stage_model_scale_step(e, 3, 0.02f);
            e->y = 7850.0f;
            break;
        case 10:
            switch (e->sub) {
            case 0:
                e->sub++;
                switch (stage_area) {
                case 0:
                    e->y = -150.0f;
                    e->models[1]->active = 1;
                    e->models[2]->active = 0;
                    e->models[3]->active = 0;
                    part = e->models[1];
                    break;
                case 1:
                    e->y = 3350.0f;
                    e->models[1]->active = 0;
                    e->models[2]->active = 1;
                    e->models[3]->active = 0;
                    part = e->models[2];
                    break;
                default:
                    e->y = 7850.0f;
                    e->models[1]->active = 0;
                    e->models[2]->active = 0;
                    e->models[3]->active = 1;
                    part = e->models[3];
                    break;
                }
                part->sx = part->sy = part->sz = 1.0f;
                break;
            }
            break;
        }
        break;
    }
}

/* Pulses the uniform scale from the sine of the angle at +0x41c, then advances the angle by step. */
void object_scale_pulse_by_angle(Obj *e, int step)
{
    int *angle = &e->angle;
    float s = (math_cos_angle16(*angle) + 1.0f) / 2.0f;
    if (!(s > 0.0f))
        s = 0.0f;
    if (!(1.0f > s))
        s = 1.0f;
    *angle += step;
    e->scx = e->scy = e->scz = s;
}

/* Update callback of the spawned model object: pulses its scale until the life timer runs out. */
void object_scale_pulse_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
    case 1:
        if (--e->life <= 0)
            e->phase++;
        object_scale_pulse_by_angle(e, 0x71c);
        break;
    default:
        object_destroy_and_unlink((char *)e);
        break;
    }
}

/* manual: select the object's table entry, clear angles, and attach its model. */
void stage_piece_reset(char *e);

/* manual: allocate a single model object and copy the selected table position. */
void game_spawn_model_object_at_slot(int kind, int value)
{
    char *e, *model;
    if ((e = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    B(e, 1) = -1;
    I(e, 4) = (int)object_scale_pulse_tick;
    B(e, 168) = 1;
    H(e, 172) = 513;
    B(e, 169) = 33;
    B(e, 2) = kind;
    *(Triple *)(e + 40) = stage_progress_lift_offsets[kind];
    model = P(e, 196);
    model_bank_bind_part_origin(model, 0, 242, common_model_bank);
    B(model, 0) = 1;
    H(model, 6) = 1;
    H(e, 28) = value;
}

/* manual: oscillate an angle between type-specific limits with signed direction. */
void stage_angle_oscillator_tick(char *e);

/* manual: choose the view-dependent angle and pass the caller's third parameter. */
void stage_c_start_camera_turn(int value);

/* manual: tail wrapper calls a shuffle routine whose incoming registers are unused. */
void stage_place_players_shuffled(void);

/* manual: wait one update after the selected record or mode stops matching. */
void menu_label_hold_while_focused(char *e);

/* manual: allocate and place three model parts with their fixed offsets and handler. */
void menu_countdown_digits_spawn(void);

/* manual: choose one of three menu flows on entry and dispatch subsequent updates. */
void shop_intro_controller_update(char *e);

/* manual: choose a random sentinel-terminated record and reset the selection state. */
void menu_ring_apply_random_preset(char *e);

/* manual: count positive inventory quantities in all 192 slots. */
int shop_inventory_count_owned(void);

/* manual: preserve the previous state byte, install the new one, and clear five substate bytes. */
void shop_event_npc_set_mode(char *e, int state);
