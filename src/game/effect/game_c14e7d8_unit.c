/* @unit 0c14e7d8-0c14e8d0 @fill 00 */
#include "ps2_math.h"
typedef Ang3 Rotation;
typedef struct {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[16];
    Vec3 size;
    char pad36[96];
    Vec3 scale;
} Model;
typedef struct Object {
    signed char pad0, kind;
    char pad2[2];
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *parent;
    char pad20[20];
    Vec3 pos;
    Rotation angle;
    Vec3 scale;
    char pad76[92];
    signed char active, mode;
    char pad170[2];
    short flags;
    char pad174[22];
    Model *model;
} Object;
extern int player_effect_model_banks[];
extern char player_table_node8[];
Object *object_create_with_initializer(int, int, int);
void actor_visual_fade_in_shrink_tick(Object *);
void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
int model_bank_bind_single_part(Model *, int, int, int);
void effect_spawn_visual_fade_in_shrink(Object *owner, int fixed)
{
    signed char flag = fixed;
    Object *p;
    Model *m;
    if ((p = object_create_with_initializer(5, 0, 1)) != 0) {
        p->kind = owner->kind;
        p->update = actor_visual_fade_in_shrink_tick;
        p->active = 1;
        p->flags = 15;
        p->mode = 33;
        p->angle = owner->angle;
        if (flag)
            p->angle.x = 0x1c00;
        p->scale.z = 1.0f;
        p->scale.y = 1.0f;
        p->scale.x = 1.0f;
        p->parent = owner;
        matrix_extract_origin_thunk(&(*(Object **)(player_table_node8 + 14648 * owner->kind))->pos,
                                    &p->pos);
        model_bank_bind_single_part(p->model, 0, 8, player_effect_model_banks[owner->kind]);
        p->model->active = 1;
        p->model->flags = 543;
        m = p->model;
        m->size.z = 1.0f;
        m->size.y = 1.0f;
        m->size.x = 1.0f;
        m = p->model;
        m->scale.x = m->scale.y = m->scale.z = 0.1f;
    }
}
