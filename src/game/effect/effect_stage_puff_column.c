/* @unit 0c0d36fc-0c0d3c80 @fill 00 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_stage.h"
/* Stage object that sways, slides and finally collapses with the stage timer: the debris burst
   (random spray table entry), the action picker, the wall-hit checks against the stage triggers, and
   the main per-frame handler. */
typedef struct Obj Obj;
struct Obj {
    char pad0[20];
    signed char phase, subphase, step, flags;
    char pad18[4];
    short timer, delay, count, cooldown;
    char pad24[4];
    Vec3 position;
    int pitch, yaw, roll;
    char pad40[12];
    Vec3 velocity;
    char pad58[12];
    char matrix[0xa8 - 0x64];
    signed char visible;
    char pada9[3];
    short render_flags;
    char padae[0xc0 - 0xae];
    int child_count;
    char *children[16];
};
typedef struct {
    char pad0[20];
    signed char b20, b21;
    char pad16[6];
    short timer;
    char pad1e[0x430 - 0x1e];
    Obj *trigger_a, *trigger_b;
} Stage;
extern StageControl stage_control;
#define stage_control (*(Stage *)&stage_control) /* this unit's view */
extern signed char stage_area;
extern void object_destroy_and_unlink(void *);
extern int audio_send_indexed_command_pair(int, Vec3 *);
extern void actor_build_axis_flags(void *, void *);
extern float math_sin_angle16(int);

typedef struct {
    float axis[2];
    float height_offset;
    float height;
    float step;
} PuffPattern;

typedef struct {
    unsigned char padding[21];
    unsigned char variant;
    unsigned char phase;
    unsigned char reserved[5];
    short angle;
} PuffState;

typedef ObjectHead PuffActor;


extern const PuffPattern effect_puff_column_patterns[];
extern int rand(void);
extern void matrix_extract_translation_vec3(void *matrix, Vec3 *position);
extern void vector3_add(Vec3 *destination, const Vec3 *position, const PuffPattern *pattern);
extern void effect_puff_sequence_spawn_raised(Vec3 *position);

void effect_puff_column_spawn_series(PuffActor *actor, int count)
{
    Vec3 position;
    int idx = rand() & 1;
    const PuffPattern *pattern = &effect_puff_column_patterns[idx];
    float extent;
    float start;
    int i;

    matrix_extract_translation_vec3(actor->matrix, &position);
    vector3_add(&position, &position, pattern);
    extent = pattern->height - pattern->step * (float)count;
    start = (pattern->height_offset + pattern->height) - ((float)(rand() % 16) / 16.0f) * extent;
    position.z += start;
    for (i = 0; i < count; i++) {
        effect_puff_sequence_spawn_raised(&position);
        position.z += pattern->step;
    }
}

void effect_puff_state_reset_variant(PuffState *state, int variant)
{
    state->variant = variant;
    state->phase = 0;
    state->angle = (short)(rand() % 4 + 1) * (short)90;
}

void effect_puff_column_check_triggers(Obj *p)
{
    Stage *stage = &stage_control;
    if ((p->flags & 1) && stage->b21 == 7) {
        effect_puff_state_reset_variant((PuffState *)p, 5);
        p->flags &= ~1;
        effect_puff_column_spawn_series((PuffActor *)p, 8);
        p->render_flags |= 8;
        p->delay = p->count = 90;
        p->velocity.x = p->velocity.y = p->velocity.z = 0.0f;
        return;
    }
    if ((p->flags & 2) && stage->trigger_a->phase == 2) {
        effect_puff_state_reset_variant((PuffState *)p, 4);
        p->flags &= ~2;
    }
    if ((p->flags & 4) && stage->trigger_b->phase == 2) {
        effect_puff_state_reset_variant((PuffState *)p, 3);
        p->flags &= ~4;
    }
}

void effect_puff_column_tick(Obj *p)
{
    Stage *stage;
    int i;
    int t;
    if (stage_area) {
        object_destroy_and_unlink(p);
        return;
    }
    if (0U) {
        math_sin_angle16(0);
        p->phase = 3;
    }
    switch ((stage = &stage_control, p->phase)) {
    case 0:
        if (0U)
            rand();
        p->phase++;
        p->visible = 1;
        p->delay = 0;
        p->flags = 7;
        effect_puff_state_reset_variant((PuffState *)p, 1);
        p->timer = (short)(rand() % 4 + 1) * (short)90;
        actor_build_axis_flags(&p->render_flags, &p->pitch);
        for (i = 0; i < p->child_count; i++) {
            actor_build_axis_flags(p->children[i] + 6, p->children[i] + 120);
        }
        while (0U) {
            p->child_count = i;
            p->child_count = i;
            p->child_count = i;
        }
    case 1:
        switch (p->subphase) {
        case 0:
            if (--p->timer <= 0)
                effect_puff_state_reset_variant((PuffState *)p, !(p->position.x < 0.0f) ? 1 : 2);
            goto check_triggers;
        case 1:
        case 2:
            if (--p->timer > 0)
                goto check_triggers;
            effect_puff_state_reset_variant((PuffState *)p, 0);
            goto check_triggers;
        case 3:
            switch (p->step) {
            case 0:
                p->step++;
                p->velocity.x = -0.0f;
                p->count = 80;
            case 1:
                p->velocity.x += 0.0f;
                goto advance_x;
            }
            goto check_triggers;
        case 4:
            switch (p->step) {
            case 0:
                p->step++;
                p->velocity.x = 0.0f;
                p->count = 80;
            case 1:
                p->velocity.x -= 0.0f;
            advance_x:
                p->position.x += p->velocity.x;
                if (--p->count <= 0)
                    effect_puff_state_reset_variant((PuffState *)p, 0);
            }
        check_triggers:
            effect_puff_column_check_triggers(p);
            return;
        case 5:
            if (--p->timer & 103) {
                p->position.z += 10.0f * math_sin_angle16((p->timer & 31) << 14);
                p->roll = (int)math_sin_angle16((stage->timer & 3) * 16 - 24);
            }
            if (!(p->timer & 127))
                audio_send_indexed_command_pair(69, &p->position);
            if (--p->delay <= 0) {
                p->count -= 5;
                if (p->count < 20)
                    p->count = 20;
                p->delay = p->count;
                effect_puff_column_spawn_series((PuffActor *)p, rand() % 3 + 3);
            }
            if (stage->b21 == 8) {
                p->phase = 2;
                p->subphase = 0;
                p->render_flags |= 2;
                p->timer = stage->timer;
                p->cooldown = 30U;
                audio_send_indexed_command_pair(68, &p->position);
            }
            break;
        }
        break;
    case 2:
        t = stage->timer;
        if (t & 103)
            p->position.z += 10.0f * math_sin_angle16((t & 31) << 14);
        if (p->roll <= 5461)
            p->roll += 91;
        else if (p->pitch <= 5461) {
            p->pitch += 91;
            p->position.y -= 10.0f;
        } else {
            p->position.y -= 30.0f;
            p->position.z += 10.0f;
        }
        if (--p->delay <= 0) {
            p->count -= 5;
            if (p->count < 30)
                p->count = 30;
            p->delay = p->count;
            effect_puff_column_spawn_series((PuffActor *)p, rand() % 3 + 6);
        }
        if (--p->cooldown <= 0) {
            p->cooldown = rand() % 60 + 30;
            audio_send_indexed_command_pair(68, &p->position);
        }
        if (stage->timer <= 0) {
            audio_send_indexed_command_pair(77, &p->position);
            p->phase = 3;
        }
        break;
    case 3:
        object_destroy_and_unlink(p);
        break;
    }
}
