/* @unit 0c0ece48-0c0ed5e4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_stage.h"
typedef struct {
    char pad0[6];
    short wait;
    char pad8[2];
    short step_timer;
    signed char countdown;
} Phase;
typedef struct {
    char pad0[21];
    signed char mode, phase, subphase;
    char pad24[6];
    short rotation;
    char pad32[2];
    short timer;
    char pad36[8];
    float y;
    char pad48[32];
    float base_y;
    char pad84[88];
    short flags;
    char pad174[6];
    float x_scale, y_scale, z_scale;
    char pad192[106];
    short restart;
    short cooldown;
    char pad302[3];
    signed char pending, interrupt;
    char pad307[745];
    Phase extra;
} Actor;
typedef struct Cycle {
    char pad0[6];
    short delay;
    short swings;
} Cycle;
typedef struct Obj {
    char pad0[0x15];
    signed char phase, step, flag;
    char pad18[0x1e - 0x18];
    short angle;
    char pad20[2];
    short timer;
    char pad24[0x28 - 0x24];
    Vec3 position;
    char pad34[0x4c - 0x34];
    Vec3 home;
    char pad58[0x12a - 0x58];
    short glow;
    short mark;
    char pad12e[0x41c - 0x12e];
    Cycle cycle;
} Obj;
extern void object_destroy_and_unlink(void *);
extern int round_is_active_stage_three(void);
extern void camera_all_slots_apply_shake(int);
extern void actor_select_stage_animation(void *, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void adxt_play_track_from_entry(int, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern float math_cos_angle16();
extern float math_sin_angle16(int);
extern int rand();
extern void smoke_puff_spawn_rgb_scaled_accel(Vec3 *, float, float, float, float, float);
extern void vib_players_start_pattern(int);
int stage_part_interrupt_to_mode99();
int stage_part_interrupt_start_countdown();
void stage_part_countdown_glow_tick();
void stage_part_wait_120_pick_mode();
int stage_part_noop_zero_a();
int stage_part_noop_zero_b();
void stage_part_cosine_bob_pick_mode();
void stage_part_bob_cycle();
void stage_part_wait_180();
void stage_part_wait_600();
void stage_part_glow_wait_180();
void stage_part_wait_345();
void stage_part_wait_300();
void stage_part_pulse_model_scale();
void stage_part_drop_state_tick();
extern int stage_part_bob_next_modes[];
extern int stage_part_wait_next_modes[];
int stage_part_interrupt_to_mode99(actor)
Actor *actor;
{
    if (actor->interrupt) {
        actor->mode = 99;
        actor->phase = actor->interrupt = actor->pending = 0;
        return 1;
    }
    return 0;
}
int stage_part_interrupt_start_countdown(actor)
Actor *actor;
{
    Phase *phase = &actor->extra;
    if (actor->interrupt) {
        phase->countdown = 5;
        actor->interrupt = 0;
        return 1;
    }
    return 0;
}
void stage_part_countdown_glow_tick(actor) Actor *actor;
{
    Phase *phase = &actor->extra;
    if (phase->countdown) {
        phase->countdown--;
        actor->flags |= 512;
        actor->x_scale = 1.0f;
        actor->y_scale = 0.0f;
        actor->z_scale = 0.0f;
    } else {
        actor->flags = 15;
    }
}
void stage_part_wait_120_pick_mode(actor) Actor *actor;
{
    switch (actor->phase) {
    case 0:
        actor->phase++;
        actor->timer = 120;
        actor->restart = 0;
    case 1:
        if (--actor->timer <= 0)
            actor->phase++;
        break;
    default:
        actor->mode = stage_part_wait_next_modes[rand() % 8];
        actor->phase = 0;
        break;
    }
}
int stage_part_noop_zero_a()
{
    return 0;
}
int stage_part_noop_zero_b()
{
    return 0;
}
void stage_part_cosine_bob_pick_mode(actor) Actor *actor;
{
    Phase *phase = &actor->extra;
    float v;
    switch (actor->phase) {
    case 0:
        actor->phase++;
        actor->subphase = 0;
        actor->cooldown = -1;
        break;
    default:
        switch (actor->subphase) {
        case 0:
            if (--phase->wait <= 0)
                actor->subphase++;
            break;
        default:
            if (--phase->step_timer <= 0) {
                phase->step_timer = 2;
                actor->rotation++;
            }
            if (actor->rotation > 360) {
                actor->rotation = 0;
                actor->subphase = 0;
                phase->wait = 10;
                actor->mode = stage_part_bob_next_modes[rand() % 8];
                actor->phase = 0;
            }
            v = (1.0f - math_cos_angle16((int)((float)actor->rotation * 65536.0f / 360.0f))) / 2.0f;
            if (v < 0.0f)
                v = 0.0f;
            if (v > 1.0f)
                v = 1.0f;
            actor->y = actor->base_y - v * 50.0f;
            break;
        }
        break;
    }
}
void stage_part_bob_cycle(p) Obj *p;
{
    Cycle *c = &p->cycle;
    float f;
    switch (p->step) {
    case 0:
        p->step++;
        p->flag = 0;
        p->mark = -1;
        c->swings = 0;
    }
    p->angle += 10;
    if (p->angle > 360) {
        p->angle = 0;
        p->flag = 0;
        c->delay = rand() % 60 * 3;
        if (++c->swings >= 8) {
            p->phase = 4;
            p->step = 0;
        }
    }
    f = (1.0f - math_cos_angle16((int)((float)p->angle * 65536.0f / 360.0f))) / 2.0f;
    if (0.0f > f)
        f = 0.0f;
    if (f > 1.0f)
        f = 1.0f;
    p->position.y = p->home.y - f * 50.0f;
}
void stage_part_wait_180(p) Obj *p;
{
    switch (p->step) {
    case 0:
        p->step++;
        p->timer = 180;
    case 1:
        if (--p->timer <= 0)
            p->step++;
        break;
    default:
        p->phase = 4;
        p->step = 0;
        break;
    }
}
void stage_part_wait_600(p) Obj *p;
{
    switch (p->step) {
    case 0:
        p->step++;
        p->timer = 600;
    case 1:
        if (--p->timer <= 0)
            p->step++;
        break;
    default:
        p->phase = 4;
        p->step = 0;
        break;
    }
}
void stage_part_glow_wait_180(p) Obj *p;
{
    switch (p->step) {
    case 0:
        p->step++;
        p->timer = 180;
        p->glow = 15;
    case 1:
        if (--p->timer <= 0)
            p->step++;
        break;
    default:
        p->phase = 4;
        p->step = 0;
        p->glow = 0;
        break;
    }
}
void stage_part_wait_345(p) Obj *p;
{
    switch (p->step) {
    case 0:
        p->step++;
        p->timer = 345;
    case 1:
        if (--p->timer <= 0)
            p->step++;
        break;
    default:
        p->phase = 4;
        p->step = 0;
        break;
    }
}
void stage_part_wait_300(p) Obj *p;
{
    switch (p->step) {
    case 0:
        p->step++;
        p->timer = 300;
    case 1:
        if (--p->timer <= 0)
            p->step++;
        break;
    default:
        p->phase = 4;
        p->step = 0;
        break;
    }
}
typedef ModelPart DropModel;
typedef struct {
    short pad;
    short angle;
    short delay;
    short a, b, c;
} Pulse;
typedef struct DropObj {
    char pad00[0x14];
    signed char phase, subphase;
    char pad16[5];
    signed char slot;
    short timer, aux;
    char pad20[8];
    Vec3 position;
    char pad34[4];
    int heading;
    char pad3c[0x10];
    Vec3 velocity;
    Vec3 accel;
    float matrix[16];
    float *parent_matrix;
    signed char visible;
    char pada9[0xc4 - 0xa9];
    DropModel *model;
    char padc8[0x128 - 0xc8];
    short flags;
    char pad12a[2];
    short fade;
    char pad12e[0x41c - 0x12e];
    Pulse pulse;
} DropObj;
extern StageControl stage_control;
extern signed char stage_control_subphase;
extern const Vec3 stage_part_drop_position;
extern int game_scene_0c241c20[];

void stage_part_pulse_model_scale(DropObj *p)
{
    Pulse *s = &p->pulse;
    if (s->delay) {
        s->delay--;
    } else {
        s->angle++;
        if (s->angle == 90) {
            s->delay = 60;
        } else if (s->angle == 180) {
            s->angle = 0;
            s->delay = 60;
        }
    }
    p->model->scale.x = p->model->scale.y =
        1.0f + 0.2f * math_sin_angle16((int)((float)s->angle * 65536.0f / 360.0f));
}

void stage_part_drop_state_tick(DropObj *o)
{
    Pulse *s = &o->pulse;
    if (stage_control.subphase >= 14) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        if (o->slot >= 0)
            o->parent_matrix = ((DropObj *)stage_control.controllers[o->slot])->matrix;
        o->position = stage_part_drop_position;
        o->heading = 0x1555;
        actor_select_stage_animation(o, 4);
        o->flags = 64;
        o->model->flags |= 31;
    case 1:
        stage_part_pulse_model_scale(o);
        switch (o->subphase) {
        case 0:
            o->subphase++;
            o->timer = 420;
        case 1:
            if (o->timer != 0)
                o->timer--;
            if (o->timer <= 0) {
                if (stage_control_subphase > 14)
                    break;
                o->subphase++;
                o->accel.y = -10.0f;
            }
            break;
        case 2:
            vector3_add_in_place(&o->position, &o->velocity);
            vector3_add_in_place(&o->velocity, &o->accel);
            if (!(o->position.y > 8400.0f)) {
                o->subphase++;
                o->position.y = 8400.0f;
                smoke_puff_spawn_rgb_scaled_accel(&o->position, 1.0f, 1.0f, 1.0f, 30.0f, 20.0f);
                camera_all_slots_apply_shake(game_scene_0c241c20[8]);
                audio_send_indexed_command_pair(80, &o->position);
                o->timer = 20;
                vib_players_start_pattern(17);
            }
            break;
        case 3:
            if (--o->timer <= 0) {
                o->subphase++;
                o->fade = -1;
                if (round_is_active_stage_three())
                    adxt_play_track_from_entry(14, 0);
                o->aux = 0;
                o->velocity.y = o->position.y;
                s->a = 0;
                s->b = 0;
                s->c = 0;
            }
            break;
        case 4:
        default:
            stage_part_cosine_bob_pick_mode(o);
            stage_part_interrupt_to_mode99(o);
            break;
        case 5:
            stage_part_wait_180(o);
            break;
        case 6:
            stage_part_wait_600(o);
            break;
        case 7:
            stage_part_glow_wait_180(o);
            break;
        case 8:
            stage_part_wait_345(o);
            break;
        case 9:
            stage_part_wait_300(o);
            break;
        case 99:
            stage_part_wait_120_pick_mode(o);
            break;
        case 10:
            stage_part_bob_cycle(o);
            break;
        }
        stage_part_interrupt_start_countdown(o);
        stage_part_countdown_glow_tick(o);
        break;
    }
}
