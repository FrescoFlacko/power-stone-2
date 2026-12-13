/* @unit 0c140464-0c140b18 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_effect.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
typedef Ang3 Angles;


typedef struct Object {
    char field00;
    signed char id, variant;
    char field03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state;
    char pad15[7];
    short timer, radius, spin;
    char pad22[6];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    float accel;
    char pad5c[0xa8 - 0x5c];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float fade;
    Vec3 tint;
    char padc0[4];
    EffectModel *models[16];
    char pad104[0x131 - 0x104];
    char hit;
    char pad132[0x404 - 0x132];
    int collision;
} Object;

extern int player_effect_model_banks[];
extern GamePlayer player_table[];
#define RESOURCE_TABLE player_effect_model_banks
#define PLAYER_OBJECT(id) ((Object *)(player_table + (id)*0x3938))
#define OWNER_ACTION(o) (*(signed char *)((char *)(o) + 0x3715))
extern Vec3 effect_ring_model_offsets[];
#define RING_OFFSETS effect_ring_model_offsets
extern GameState game_state;
#define TRIGGER_ARMED game_state.armed[0]
#define TRIGGER_KIND game_state.armed[1]

extern void object_destroy_and_unlink(Object *);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern int model_bank_bind_single_part(EffectModel *, int, int, int);
extern void matrix_extract_origin_thunk(void *, Vec3 *);
extern void player_voice_play(Object *, int);
extern void collision_body_config_set(Object *, int, int, int, int, int, int, int);
extern int actor_find_tagged_opponent_b(Object *);
extern void actor_select_player_animation(Object *, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);


/* manual: one-model pop: grow for 10 frames, then grow while the colour fades for 10 more. */
extern void update_owner_expanding_flash_burst(Object *e);


/* manual: ring effect: grow the core, place the 14 ring models from the offset table, then grow and fade. */
void effect_update_expanding_ring(Object *e)
{
    const float delta = 0.05f;
    signed char enable = 1;
    const float zero = 0.0f;
    switch (e->state) {
    case 0: {
        EffectModel *m;
        {
            EffectModel *m = e->models[0];
            m->active = enable;
            m->flags = 31;
            m->scale.x = m->scale.y = m->scale.z = zero;
        }
        {
            signed char disable = 0;
            m = e->models[1];
            m->active = disable;
            m = e->models[2];
            m->active = disable;
            m = e->models[3];
            m->active = disable;
            m = e->models[4];
            m->active = disable;
            m = e->models[5];
            m->active = disable;
            m = e->models[6];
            m->active = disable;
            m = e->models[7];
            m->active = disable;
            m = e->models[8];
            m->active = disable;
            m = e->models[9];
            m->active = disable;
            m = e->models[10];
            m->active = disable;
            m = e->models[11];
            m->active = disable;
            m = e->models[12];
            m->active = disable;
            m = e->models[13];
            m->active = disable;
            m = e->models[14];
            m->active = disable;
            m = e->models[15];
            m->active = disable;
        }
    }
        e->timer = 20;
        ++e->state;
        /* fall through */
    case 1: {
        EffectModel *m = e->models[0];
        m->scale.x = m->scale.y = (m->scale.z += delta);
    }
        if (--e->timer != 0)
            break;
        {
            const short opaque_flags = 543;
            {
                EffectModel *m = e->models[0];
                m->flags = opaque_flags;
                m->color.x = m->color.y = m->color.z = 1.0f;
            }
            {
                EffectModel *m = e->models[1];
                m->active = enable;
                m->flags = opaque_flags;
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[2];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[2];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[3];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[3];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[4];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[4];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[5];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[5];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[6];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[6];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[7];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[7];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[8];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[8];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[9];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[9];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[10];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[10];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[11];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[11];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[12];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[12];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[13];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[13];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[14];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[14];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
            {
                EffectModel *m = e->models[15];
                m->active = enable;
                m->flags = opaque_flags;
                m->position = RING_OFFSETS[15];
                m->scale.x = m->scale.y = m->scale.z = zero;
                m->color.x = m->color.y = m->color.z = zero;
            }
        }
        e->timer = 20;
        ++e->state;
        break;
    case 2: {
        EffectModel *m = e->models[0];
        m->color.x = m->color.y = (m->color.z -= delta);
    }
        {
            EffectModel *m = e->models[1];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[2];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[3];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[4];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[5];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[6];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[7];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[8];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[9];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[10];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[11];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[12];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[13];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[14];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        {
            EffectModel *m = e->models[15];
            m->scale.x = m->scale.y = (m->scale.z += delta);
            m->color.x = m->color.y = (m->color.z += delta);
        }
        if (--e->timer == 0)
            ++e->state;
        break;
    case 3:
        if (TRIGGER_ARMED != 0 && TRIGGER_KIND == 6)
            ++e->state;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
