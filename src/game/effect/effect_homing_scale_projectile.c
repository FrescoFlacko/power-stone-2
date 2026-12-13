/* @unit 0c127954-0c127bfc @fill EE -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[38];
    short mask;
    char pad300[2];
    short collision;
    char pad304;
    signed char hit_a, hit_b;
    char pad307[14041];
    Vec3 target;
};


extern void player_voice_play_at(Obj *, int, Vec3 *), effect_spawn_impact_ring_burst(Obj *),
    object_destroy_and_unlink(Obj *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *), vector3_add(Vec3 *, Vec3 *, Vec3 *),
    vec3_scale_components(Vec3 *, float, float, float);
extern float vector3_normalize_and_get_length(Vec3 *);
void effect_tick_homing_scale_projectile(Obj *e)
{
    Obj *owner = e->owner;
    Vec3 v;
    switch (e->phase) {
    case 0:
        e->timer = 3;
        e->enabled = 1;
        e->models[0]->scale.y = 4.0f;
        e->phase++;
        player_voice_play_at(owner, 33, &e->position);
    case 1:
        switch (e->subphase) {
        case 0:
            e->models[0]->scale.y -= 1.0f;
            if (--e->timer == 0) {
                e->subphase++;
                e->models[0]->scale.y = 1.0f;
                e->timer = 200;
                e->frame = 30;
                e->mask = ~(1 << e->id);
                e->collision = -16;
            }
            break;
        case 1:
            if (e->timer & 4) {
                e->models[1]->scale.x -= .12f;
                e->models[0]->scale.x += .12f;
            } else {
                e->models[1]->scale.x += .12f;
                e->models[0]->scale.x -= .12f;
            }
            e->models[0]->rotation.z += 1456;
            e->models[1]->rotation.z += 728;
            e->models[0]->scale.y = e->models[0]->scale.z = e->models[0]->scale.x;
            e->models[1]->scale.y = e->models[1]->scale.z = e->models[1]->scale.x;
            if (--e->frame <= 0) {
                e->frame = 4;
                v = owner->target;
                v.y += 100.0f;
                vector3_subtract(&v, &v, &e->position);
                vector3_normalize_and_get_length(&e->velocity);
                vector3_normalize_and_get_length(&v);
                vector3_add(&e->velocity, &v, &v);
                vector3_normalize_and_get_length(&e->velocity);
                vec3_scale_components(&e->velocity, 8.0f, 8.0f, 8.0f);
            }
            vector3_add(&e->position, &e->position, &e->velocity);
            if (--e->timer == 0) {
                e->mask = 0;
                e->collision = 0;
                e->phase = 2;
            }
            if (e->hit_a || e->hit_b) {
                e->phase = 3;
                effect_spawn_impact_ring_burst(e);
            }
            break;
        }
        break;
    case 2:
        e->timer--;
        if (e->timer & 8)
            e->models[1]->scale.x += .04f;
        else
            e->models[1]->scale.x -= .04f;
        e->scale.x -= .1f;
        e->models[0]->scale.x = e->models[0]->scale.y = e->models[0]->scale.z = e->scale.z =
            e->scale.y = e->scale.x;
        if (!(e->scale.x > 0.0f))
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
