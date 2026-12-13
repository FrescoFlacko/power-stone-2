/* @unit 0c0ed5e4-0c0ede4e @fill 00 @poolalign 4 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
/* Stage swing mechanism: eight parts whose yaw angles ease towards targets (wrap-aware, one step per frame
   over the given number of frames). Three state machines (a 180-frame alternation, a staged table-driven
   sequence with sound, and a random pattern with a bulb pulse and a burst) and the dispatcher that follows
   the driving stage object. */
typedef struct Sprite {
    signed char visible;
    char pad01[5];
    short layer; /* 0x06 */
    char pad08[0x28 - 8];
    char matrix[0x6c - 0x28]; /* 0x28 world transform */
    Vec3 position; /* 0x6c */
    int pitch, yaw, roll; /* 0x78 angles */
    Vec3 scale; /* 0x84 */
} Sprite;
typedef struct Swing {
    char pad00[0x10];
    struct Swing *driver; /* 0x10 the stage object followed */
    signed char phase; /* 0x14 */
    signed char mode; /* 0x15 1-3 select a sequence */
    signed char state; /* 0x16 */
    signed char sub; /* 0x17 */
    signed char flip; /* 0x18 */
    signed char choice; /* 0x19 random pattern */
    char pad1a;
    signed char slot; /* 0x1b stage child slot, -1: none */
    char pad1c[0x20 - 0x1c];
    short counter; /* 0x20 */
    short duration; /* 0x22 */
    char pad24[0xa4 - 0x24];
    char *target; /* 0xa4 */
    signed char active; /* 0xa8 */
    char pada9[0xc4 - 0xa9];
    Sprite *part[8]; /* 0xc4 */
    char pade4[0x128 - 0xe4];
    short h128; /* 0x128 */
    short tone; /* 0x12a */
    char pad12c[2];
    short pitch; /* 0x12e */
} Swing;
extern StageControl stage_control;
extern int stage_swing_angles[4][8]; /* 8-angle rows of the staged sequence */
#define SWING_ANGLES stage_swing_angles
extern int stage_swing_patterns[4][8]; /* three random 8-angle patterns and the return row */
#define PATTERNS stage_swing_patterns
extern const Vec3 stage_bulb_burst_offset[];
#define stage_bulb_burst_offset \
    (*(Vec3 *)&stage_bulb_burst_offset) /* this unit's view */ /* burst offset from the bulb */
#define BURST_OFFSET stage_bulb_burst_offset
int rand(void);
void actor_select_stage_animation(Swing *, int);
void vec3_transform_vector_with_matrix(Vec3 *, char *);
int surprise_item_create(Vec3 *, int);
void object_destroy_and_unlink(Swing *);

void stage_swing_step_angle(int target, int *angle, int frames)
{
    if (target - *angle > 0x8000)
        target -= 0x10000;
    if (target - *angle < -0x8000)
        target += 0x10000;
    angle[0] += (target - angle[0]) / (frames + 1);
    angle[0] &= 0xffff;
}

void stage_swing_tick_alternation(Swing *o)
{
    unsigned int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->counter = 60;
        break;
    }
    switch (o->sub) {
    case 0:
        o->sub++;
        o->duration = 180;
        o->flip = 0;
    case 1:
        if (--o->duration <= 0) {
            o->duration = 180;
            o->flip ^= 1;
        }
        for (i = 0;;) {
            stage_swing_step_angle(o->flip ? 3640 : -3640,
                                   &(*(Sprite **)((char *)&o->part[0] + i))->yaw, 180);
            if ((i += 4) >= 32u)
                break;
        }
        break;
    }
    if (0U) {
        o->flip = (signed char)i;
    }
}

void stage_swing_tick_quick_pulse(Swing *o)
{
    unsigned int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->counter = 60;
    case 1:
        if (--o->counter <= 0) {
            o->state++;
            o->counter = 60;
        }
        switch (o->sub) {
        case 0:
            o->sub++;
            o->duration = 20;
            o->flip = 0;
        case 1:
            if (o->duration <= 0) {
                o->duration = 20;
                o->flip ^= 1;
            }
            for (i = 0;;) {
                stage_swing_step_angle(o->flip ? 3640 : -3640,
                                       &(*(Sprite **)((char *)&o->part[0] + i))->yaw, 10);
                if ((i += 4) < 32u)
                    continue;
                break;
            }
            break;
        }
        break;
    default:
        o->mode = 0;
        o->state = 0;
        break;
    }
}

void stage_swing_tick_staged_pattern(Swing *o)
{
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->counter = 60;
    case 1:
        if (--o->counter <= 0) {
            o->state++;
            o->sub = 0;
        }
        for (i = 0; (unsigned int)i < 32u; i += 4) {
            stage_swing_step_angle(0, &(*(Sprite **)((char *)&o->part[0] + i))->yaw, 10);
            if (0U)
                o->slot = (signed char)i;
        }
        break;
    case 2:
        switch (o->sub) {
        case 0:
            o->sub++;
            o->counter = o->duration = 30;
            o->pitch = -17;
            actor_select_stage_animation(o, 3);
            o->tone = -81;
            if (0U) {
                o->tone = -81;
                o->tone = -81;
                actor_select_stage_animation(o, 3);
            }
        case 1:
            for (i = 0; i < 8; i++)
                stage_swing_step_angle(SWING_ANGLES[0][i], &o->part[i]->yaw, o->duration);
            if (--o->counter <= 0) {
                o->sub++;
                o->counter = o->duration = 10;
                goto clear_tone_after_10;
            }
            break;
        case 2:
            /* Keep the explicit edge for SHC's scratch-register selection. */
            goto tick_180;
        tick_180:
            if (--o->counter <= 0) {
                o->sub++;
                o->counter = o->duration = 180;
                actor_select_stage_animation(o, 3);
                o->tone = -81;
            }
            break;
        case 3:
            for (i = 0; i < 8; i++)
                stage_swing_step_angle(SWING_ANGLES[3][i], &o->part[i]->yaw, o->duration);
            if (--o->counter <= 0) {
                o->sub++;
                o->counter = o->duration = 30;
                actor_select_stage_animation(o, 3);
                o->tone = -81;
            }
            break;
        case 4:
            for (i = 0; i < 8; i++)
                stage_swing_step_angle(SWING_ANGLES[1][i], &o->part[i]->yaw, o->duration);
            if (--o->counter <= 0) {
                o->sub++;
                o->counter = o->duration = 60;
                goto clear_tone_after_60;
            }
            break;
        case 5:
            for (i = 0; i < 8; i++)
                stage_swing_step_angle(SWING_ANGLES[1][i], &o->part[i]->yaw, 1000);
            if (--o->counter <= 0) {
                o->sub++;
                o->counter = o->duration = 30;
            }
            break;
        case 6:
            for (i = 0; i < 8; i++)
                stage_swing_step_angle(SWING_ANGLES[1][i], &o->part[i]->yaw, o->duration * 2);
            if (--o->counter <= 0) {
                o->sub++;
                o->counter = o->duration = 30;
                actor_select_stage_animation(o, 3);
                o->tone = -81;
            }
            break;
        case 7:
            for (i = 0; i < 8; i++)
                stage_swing_step_angle(SWING_ANGLES[3][i], &o->part[i]->yaw, o->duration / 2);
            if (--o->counter <= 0) {
                o->state++;
                o->counter = o->duration = 150;
                /* Separate labels keep the two incoming tails distinct. */
            clear_tone_after_10:
            clear_tone_after_60:
                o->tone = 0;
            }
            break;
        }
        break;
    default:
        o->mode = 0;
        o->state = 0;
        break;
    }
}

void stage_swing_tick_random_burst(Swing *o)
{
    int i;
    Vec3 v;

    switch (o->state) {
    case 0:
        o->state++;
        o->sub = 0;
        o->counter = 60;
    case 1:
        if (--o->counter <= 0) {
            o->state++;
            o->sub = 0;
            o->pitch = -17;
        }
        for (i = 0; (unsigned int)i < 32u; i += 4) {
            stage_swing_step_angle(0, &(*(Sprite **)((char *)&o->part[0] + i))->yaw, 10);
            if (0U)
                o->slot = (signed char)i;
        }
        break;
    case 2:
        switch (o->sub) {
        case 0:
            o->sub++;
            o->counter = o->duration = 300;
            o->choice = rand() % 3;
        case 1:
            for (i = 0; i < 8; i++)
                stage_swing_step_angle(PATTERNS[o->choice][i], &o->part[i]->yaw, o->duration);
            if (--o->counter <= 0) {
                o->sub++;
                o->flip = 0;
                o->counter = 60;
                o->duration = rand() % 1 + 3;
            }
            break;
        case 2:
            switch (o->flip) {
            case 0:
                o->part[7]->scale.z -= 0.01f;
                if (o->part[7]->scale.z <= 0.5f) {
                    o->part[7]->scale.z = 0.5f;
                    o->flip++;
                }
                break;
            case 1:
                o->part[7]->scale.z += 0.1f;
                if (!(1.2f > o->part[7]->scale.z)) {
                    o->part[7]->scale.z = 1.2f;
                    o->flip++;
                    v = BURST_OFFSET;
                    vec3_transform_vector_with_matrix(&v, o->part[7]->matrix);
                    v.x += (float)(rand() % 8 - 4);
                    v.z += (float)(rand() % 8 - 4);
                    surprise_item_create(&v, 0);
                }
                break;
            case 2:
                o->part[7]->scale.z -= 0.01f;
                if (o->part[7]->scale.z <= 1.0f) {
                    o->part[7]->scale.z = 1.0f;
                    if (--o->duration < 0)
                        o->flip++;
                    else
                        o->flip = 0;
                }
                break;
            default:
                o->sub++;
                o->counter = o->duration = 300;
                break;
            }
            break;
        case 3:
            if (--o->counter == 0)
                o->state++;
            for (i = 0; i < 8; i++)
                stage_swing_step_angle(PATTERNS[3][i], &o->part[i]->yaw, o->duration);
            break;
        }
        break;
    default:
        o->mode = 0;
        o->state = 0;
        break;
    }
}

void stage_swing_tick_controller(Swing *o)
{
    StageControl *c = &stage_control;
    unsigned int i;

    if (c->subphase >= 14) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->phase) {
    case 0:
        o->phase++;
        o->active = 1;
        if (o->slot >= 0) {
            o->target = (char *)&((Swing *)c->controllers[o->slot])->pad24[100 - 0x24];
            o->driver = (Swing *)c->controllers[o->slot];
        }
        o->h128 = 64;
        o->pitch = -17;
        for (i = 0; i < 32u; i += 4) {
            (*(Sprite **)((char *)&o->part[0] + i))->layer = 31;
            if (0U)
                o->slot = (signed char)i;
        }
    case 1:
        switch (o->mode) {
        case 1:
            stage_swing_tick_staged_pattern(o);
            return;
        case 2:
            stage_swing_tick_random_burst(o);
            return;
        case 3:
            stage_swing_tick_quick_pulse(o);
            return;
        case 0:
        default:
            stage_swing_tick_alternation(o);
            switch (o->driver->mode) {
            case 4:
            case 5:
            case 6:
            case 7:
                break;
            case 99:
                o->mode = 3;
                o->state = 0;
                break;
            case 8:
                o->mode = 1;
                o->state = 0;
                break;
            case 9:
                o->mode = 2;
                o->state = 0;
                break;
            }
            break;
        }
        break;
    }
}
