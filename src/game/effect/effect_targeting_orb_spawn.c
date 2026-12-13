/* @unit 0c14c1b4-0c14c350 @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;


extern Obj *object_create_with_initializer(int, int, int);
extern void effect_orb_travel_tick(Obj *);
extern int player_model_banks_b[][2];
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void vec3_transform_vector_with_matrix(Vec3 *, void *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern float vector3_normalize_and_get_length(Vec3 *);
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);
void effect_spawn_targeting_orb(Obj *owner, void *matrix, Vec3 *from, Vec3 *to, int kind)
{
    Obj *e;
    unsigned offset;
    int angle;
    Vec3 v;
    if ((e = object_create_with_initializer(5, 0, 2)) == 0)
        return;
    {
        const float one = 1.0f;
        angle = 0;
        for (offset = 0; offset < 8; offset += 4, angle += 16384) {
            Model *m = *(Model **)((char *)e->models + offset);
            model_bank_bind_single_part(m, 0, 10, player_model_banks_b[owner->id][0]);
            m->flags = 31;
            m->scale.x = m->scale.z = one;
            m->scale.y = 0.0f;
            m->rotation.y = angle;
        }
    }
    e->head.callback = effect_orb_travel_tick;
    e->id = owner->id;
    e->variant = kind;
    e->frame = kind;
    e->delay = kind;
    e->enabled = 1;
    e->flags = 15;
    e->kind = 33;
    e->owner = owner;
    e->attachment = 0;
    v = *from;
    v.y -= 110.5999984741211f;
    vec3_transform_vector_with_matrix(&v, matrix);
    e->position = e->origin = v;
    {
        struct {
            Vec3 target;
            float distance;
        } * state;
        state = (void *)&e->state;
        state->target = *to;
        state->target.y += 110.5999984741211f;
        vector3_subtract(&v, &e->position, &state->target);
        state->distance = vector3_normalize_and_get_length(&v);
        e->rotation.y = math_atan2_angle16(v.x, v.z);
        {
            float z;
            e->rotation.x =
                math_atan2_angle16(-v.y, math_signed_sqrt(v.x * v.x + (z = v.z, z * z))) + 16384;
        }
    }
}
