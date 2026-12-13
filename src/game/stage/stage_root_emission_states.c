/* @unit 0c0d3004-0c0d352c @fill 00 */
#include "ps2_math.h"
/* Stage object child placement and lifetime state machines. */
#define B(p, n) (*(signed char *)((char *)(p) + (n)))
#define H(p, n) (*(short *)((char *)(p) + (n)))
#define I(p, n) (*(int *)((char *)(p) + (n)))
#define F(p, n) (*(float *)((char *)(p) + (n)))
#define P(p, n) (*(char **)((char *)(p) + (n)))
extern signed char stage_control_subphase;
extern signed char stage_area;
#define MODE stage_area
typedef Vec3 Vec;
typedef struct {
    char pad00[2];
    signed char kind;
    char pad03[17];
    signed char phase, subphase;
    char pad16[5];
    signed char attach_id;
    short timer, cooldown, interval;
    char pad22[6];
    Vec position;
    int angles[3];
    char pad40[12];
    Vec velocity;
    Vec saved_position;
    char transform[64];
    union {
        int ticks;
        char *joint;
    } anchor;
    signed char visible;
    char pada9[3];
    short render_flags;
    char padae[2];
    float opacity;
    char padb4[12];
    int child_count;
    char *children[1];
} StageObject;
typedef struct {
    short value;
} Interval;
typedef struct {
    char pad[100];
    Vec matrix;
} JointModel;
typedef struct {
    Vec first, second;
} EffectPair;
typedef struct {
    float x, y, z;
    float extent, spacing;
} Emission;
typedef struct {
    int sound;
    int secondary;
} StageSounds;
extern StageSounds stage_root_emission_sounds[];
extern int stage_root_emission_subphases[];
extern Emission stage_root_puff_emissions[][2];
extern EffectPair stage_root_vector_effect_pairs[];
extern char *stage_anchor_objects[];
extern int rand(void);
extern void object_destroy_and_unlink(char *);
extern void actor_build_axis_flags(void *, void *);
extern void matrix_extract_translation_vec3(void *, void *);
extern void vector3_add(void *, void *, void *);
extern void effect_puff_sequence_spawn_raised(void *);
extern void effect_pair_vectors_spawn(int, void *, void *, void *, int);
extern char *item_spawn_by_type(int, int, int, void *, int);
extern void audio_send_indexed_command_pair(int, void *);
extern float math_sin_angle16(int);
extern void actor_reset_part_flags(char *);
extern void stage_root_spawn_vector_effects(StageObject *, int);
extern void effect_puff_column_spawn_series(char *, int);
extern void effect_puff_state_reset_variant(char *, int);
extern void effect_puff_column_check_triggers(char *);
void stage_root_spawn_puff_series(StageObject *, int);

/* manual: place child models in the three independently randomized table ranges. */
void stage_particle_scatter_in_range(char *obj, int kind, int flags);

/* manual: move and recycle child particles across three stage-dependent motion phases. */
void stage_particle_field_tick(char *obj);

/* manual: choose one of two emission records and emit a vertically spaced sequence. */
void stage_root_spawn_puff_series(StageObject *obj, int count)
{
    int i, index = rand() % 2;
    Emission *record = &stage_root_puff_emissions[obj->kind][index];
    Vec position;
    float low, span, start;
    matrix_extract_translation_vec3(obj->transform, &position);
    vector3_add(&position, &position, record);
    span = (low = record->extent) - record->spacing * (float)count;
    start = (record->z + low) - ((float)(rand() % 16) / 16.0f) * span;
    position.z += start;
    for (i = 0; i < count; i++) {
        effect_puff_sequence_spawn_raised(&position);
        position.z += record->spacing;
    }
}

void stage_root_spawn_vector_effects(StageObject *obj, int timer)
{
    Vec position;

    position = obj->position;
    if (obj->kind != 0)
        position.x -= 400.0f;
    else
        position.x += 400.0f;
    position.y += 400.0f;
    position.z -= 450.0f;
    effect_pair_vectors_spawn(1, &position, &stage_root_vector_effect_pairs[obj->kind].first,
                              &stage_root_vector_effect_pairs[obj->kind].second, timer);
}

void stage_root_emission_tick(StageObject *obj)
{
    int i;
    if (MODE) {
        object_destroy_and_unlink((char *)obj);
        return;
    }
    switch (obj->phase) {
    case 0:
        obj->phase++;
        obj->visible = 1;
        obj->saved_position = obj->position;
        if (obj->attach_id >= 0)
            obj->anchor.joint =
                (char *)&((JointModel *)stage_anchor_objects[obj->attach_id])->matrix;
        actor_build_axis_flags(&obj->render_flags, obj->angles);
        for (i = 0; i < obj->child_count; i++) {
            actor_build_axis_flags(obj->children[i] + 6, obj->children[i] + 120);
        }
    case 1:
        switch (obj->subphase) {
        case 0:
            if (stage_control_subphase == stage_root_emission_subphases[obj->kind]) {
                obj->subphase++;
                obj->timer = 360;
                obj->cooldown = ((Interval *)&obj->interval)->value = 60;
                matrix_extract_translation_vec3(obj->transform, &obj->position);
                obj->anchor.ticks = 0;
                audio_send_indexed_command_pair(stage_root_emission_sounds[obj->kind].sound,
                                                &obj->position);
                stage_root_spawn_puff_series(obj, 8);
                stage_root_spawn_vector_effects(obj, obj->timer);
            }
            break;
        case 1:
            if (obj->timer & 103) {
                obj->position.z += 10.0f * math_sin_angle16((obj->timer & 31) << 14);
            }
            if (--obj->cooldown <= 0) {
                obj->interval -= 5;
                if (obj->interval < 30)
                    obj->interval = 30;
                obj->cooldown = obj->interval;
                stage_root_spawn_puff_series(obj, rand() % 3 + 3);
            }
            if (--obj->timer <= 0) {
                obj->phase = 2;
                actor_reset_part_flags((char *)obj);
                obj->render_flags |= 1024;
                obj->opacity = 1;
                obj->anchor.ticks = 0;
                obj->timer = 600;
                obj->velocity.y = 0;
                obj->velocity.z = -1;
                audio_send_indexed_command_pair(68, &obj->position);
            }
            break;
        }
        break;
    case 2:
        if (obj->timer & 103) {
            obj->position.z += 10.0f * math_sin_angle16((obj->timer & 31) << 14);
            obj->angles[2] = (int)math_sin_angle16((obj->timer & 3) * 16 - 24);
        }
        if (--obj->cooldown <= 0) {
            obj->interval -= 5;
            if (obj->interval < 30)
                obj->interval = 30;
            obj->cooldown = obj->interval;
            stage_root_spawn_puff_series(obj, rand() % 3 + 6);
        }
        if (!(-10.0f > obj->velocity.y))
            obj->velocity.y -= 0.025f;
        if (!(-10.0f > obj->velocity.z))
            obj->velocity.z -= 0.1f;
        vector3_add(&obj->position, &obj->position, &obj->velocity);
        if (obj->position.y < -1500.0f) {
            obj->opacity = (obj->position.y + 2300.0f) / 800.0f;
            if (obj->opacity < 0)
                obj->opacity = 0;
        }
        if (--obj->timer <= 0)
            obj->phase = 3;
        break;
    case 3:
        object_destroy_and_unlink((char *)obj);
        break;
    }
}
