/* @unit 0c15363c-0c1539c0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Layered spark models with independent root and child fades. */
typedef unsigned char u8;
typedef Ang3 VecWords;
extern const VecWords effect_layered_spark_position;
extern const VecWords effect_layered_spark_scale;
extern const VecWords effect_layered_spark_rotation;
extern int effect_model_bank;
extern char player_table_node2[], effect_root_anchor_player_slots[];
#define RESOURCE effect_model_bank
#define PLAYER_FIELD(a, n) (*(char **)((a) + (n)*0x3938))
extern void *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(void *);
extern int model_bank_bind_part_origin(void *, int, int, int);
extern void matrix_extract_origin_thunk(void *, void *);
extern void *memset(void *, int, unsigned int);
struct SparkEffect;
void effect_tick_layered_spark_fades(struct SparkEffect *);

/* manual: preserve the two independent animation timers and player-state fade. */

/* manual: four staggered effects use different expansion and fade thresholds. */

/* manual: nested state machine coordinates launch, expansion and terminal fade. */

/* manual: spawn a free particle then integrate the ten active particle slots. */


/* manual: animation wraps choose a new direction and avoid repeating the old one. */
/* manual: use typed object fields at the original offsets. */

/* manual: initialize four render parts, with distinct templates for the root. */
typedef struct {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[16];
    float opacity_x, opacity_y, opacity_z;
    char pad36[72];
    VecWords anchor;
    VecWords rotation;
    float scale_x, scale_y, scale_z;
} SparkPart;

typedef struct SparkEffect {
    char pad0;
    signed char player;
    char pad2[2];
    void (*update)(struct SparkEffect *);
    char pad8[8];
    struct SparkEffect *owner;
    signed char phase;
    char pad21[7];
    short timer, remaining;
    char pad32[8];
    VecWords position, rotation, scale;
    char pad76[92];
    signed char enabled;
    unsigned char priority;
    char pad170[2];
    short mask;
    char pad174[22];
    SparkPart *parts[4];
} SparkEffect;

void effect_spawn_layered_spark_models(SparkEffect *owner)
{
    SparkEffect *e;
    SparkPart *p;
    signed char i;
    unsigned offset;
    if ((e = (SparkEffect *)object_create_with_initializer(5, 0, 4)) == 0)
        return;
    e->player = owner->player;
    e->update = effect_tick_layered_spark_fades;
    e->enabled = i = 1;
    e->mask = 15;
    e->priority = 128;
    e->position = effect_layered_spark_position;
    e->rotation = effect_layered_spark_rotation;
    e->scale = effect_layered_spark_scale;
    e->owner = owner;
    p = e->parts[0];
    model_bank_bind_part_origin(p, 0, 20, RESOURCE);
    p->active = i;
    p->flags = 31;
    if (0U)
        owner->rotation.x = owner->rotation.y;
    if (0U)
        owner->rotation.x = owner->rotation.y;
    if (0U)
        p->flags = RESOURCE;
    if (0U)
        p->flags = RESOURCE;
    p->rotation = owner->rotation;
    p->scale_x = p->scale_y = 1.0f;
    p->scale_z = 0.1f;
    for (offset = sizeof(p); i < 4; i++, offset += sizeof(p)) {
        p = *(SparkPart **)((char *)e->parts + offset);
        model_bank_bind_part_origin(p, 0, 21, RESOURCE);
        p->active = 0;
        p->flags = 543;
    }
}

/* manual: root shrink, staggered child activation and child fades share a lifetime. */
typedef struct {
    signed char template_variant, template_timer, child, reserved3, reserved4, root_done;
} SparkState;

void effect_tick_layered_spark_fades(SparkEffect *e)
{
    SparkState *state = (SparkState *)((char *)e + 1052);
    SparkPart *part;
    unsigned offset;
    enum {
        offsetof_parts = 196
    };
    int active = 0;
    switch (e->phase) {
    case 0:
        ++e->phase;
        memset(state, 0, 20);
        state->template_variant = 0;
        state->template_timer = 4;
        e->timer = 4;
        e->remaining = 3;
        /* fall through */
    case 1:
        part = e->parts[0];
        if (part->active) {
            ++active;
            if (0U)
                part->flags = part->active;
            matrix_extract_origin_thunk(
                PLAYER_FIELD(effect_root_anchor_player_slots, e->player) + 40, &part->anchor);
            part->rotation = e->owner->rotation;
            part->rotation.x += -10922;
            part->scale_z += 0.125f;
            part->scale_x -= 0.1f;
            part->scale_y -= 0.1f;
            if (--state->template_timer == 0) {
                state->template_timer = 4;
                state->template_variant ^= 1;
                model_bank_bind_part_origin(part, state->template_variant, 21, RESOURCE);
            }
            if (!(part->scale_x > 0.0f)) {
                part->active = 0;
                state->root_done = 1;
            }
        }
        if (--e->timer == 0 && e->remaining != 0) {
            e->timer = 1;
            part = e->parts[(int)state->child + 1];
            if (!part->active) {
                e->timer = 4;
                --e->remaining;
                part->active = 1;
                if (0U)
                    part->flags = part->active;
                model_bank_bind_part_origin(part, state->child * 2, 20, RESOURCE);
                part->scale_x = part->scale_y = part->scale_z = 0.125f;
                part->opacity_x = part->opacity_y = part->opacity_z = 1.0f;
                matrix_extract_origin_thunk(PLAYER_FIELD(player_table_node2, e->player) + 40,
                                            &part->anchor);
                part->rotation = e->owner->rotation;
                part->rotation.x += -10922;
                state->child = (state->child + 1) % 3;
            }
        }
        for (offset = sizeof(part); offset < sizeof(e->parts); offset += sizeof(part)) {
            part = *(SparkPart **)((char *)e->parts + offset);
            if (0U) {
                e->timer = (short)offset;
                e->remaining = (short)offset;
            }
            if (part->active) {
                part->scale_x += 0.05f;
                part->scale_y += 0.05f;
                part->scale_z += 0.05f;
                part->opacity_x -= 0.1f;
                part->opacity_y -= 0.1f;
                part->opacity_z -= 0.1f;
                ++active;
                if (!(part->opacity_x > 0.0f))
                    part->active = 0;
            }
        }
        if (0U)
            e->timer = active;
        if (!active)
            ++e->phase;
        break;
    case 2:
        ++e->phase;
        break;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
