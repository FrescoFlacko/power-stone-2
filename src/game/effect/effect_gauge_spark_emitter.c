/* @unit 0c1609f8-0c160c7c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct {
    char pad0[108];
    Vec3 dir;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char state;
    char pad21[9];
    short count;
    short link;
    char pad34[2];
    short h36;
    char pad38[2];
    Vec3 position;
    char pad52[0xc4 - 52];
    Part *parts[8];
    char pad228[1053 - 228];
    signed char action;
};
extern GamePlayer player_table[];
extern Vec3 effect_gauge_spark_zero_vector;
extern float effect_gauge_spark_radius_params[2];
extern int effect_gauge_spark_emitter_params[4];
extern Obj *object_create_with_initializer(int, int, int);
extern void vec3_transform_point_by_matrix(Vec3 *, Vec3 *, Vec3 *);
extern int rand(void);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void object_destroy_and_unlink(Obj *);
void effect_gauge_tier_burst_tick(Obj *);
void effect_gauge_spark_emitter_tick(Obj *);

void effect_spawn_gauge_spark(signed char id, Obj *owner, Vec3 *dir)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = id;
        o->callback = effect_gauge_tier_burst_tick;
        o->parts[0]->dir = *dir;
        o->owner = owner;
        o->link = owner->h36;
    }
}

void effect_gauge_spark_emitter_tick(Obj *o)
{
    Vec3 v;
    Ang3 a;
    int i;
    float r;
    Obj *owner;
    GamePlayer *p;
    Ang3 *ap;
    v = effect_gauge_spark_zero_vector;
    vec3_transform_point_by_matrix(&o->position, &v,
                                   &((Obj *)player_table[o->id].models[8])->position);
    switch (o->state) {
    case 0:
        owner = o->owner;
        if (owner->h36 != o->link || (owner->action != 5 && owner->action != 7)) {
            o->state++;
            break;
        }
        p = &player_table[o->id];
        if (p->held_kind == 41 && (p->gauge_a || p->gauge_b)) {
            int *bound = &effect_gauge_spark_emitter_params[2];
            i = 0;
            ap = &a;
            for (; i < *bound; i++) {
                ap->x = (float)(rand() % effect_gauge_spark_emitter_params[0]) * 360.0f /
                        (float)(*(long *)&effect_gauge_spark_emitter_params[0]);
                r = (float)(rand() % effect_gauge_spark_emitter_params[1]) *
                        effect_gauge_spark_radius_params[1] +
                    effect_gauge_spark_radius_params[0];
                v.x = math_cos_angle16((int)((float)ap->x * 65536.0f / 360.0f + 0.5f) & 0xffff) * r;
                v.y = math_sin_angle16((int)((float)ap->x * 65536.0f / 360.0f + 0.5f) & 0xffff) * r;
                v.z = 0.0f;
                if (o->count % effect_gauge_spark_emitter_params[3] == 0)
                    effect_spawn_gauge_spark(o->id, o, &v);
                o->count++;
            }
            if (0U) {
                i = (int)(math_sin_angle16(o->link) + 0.5f);
                effect_gauge_spark_emitter_params[3] = i;
            }
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

void effect_spawn_gauge_spark_emitter(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = owner->id;
        o->callback = effect_gauge_spark_emitter_tick;
        o->owner = owner;
        o->link = owner->h36;
    }
}
