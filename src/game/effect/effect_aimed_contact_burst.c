/* @unit 0c140cc0-0c140ef0 @fill 00 -extra=a=400 */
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
    char pad260[45];
    signed char contact;
    char pad306[1028 - 306];
    struct CollisionNode *collision;
    char pad1032[20];
    struct {
        Vec3 target;
        float distance;
    } state;
};


extern float math_sin_angle16(int), math_cos_angle16(int);
extern void player_voice_play(Obj *, int), object_destroy_and_unlink(Obj *);
extern int actor_find_tagged_opponent_b(Obj *);
void effect_tick_aimed_contact_burst(Obj *e)
{
    Model *m;
    switch (e->phase) {
    case 0:
        e->models[0]->flags = 15;
        e->models[1]->flags = 15;
        e->velocity.x = math_sin_angle16(81920 - e->rotation.x) *
                        math_cos_angle16(81920 - e->rotation.y) * 20.0f;
        e->velocity.y = math_cos_angle16(81920 - e->rotation.x) * 20.0f;
        e->velocity.z = math_sin_angle16(81920 - e->rotation.x) *
                        math_sin_angle16(81920 - e->rotation.y) * 20.0f;
        player_voice_play(e->owner, 36);
        e->timer = 60;
        e->phase++;
    case 1:
        if (e->contact) {
            e->contact = 0;
            if (actor_find_tagged_opponent_b(e)) {
                e->position.x -= e->velocity.x;
                e->position.y += e->velocity.y;
                e->position.z -= e->velocity.z;
                e->flags = 1039;
                e->alpha = 1.0f;
                e->models[1]->flags = 31;
                m = e->models[1];
                m->scale.x = m->scale.y = m->scale.z = 1.0f;
                player_voice_play(e->owner, 37);
                e->timer = 10;
                e->phase++;
                return;
            }
        }
        if (e->collision || --e->timer == 0) {
            e->position.x -= e->velocity.x;
            e->position.y += e->velocity.y;
            e->position.z -= e->velocity.z;
            e->flags = 1039;
            e->alpha = 1.0f;
            e->models[1]->flags = 31;
            m = e->models[1];
            m->scale.x = m->scale.y = m->scale.z = 1.0f;
            e->timer = 10;
            e->phase++;
        } else {
            e->position.x += e->velocity.x;
            e->position.y -= e->velocity.y;
            e->position.z += e->velocity.z;
        }
        break;
    case 2:
        e->alpha -= .10000000149011612f;
        m = e->models[1];
        m->scale.x = m->scale.y = (m->scale.z += .10000000149011612f);
        if (--e->timer == 0)
            e->phase++;
        break;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
