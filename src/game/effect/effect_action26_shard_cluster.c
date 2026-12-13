/* @unit 0c125704-0c125cd0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Owner sparkle effect: one core model that pulses and spins at the owner and nine shards that respawn in turn with
   random rotations and shrink; it follows the owner while the owner's stage allows it. */
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha, red, green, blue;
    char pad24[0x78 - 0x24];
    Ang3 rotation;
    Vec3 scale;
    char pad90[0x9c - 0x90];
    Ang3 spin;
} Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase, step;
    char pad17[5];
    short timer, frame, delay, length;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
};
typedef struct {
    char pad0[0x15];
    signed char stage;
    char pad16;
    signed char hits;
    char pad18[0xc4 - 0x18];
    char *body;
    char pad_c8[0x1840 - 0xc8];
    char view[0x3715 - 0x1840];
    signed char action;
    char pad3716[0x3938 - 0x3716];
} Player;
extern Player player_table[];
extern int player_effect_model_banks[];
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_origin_thunk(char *, Vec3 *);
extern void vec3_int_add(Ang3 *, Ang3 *, Ang3 *);
extern void matrix_select_stack(int);
extern void matrix_load_scalar_bank(char *);
extern void matrix_transform_point_xyz(Vec3 *, Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern int rand(void);
void effect_action26_shard_cluster_tick(Obj *e);
#define SHARD(i) (*(Model **)((char *)&e->models[0] + (i)))

void effect_spawn_action26_shard_cluster(Obj *owner, int frame, int delay)
{
    Obj *e;
    Model *m;
    int i;
    if ((e = object_create_with_initializer(5, 1, 10)) != 0) {
        m = e->models[0];
        model_bank_bind_single_part(m, 0, 4, player_effect_model_banks[owner->id]);
        m->flags = 31;
        for (i = 1; i < e->model_count; i++) {
            m = e->models[i];
            model_bank_bind_single_part(m, 1, 4, player_effect_model_banks[owner->id]);
            m->active = 0;
            m->flags = 1055;
            m->scale.y = 0.0f;
            m->alpha = 1.0f;
        }
        e->flags = 1055;
        e->kind = 33;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
        e->id = owner->id;
        e->callback = effect_action26_shard_cluster_tick;
        e->position = owner->position;
        e->frame = frame;
        e->delay = e->length = delay;
        e->step = 0;
        e->alpha = 1.0f;
    }
}

void effect_action26_shard_cluster_tick(Obj *e)
{
    Vec3 world, offset;
    Model *m, *core;
    unsigned int i;
    int n, k;
    float t;
    if (player_table[e->id].stage != 0 && player_table[e->id].stage != 2)
        goto kill;
    if (player_table[e->id].stage != 2)
        if (player_table[e->id].action != 26) {
        kill:
            e->enabled = 0;
            object_destroy_and_unlink(e);
            return;
        }
ok : {
    switch (e->phase) {
    case 0:
        e->phase++;
        m = e->models[0];
        m->spin.x = 5461;
        m->spin.y = 1820;
        m->spin.z = 7281;
        e->timer = 0;
    case 1:
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->enabled = 0;
            e->scale.x = e->scale.y = e->scale.z = 0.0f;
            break;
        case 1:
            e->subphase++;
            e->enabled = 1;
            e->scale.x = e->scale.y = e->scale.z = 1.0f;
        case 2:
            matrix_extract_origin_thunk(player_table[e->id].body + 40, &e->position);
            e->timer++;
            core = e->models[0];
            if (e->timer & 2)
                core->scale.x -= 0.3f;
            else
                core->scale.x += 0.3f;
            core->scale.y = core->scale.z = core->scale.x;
            vec3_int_add(&core->rotation, &core->rotation, &core->spin);
            if (player_table[e->id].hits >= 3)
                e->subphase++;
            n = 9 - e->timer % 9;
            for (k = 1, i = 4; i < 40; k++, i += 4) {
                m = SHARD(i);
                if (--n < 1) {
                    n = 9;
                    m->active = 1;
                    m->rotation.x = (rand() % 128) << 9;
                    m->rotation.y = (rand() % 128) << 9;
                    m->rotation.z = (rand() % 128) << 9;
                }
                m->scale.y = n * 1.0f;
                m->scale.x = n * (1.0f / 9.0f);
                m->scale.z = m->scale.x;
            }
            break;
        case 3:
            e->timer++;
            matrix_extract_origin_thunk(player_table[e->id].body + 40, &e->position);
            offset.x = offset.y = 0.0f;
            offset.z = 100.0f;
            matrix_select_stack(1);
            matrix_load_scalar_bank(player_table[e->id].view);
            matrix_transform_point_xyz(&offset, &world);
            vector3_subtract(&world, &world, &e->position);
            t = (float)e->delay / (float)e->length;
            m = e->models[0];
            m->scale.y = m->scale.z = m->scale.x = t;
            t = 1.0f - t;
            vec3_scale_components(&world, t, t, t);
            vector3_add(&e->position, &e->position, &world);
            vec3_int_add(&m->rotation, &m->rotation, &m->spin);
            e->delay--;
            if (e->delay == 0) {
                e->subphase++;
                e->delay = 9;
            }
            n = 9 - e->timer % 9;
            for (k = 1, i = 4; i < 40; k++, i += 4) {
                m = SHARD(i);
                if (--n < 1) {
                    n = 9;
                    m->active = 1;
                    m->rotation.x = (rand() % 128) << 9;
                    m->rotation.y = (rand() % 128) << 9;
                    m->rotation.z = (rand() % 128) << 9;
                }
                m->scale.y = n * 1.0f;
                m->scale.x = n * (1.0f / 9.0f);
                m->scale.z = m->scale.x;
            }
            break;
        case 4:
            offset.x = offset.y = 0.0f;
            offset.z = 100.0f;
            matrix_select_stack(1);
            matrix_load_scalar_bank(player_table[e->id].view);
            matrix_transform_point_xyz(&offset, &e->position);
            for (k = 1, i = 4; i < 40; k++, i += 4) {
                m = SHARD(i);
                m->scale.y -= 1.0f;
                m->scale.x -= 1.0f / 9.0f;
                if (m->scale.y < 0.0f)
                    m->scale.y = 0.0f;
                if (m->scale.x < 0.0f)
                    m->scale.x = 0.0f;
                m->scale.z = m->scale.x;
            }
            e->delay--;
            if (e->delay == 0)
                e->phase++;
            if (0U) {
                e->delay = 9;
                e->scale.x = 0.0f;
            }
            break;
        }
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}
}
