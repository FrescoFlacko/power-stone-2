/* @unit 0c137414-0c1377a8 @fill 00 */
#include "ps2_effect_tables.h"
#include "ps2_math.h"
typedef Ang3 Angles;
typedef struct {
    signed char active;
    char pad01[5];
    short flags;
    char pad08[12];
    EffectTint tint;
    char pad24[0x6c - 0x24];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
} Model;
typedef struct Object {
    char active;
    signed char id, variant;
    char pad03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state, phase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    char pad58[0xa8 - 0x58];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *models[16];
    char pad104[0x168 - 0x104];
    float height;
    char pad16c[0x3715 - 0x16c];
    signed char action;
} Object;

typedef struct {
    Object object;
    char rest[0x3938 - sizeof(Object)];
} Player;
typedef struct {
    Vec3 scale, modelScale;
    char pad18[12];
    Vec3 position;
} Configuration;
extern Player player_table[];
extern Configuration effect_action26_frame_cycle_config;
extern EffectTint effect_action26_pulse_white_tint;
extern int player_effect_model_banks[], effect_action26_frame_cycle_periods[],
    effect_action26_frame_cycle_limit[];
#define PLAYER(id) (&player_table[id].object)
#define ACTION(p) ((p)->action)
#define RESOURCES player_effect_model_banks
extern void object_destroy_and_unlink(Object *);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int rand(void);

/* manual: cycle model resources during action 26 while preserving each model's transform and tint. */
void effect_action26_frame_cycle_tick(Object *e)
{
    e->position = PLAYER(e->id)->position;
    e->position.y += 60.0f;
    e->rotation.x += e->models[3]->rotation.x;
    e->rotation.y += e->models[3]->rotation.y;
    e->rotation.z += e->models[3]->rotation.z;
    if (ACTION(PLAYER(e->id)) != 26) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->state) {
    case 0: {
        ++e->state;
        model_bank_bind_single_part(e->models[0], 4, 8, RESOURCES[e->id]);
        model_bank_bind_single_part(e->models[1], 3, 8, RESOURCES[e->id]);
        model_bank_bind_single_part(e->models[2], 4, 8, RESOURCES[e->id]);
        e->enabled = 1;
        e->flags = 31;
        e->scale = effect_action26_frame_cycle_config.scale;
        e->rotation.y +=
            (int)((float)(rand() % 128) * 360.0f / 128.0f * 65536.0f / 360.0f + 0.5f) & 0xffff;
        e->models[1]->active = 0;
        e->models[1]->flags = 0x21f;
        e->models[1]->position = effect_action26_frame_cycle_config.position;
        e->models[1]->scale = effect_action26_frame_cycle_config.modelScale;
        e->models[1]->tint = effect_action26_pulse_white_tint;
        e->models[2]->rotation.x = 0x8000;
    }
    case 1:
        if (e->frame > 3 && e->timer % effect_action26_frame_cycle_periods[0] == 0) {
            e->models[0]->active = 0;
            e->models[2]->active = 0;
        } else if (e->timer % effect_action26_frame_cycle_periods[0] == 0) {
            EffectTint tint;
            Angles rotation;
            Vec3 scale, position;
            position = e->models[0]->position;
            scale = e->models[0]->scale;
            rotation = e->models[0]->rotation;
            tint = e->models[0]->tint;
            model_bank_bind_single_part(e->models[0], e->frame + 4, 8, RESOURCES[e->id]);
            e->models[0]->position = position;
            e->models[0]->scale = scale;
            e->models[0]->rotation = rotation;
            e->models[0]->tint = tint;
            position = e->models[2]->position;
            scale = e->models[2]->scale;
            rotation = e->models[2]->rotation;
            tint = e->models[2]->tint;
            model_bank_bind_single_part(e->models[2], e->frame + 4, 8, RESOURCES[e->id]);
            e->models[2]->position = position;
            e->models[2]->scale = scale;
            e->models[2]->rotation = rotation;
            e->models[2]->tint = tint;
            ++e->frame;
        }
        if (++e->timer > effect_action26_frame_cycle_limit[0])
            ++e->state;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
