/* @unit 0c1453c4-0c1458e8 @fill 00 */
#include "ps2_math.h"
#include "ps2_effect.h"
#include "ps2_render.h"
extern int effect_homing_shot_slots[];
typedef Ang3 Angles;

typedef ColorArgb Color4;


typedef struct Object {
    char field00;
    signed char id, variant;
    char field03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state, sub, step;
    char pad17[4];
    signed char field1b;
    short timer, count, frame, delay;
    char pad24[2];
    char field26;
    char pad27;
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    char pad58[0x64 - 0x58];
    char matrix[0x40];
    char padA4[4];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Color4 color;
    int nmodels;
    EffectModel *models[16];
    char pad104[0x12a - 0x104];
    short hitmask;
    char pad12c[2];
    short hitgroup;
    char pad130;
    char hit;
    char hit2;
} Object;

typedef struct {
    short flags;
    signed char bank, anim;
    int angle;
} ModelInit;
extern Vec3 effect_homing_shot_offsets[];
extern ModelInit effect_homing_shot_models[];


/* These globals have no symbols yet; addresses are the original literal-pool values. */
typedef ModelBankRef Resource;
extern Resource player_model_banks_b[];
#define RESOURCE_TABLE player_model_banks_b
extern char player_table[];
#define PLAYER_OBJECT(id) ((Object *)(player_table + (id)*0x3938))

#define SHOT_OFFSETS (effect_homing_shot_offsets)
#define SHOT_SLOTS (effect_homing_shot_slots)
#define SHOT_MODELS (effect_homing_shot_models)

extern void object_destroy_and_unlink(Object *);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(EffectModel *, int, int, int);
extern int model_bank_bind_part_origin(EffectModel *, int, int, int);
extern void vec3_scale_components(Vec3 *, float, float, float);

extern void matrix_extract_origin_thunk(void *, Vec3 *);
extern void vec3_transform_point_with_matrix(Vec3 *, void *);
extern void vec3_transform_vector_with_matrix(Vec3 *, void *);

extern void player_voice_play_at(void *, int, Vec3 *);
extern void collision_body_config_set(Object *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(Object *, int);

extern float math_sin_angle16(int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern float vector3_normalize_and_get_length(Vec3 *);

void effect_spawn_homing_shot(Object *parent, int player, int slot);
void effect_homing_shot_tick(Object *e);

/* manual: aura over the owner while action 26 holds: rise, sparkle every 30 frames, fade models in and out. */

/* manual: attack step machine: spin the ring models, fire shots at frame 5, bob back down to the base position. */

/* manual: glide from the base to the home position in 10 frames, then shrink to 0.68 and hand over. */

/* manual: per-frame driver: start once the player is alive, then run the current mode's step machine. */

/* manual: spawn a homing shot at the parent's model slot, aimed along its facing (slot 0) or straight up. */
void effect_spawn_homing_shot(Object *parent, int player, int slot)
{
    register Object *o;
    register EffectModel *m;
    ModelInit *table;
    register ModelInit *init;
    Vec3 v;
    register int i;
    if ((o = object_create_with_initializer(1, 0, 4)) == 0)
        return;
    table = SHOT_MODELS;
    for (i = 0; i < o->nmodels; i++) {
        m = o->models[i];
        init = &table[i];
        model_bank_bind_single_part(m, init->anim, init->bank, RESOURCE_TABLE[parent->id].bank);
        m->flags = init->flags;
        m->rotation.y = init->angle;
    }
    o->models[3]->link = o->models[2]->matrix;
    o->id = parent->id;
    o->variant = 12;
    o->flags = 15;
    o->kind = 33;
    o->owner = PLAYER_OBJECT(player);
    o->update = effect_homing_shot_tick;
    v = SHOT_OFFSETS[slot];
    vec3_transform_vector_with_matrix(&v, parent->models[SHOT_SLOTS[slot]]->matrix);
    o->position = v;
    {
        register float speed;
        if (speed = 5.0f, slot == 0) {
            v.y = 0.0f;
            v.x = 0.0f;
            v.z = 1.0f;
            vec3_transform_point_with_matrix(&v, parent->models[0]->matrix);
            vec3_scale_components(&v, speed, speed, speed);
        } else {
            v.z = 0.0f;
            v.x = 0.0f;
            v.y = speed;
        }
    }
    o->velocity = v;
    o->scale.z = 1.0f;
    o->scale.y = 1.0f;
    o->scale.x = 1.0f;
    actor_select_player_animation(o, 3);
    o->scale.z = 1.0f;
    o->scale.y = 1.0f;
    o->scale.x = 1.0f;
    collision_body_config_set(o, 1, 27, 0, 256, ~(1 << ((signed char *)o)[1]), 0,
                              (1 << o->id) | -16);
}

/* manual: homing shot: pulse the models, steer toward the target player every 4 frames, burst on hit or timeout. */
void effect_homing_shot_tick(Object *e)
{
    EffectModel *m;
    Vec3 v;
    switch (e->state) {
    case 0:
        e->enabled = 1;
        player_voice_play_at(e, 39, &e->position);
        ++e->state;
        /* fall through */
    case 1:
        switch (e->sub) {
        case 0:
            e->models[0]->scale.y = 1.0f;
            e->timer = 100;
            e->count = 30;
            e->frame = 2;
            e->delay = 3;
            e->hitmask = ~(1 << e->id);
            e->hitgroup = (1 << e->id) | -16;
            ++e->sub;
            /* fall through */
        case 1:
            m = e->models[0];
            m->scale.x = math_sin_angle16(e->timer << 11) * 0.4f + 0.8f;
            m->scale.y = m->scale.z = m->scale.x;
            m = e->models[1];
            m->scale.x = math_sin_angle16(e->timer << 11) * 0.4f + 0.8f;
            m->scale.y = m->scale.z = m->scale.x;
            m = e->models[2];
            m->rotation.y -= 1638;
            m->scale.x = math_sin_angle16(e->timer << 12) * 0.2f + 1.0f;
            m->scale.y = m->scale.z = m->scale.x;
            if (--e->delay < 0) {
                e->delay = 3;
                e->frame++;
                if (e->frame >= 4)
                    e->frame = 2;
                model_bank_bind_part_origin(e->models[2], e->frame, 7, RESOURCE_TABLE[e->id].bank);
                model_bank_bind_part_origin(e->models[3], e->frame, 7, RESOURCE_TABLE[e->id].bank);
            }
            if (--e->count <= 0) {
                e->count = 4;
                matrix_extract_origin_thunk(PLAYER_OBJECT(e->owner->id)->models[0]->matrix, &v);
                vector3_subtract(&v, &v, &e->position);
                vector3_normalize_and_get_length(&e->velocity);
                vector3_normalize_and_get_length(&v);
                vector3_add(&e->velocity, &v, &v);
                vector3_normalize_and_get_length(&e->velocity);
                vec3_scale_components(&e->velocity, 5.0f, 5.0f, 5.0f);
            }
            vector3_add(&e->position, &e->position, &e->velocity);
            if (--e->timer == 0) {
                e->hitmask = 0;
                e->hitgroup = 0;
                e->state = 2;
                e->sub = 0;
            }
            if (e->hit != 0 || ((signed char *)e)[0x132] != 0) {
                e->hitmask = 0;
                e->hitgroup = 0;
                e->state = 3;
            }
        }
        break;
    case 2:
        switch (e->sub) {
        case 0:
            e->flags = 31;
            ++e->sub;
            /* fall through */
        case 1:
            m = e->models[1];
            m->scale.x -= 0.05f;
            if (m->scale.x < 0.0f)
                m->scale.x = 0.0f;
            m->scale.y = m->scale.z = m->scale.x;
            m = e->models[0];
            m->scale.x -= 0.05f;
            if (m->scale.x < 0.0f)
                m->scale.x = 0.0f;
            m->scale.y = m->scale.z = m->scale.x;
            e->scale.x -= 0.05f;
            e->scale.y = e->scale.z = e->scale.x;
            if (!(e->scale.x > 0.0f))
                object_destroy_and_unlink(e);
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

/* manual: glow on the player: set up once, then face the aim point and grow/fade in over 16 frames. */

/* manual: clip segment a-b against a plane: 0 when a is in front, else the crossing point and the plane's id. */
