/* @unit 0c0de19c-0c0de528 @fill 00 */
#include "ps2_math.h"
typedef struct {
    char pad0[6];
    short flags;
    char pad8[112];
    int rotation[3];
    Vec3 scale;
} DebrisPart;
typedef struct Debris Debris;
struct Debris {
    signed char active, player, kind, slot;
    void (*callback)(Debris *);
    char pad8[12];
    signed char state, phase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec3 position;
    int rotation[3];
    Vec3 scale;
    char pad4c[12];
    float initial_x;
    char pad5c[4];
    float initial_z;
    char pad64[68];
    signed char visible;
    unsigned char priority;
    char pad_aa[2];
    short flags;
    char pad_ae[18];
    int part_count;
    DebrisPart *parts[1];
    char pad_c8[98];
    short collision_mask;
    char pad_12c[10];
    signed char collision_state;
};

extern const int rising_hazard_column_models[];
extern const int rising_hazard_column_body_kinds[];
extern signed char stage_area;
extern int common_model_bank;
extern void object_destroy_and_unlink(Debris *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void actor_build_axis_flags(short *, int *);
extern int model_bank_get_part_count(int, int);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Debris *, int, int);
extern void actor_select_stage_animation(Debris *, int);
extern void collision_body_config_set(Debris *, signed char, signed char, signed char, short, short,
                                      short, short);

void rising_stage_hazard_column_tick(Debris *effect)
{
    int i;
    DebrisPart *q;
    DebrisPart *part;

    part = effect->parts[0];
    if (stage_area) {
        object_destroy_and_unlink(effect);
        return;
    }
    switch (effect->state) {
    case 0:
        effect->state++;
        effect->phase = 0;
        effect->visible = 1;
        if (effect->kind == 0) {
            effect->position.y += 30.0f;
        } else {
            part->scale.x = part->scale.z = 1.0f;
            part->scale.y = 0.0f;
        }
        effect->initial_x = effect->position.x;
        effect->initial_z = effect->position.z;
        effect->timer = effect->slot * 15 + 60;
        part->flags = 31;
        actor_build_axis_flags(&effect->flags, effect->rotation);
        for (i = 0; i < effect->part_count; i++) {
            q = effect->parts[i];
            actor_build_axis_flags(&q->flags, q->rotation);
        }
        /* fall through */
    case 1:
        switch (effect->phase) {
        case 0:
            if (effect->kind == 0) {
                effect->position.y += 4.0f;
                if (effect->position.y >= -160.0f) {
                    effect->position.y = -160.0f;
                    effect->phase++;
                    effect->collision_mask = 0;
                }
            } else {
                part->scale.y += 0.013333334f;
                if (part->scale.y >= 0.2f) {
                    part->scale.y = 0.2f;
                    effect->phase++;
                    effect->collision_mask = 0;
                }
            }
            return;
        case 1:
            if (effect->timer & 2) {
                if (effect->timer & 1)
                    effect->position.x += 10.0f;
                else
                    effect->position.x -= 10.0f;
            }
            effect->timer--;
            if (effect->timer != 0)
                return;
            effect->phase++;
            effect->position.x = effect->initial_x;
            effect->position.z = effect->initial_z;
            effect->collision_mask = 15;
            effect->collision_state = 0;
            effect->scale.x = effect->scale.y = effect->scale.z = part->scale.y;
            audio_send_indexed_command_pair(80, &effect->position);
            return;
        case 2:
            if (effect->kind == 0) {
                effect->position.y += 38.0f;
                if (effect->position.y >= 225.0f) {
                    effect->position.y = 225.0f;
                    effect->phase++;
                    effect->collision_mask = 0;
                }
            } else {
                part->scale.y += 0.08f;
                if (!(part->scale.y < 1.0f)) {
                    part->scale.y = 1.0f;
                    effect->phase++;
                    effect->collision_mask = 0;
                }
                effect->scale.x = effect->scale.y = effect->scale.z = part->scale.y;
            }
            return;
        case 3:
            if (effect->kind == 0) {
                effect->position.y -= 11.0f;
                if (effect->position.y > -230.0f)
                    return;
            } else {
                part->scale.y -= 0.025f;
                if (part->scale.y > 0.0f)
                    return;
            }
            object_destroy_and_unlink(effect);
        }
        break;
    }
}

void rising_stage_hazard_column_spawn(Vec3 *position, int kind, int slot)
{
    Debris *effect;
    int resource = model_bank_get_part_count(rising_hazard_column_models[kind], common_model_bank);
    if ((effect = object_create_with_initializer(1, 0, resource)) == 0)
        return;
    model_bank_bind_object_parts(effect, rising_hazard_column_models[kind], common_model_bank);
    effect->callback = rising_stage_hazard_column_tick;
    effect->player = -1;
    effect->flags = 15;
    effect->priority = 33;
    effect->kind = kind;
    effect->slot = slot;
    actor_select_stage_animation(effect, 4);
    effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
    collision_body_config_set(effect, 2, rising_hazard_column_body_kinds[kind], 1, 256, 0, 0, 0);
    effect->position = *position;
}
