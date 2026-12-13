/* @unit 0c0eea6c-0c0eedf4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
extern float stage_wisp_base[];
/* Entity callbacks and effects in the 0c0edd2c region. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))


extern void object_destroy_and_unlink(char *);
extern void stage_swing_tick_staged_pattern(char *);
extern void stage_swing_tick_random_burst(char *);
extern void stage_swing_tick_quick_pulse(char *);
extern void stage_swing_tick_alternation(char *);
extern void FUN_0c0ef24a(char *);
extern void item_bounce_steered_drift(char *);
extern void FUN_0c0ef102(char *);
extern void FUN_0c0ef162(char *);
extern void FUN_0c0ef1d8(char *);
extern void FUN_0c0ef0cc(char *);
extern int rand(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void smoke_puff_spawn_rgb_with_accel(float *, float *, float *, void *, float, int);
extern void audio_send_indexed_command_pair(int, void *);
extern int actor_can_target_non_invulnerable(char *);
extern void vector3_add_in_place(void *, void *);
extern int collision_body_rising(char *);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void smoke_puff_spawn_rgb_scaled_accel(void *, float, float, float, float, float);
extern void *effect_spawn_pillar_flash(void *);
extern void *effect_spawn_pillar_shockwave(void *);

/* manual: initialize child models and dispatch according to the linked object's state. */
void stage_swing_tick_controller(char *e);

/* manual: construct three effect vectors from randomized polar coordinates. */
void stage_spawn_random_debris_arc(void);

/* manual: animate the child table, spawn effects, and shift eligible players along X. */
void stage_tertiary_event_tick(char *e);

/* manual: timed falling effect with alternate child visibility and impact callbacks. */
void effect_tick_falling_impact(char *e);

/* manual: wandering effect uses bounded motion, random acceleration and fading. */
typedef Vec3 WVec;
typedef struct Wisp Wisp;
struct Wisp {
    signed char active, owner, kind;
    char pad3[13];
    Wisp *parent;
    signed char phase, toggle;
    char pad16[5];
    signed char slot;
    short pad1c, blink, drift;
    char pad22[6];
    WVec position;
    char pad34[12];
    WVec scale, velocity, accel;
    char pad64[68];
    signed char visible;
    char pada9[3];
    short flags;
    char padae[6];
    WVec color;
};
#define WISP_BASE (stage_wisp_base)
extern Wisp *stage_anchor_objects[];
extern signed char stage_control_subphase;

void stage_wisp_drift_tick(Wisp *e)
{
    float origin;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->position.y = WISP_BASE[e->kind];
        if (e->slot >= 0)
            e->parent = stage_anchor_objects[e->slot];
        e->flags = 49;
        e->blink = rand() % 20 + 60;
        e->flags |= 512;
        e->color.x = e->color.y = e->color.z = 1.0f;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        /* fall through */
    case 1:
        if (--e->blink <= 0) {
            e->blink = rand() % 20 + 60;
            e->toggle ^= 1;
        }
        switch (e->toggle) {
        case 0:
            e->color.x -= 1.0f / 60.0f;
            e->color.y -= 1.0f / 60.0f;
            e->color.z -= 1.0f / 60.0f;
            if (e->color.x < 0.0f)
                e->color.x = 0.0f;
            if (e->color.y < 0.0f)
                e->color.y = 0.0f;
            if (e->color.z < 0.0f)
                e->color.z = 0.0f;
            break;
        default:
            e->color.x += 1.0f / 60.0f;
            e->color.y += 1.0f / 60.0f;
            e->color.z += 1.0f / 60.0f;
            if (e->color.x > 1.0f)
                e->color.x = 1.0f;
            if (e->color.y > 1.0f)
                e->color.y = 1.0f;
            if (e->color.z > 1.0f)
                e->color.z = 1.0f;
            break;
        }
        origin = WISP_BASE[e->kind];
        if (e->position.x < -1500.0f || e->position.x > 1500.0f || e->position.z < -1500.0f ||
            e->position.z > 1500.0f || e->position.y < origin - 50.0f ||
            e->position.y > origin + 800.0f) {
            e->position.x = (float)(rand() % 200) - 100.0f;
            e->position.z = (float)(rand() % 200) - 100.0f;
            origin += (float)(rand() % 200);
            e->position.y = origin + 200.0f;
        }
        if (--e->drift <= 0) {
            e->drift = rand() % 10;
            switch (rand() % 3) {
            case 0:
                e->accel.x = rand() % 2 ? -0.1f : 0.1f;
                break;
            case 1:
                e->accel.y = rand() % 2 ? -0.1f : 0.15f;
                break;
            default:
                e->accel.z = rand() % 2 ? -0.1f : 0.1f;
                break;
            }
        }
        if (e->velocity.x > 4.0f)
            e->velocity.x = 4.0f;
        if (e->velocity.y > 2.0f)
            e->velocity.y = 2.0f;
        if (e->velocity.z > 4.0f)
            e->velocity.z = 4.0f;
        if (e->velocity.x < -4.0f)
            e->velocity.x = -4.0f;
        if (e->velocity.y < -2.0f)
            e->velocity.y = -2.0f;
        if (e->velocity.z < -4.0f)
            e->velocity.z = -4.0f;
        vector3_add_in_place((char *)&e->position, (char *)&e->velocity);
        vector3_add_in_place((char *)&e->velocity, (char *)&e->accel);
        switch (e->kind) {
        case 0:
            break;
        case 1:
            if (stage_control_subphase >= 12 && stage_control_subphase <= 14)
                e->phase = 99;
            break;
        }
        return;
    default:
        object_destroy_and_unlink((char *)e);
        return;
    }
}

/* manual: initialize, blink, and clamp the three fade channels. */
void result_panel_fade_channels(char *e);

/* manual: reproduce the nested rise, wait, and removal state machines. */
void item_bounce_rise_then_drift(char *e);

/* manual: animate a child's scale through ascent, oscillation, and collapse. */
extern void effect_rising_pillar_tick(char *e);
