/* @unit 0c14a9d8-0c14ada0 */
#include "ps2_math.h"
extern char effect_owner_model_trio_offset[];
extern char effect_contact_collision_configs[];
typedef Vec3 Vec;
typedef struct {
    signed char tag, player;
    char pad2[0x128 - 2];
    unsigned short include, exclude, unused[2];
} SingleContact;
typedef struct {
    signed char object, texture;
    char pad[2];
    Vec offset;
    float speed;
} EffectRow;
extern const EffectRow effect_owner_model_trio_rows[];
extern const Vec effect_owner_model_trio_target;
extern void collision_body_config_copy(SingleContact *, const void *);

typedef struct {
    char pad_0[6];
    short flags;
    char pad_8[16];
    Vec scale;
    char pad_24[92];
    int angle;
    Vec tint;
} Model;
typedef struct Effect Effect;
struct Effect {
    signed char active, player;
    char pad_2[2];
    void (*tick)(Effect *);
    char pad_8[8];
    Effect *owner;
    signed char state, phase;
    char pad_16[6];
    short timer, timer2;
    char pad_20[8];
    Vec position;
    int pitch;
    char pad_38[8];
    Vec scale;
    char pad_4c[88];
    int field_a4;
    signed char visible, render_mode;
    char pad_aa[2];
    short render_flags;
    char pad_ae[22];
    Model *models[8];
    char *matrix;
};
typedef struct {
    char pad[27];
    signed char alive;
} Owner;
extern int player_model_banks_b[][2];
extern Effect *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Effect *);
extern void model_bank_bind_single_part(Model *, int, int, int);
extern void vec3_transform_vector_with_matrix(Vec *, char *);
extern void actor_select_player_animation(Effect *, int);
extern void audio_play_alternating_bank_sound(int, Vec *);
extern void vec3_scale_components(Vec *, float, float, float);
extern void vector3_add(Vec *, Vec *, Vec *);
extern void vector3_subtract(Vec *, const Vec *, const Vec *);
void effect_owner_model_trio_tick(Effect *);

void effect_owner_model_trio_spawn(Effect *owner)
{
    Effect *e;
    Model *m;
    Vec v;
    if ((e = object_create_with_initializer(1, 0, 3)) != 0) {
        int i;
        int offset;
        for (i = 0; i < 3u; i++) {
            const EffectRow *row;
            m = *(Model **)((char *)e->models + (offset = i * sizeof(Model *)));
            row = &effect_owner_model_trio_rows[i];
            model_bank_bind_single_part(m, row->object, row->texture,
                                        player_model_banks_b[owner->player][0]);
            m->tint.x = m->tint.y = m->tint.z = 0.0f;
            m->scale.x = m->scale.y = m->scale.z = 0.7f;
            m->flags = 543;
        }
        e->tick = effect_owner_model_trio_tick;
        e->player = owner->player;
        e->render_flags = 31;
        e->render_mode = 33;
        e->owner = owner;
        e->field_a4 = 0;
        e->scale.x = e->scale.y = 2.5f;
        e->scale.z = 1.5f;
        actor_select_player_animation(e, 1);
        v = *(const Vec *)effect_owner_model_trio_offset;
        vec3_transform_vector_with_matrix(&v, owner->matrix + 40);
        e->position = v;
        e->pitch = -16384;
    }
}

void effect_contact_mask_init(SingleContact *e, int index)
{
    unsigned short *mask;
    register int mask_bit;
    collision_body_config_copy(
        e, (const void *)(((unsigned int)effect_contact_collision_configs) + 12 * index));
    e->include = 1 << e->player;
    mask = &e->exclude;
    mask_bit = ~(1 << e->player);
    mask_bit &= (short)*mask;
    *mask = mask_bit;
    e->unused[0] = 0;
    e->unused[1] = 0;
}

void effect_owner_model_trio_tick(Effect *e)
{
    int i, j;
    int offset;
    const EffectRow *row;
    Model *m;
    Vec v;
    switch (e->state) {
        float s;
    case 0:
        e->state++;
        e->phase = 0;
    case 1:
        if (!((Owner *)e->owner)->alive) {
            object_destroy_and_unlink(e);
            return;
        }
        switch (e->phase) {
        case 0:
            e->visible = 0;
            e->timer = 4;
            effect_contact_mask_init((SingleContact *)e, 0);
            audio_play_alternating_bank_sound(24, &e->position);
            e->phase++;
        case 1:
            if (--e->timer > 0)
                return;
            e->visible = 1;
            e->timer = 4;
            e->timer2 = 2;
            e->phase++;
            return;
        case 2:
            for (i = 0; i < 3u; i++) {
                m = *(Model **)((char *)e->models + (offset = i * sizeof(Model *)));
                row = &effect_owner_model_trio_rows[i];
                v = row->offset;
                vec3_scale_components(&v, 0.25f, 0.25f, 0.25f);
                vector3_add(&m->tint, &m->tint, &v);
            }
            e->models[0]->angle += 1456;
            e->models[1]->angle -= 1456;
            if (--e->timer2 <= 0) {
                effect_contact_mask_init((SingleContact *)e, 1);
                e->timer2 = 8;
            }
            if (--e->timer > 0)
                return;
            e->timer = 10;
            e->phase++;
            return;
        default:
            for (j = 0; j < 3u; j++) {
                m = *(Model **)((char *)e->models + (offset = j * sizeof(Model *)));
                row = &effect_owner_model_trio_rows[j];
                vector3_subtract(&v, &effect_owner_model_trio_target, &row->offset);
                s = row->speed;
                vec3_scale_components(&v, s, s, s);
                vector3_add(&m->tint, &m->tint, &v);
                s *= 0.7f;
                m->scale.x -= s;
                if (m->scale.x < 0.0f)
                    m->scale.x = 0.0f;
                m->scale.y = m->scale.z = m->scale.x;
            }
            e->models[0]->angle += 1456;
            e->models[1]->angle -= 1456;
            if (--e->timer2 <= 0) {
                effect_contact_mask_init((SingleContact *)e, 0);
                e->timer2 = 9999;
            }
            if (--e->timer > 0)
                return;
            object_destroy_and_unlink(e);
        }
    }
}
