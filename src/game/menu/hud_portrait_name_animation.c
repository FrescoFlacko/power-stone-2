/* @unit 0c154e00-0c155104 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_select.h"
typedef Rgba Color;
typedef ModelPartMotion Model;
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
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};

typedef PlayerValueColumn PlayerValue;
extern PlayerValue data_0c5325f8[];
extern void object_destroy_and_unlink(Obj *);
void hud_tick_portrait_name_animation(Obj *e)
{
    switch ((unsigned int)e->phase) {
    case 0:
        e->models[0]->rotation.y -= 0x4000;
        e->models[1]->rotation.y -= 0x4000;
        e->models[2]->scale.x = 0.0f;
        e->models[3]->scale.x = 0.0f;
        e->models[3]->scale.y = 0.0f;
        e->models[4]->active = 0;
        e->models[4]->scale.x = 5.0f;
        e->models[4]->scale.y = 5.0f;
        e->timer = (e->variant * 12) + 1;
        e->timer = (e->index * 12) + 1;
        ++e->phase;
        break;
    case 1:
        if ((--e->timer) == 0) {
            e->enabled = 1;
            e->timer = 15;
            ++e->phase;
        }
        break;
    case 2:
        e->models[0]->rotation.y += 0x444;
        e->models[1]->rotation.y += 0x444;
        if ((--e->timer) == 0) {
            e->timer = 45 - (e->variant * 12);
            e->timer = 45 - (e->index * 12);
            ++e->phase;
        }
        break;
    case 3:
        if ((--e->timer) == 0) {
            e->timer = 20;
            ++e->phase;
        }
        break;
    case 4:
        e->models[0]->scale.x -= 0.005f;
        e->models[0]->scale.y += 0.005f;
        e->models[1]->scale.x -= 0.005f;
        e->models[1]->scale.y += 0.005f;
        if (!(--e->timer)) {
            e->timer = 50;
            ++e->phase;
        }
        break;
    case 5:
        e->models[0]->scale.x += 0.006f;
        e->models[0]->scale.y -= 0.002f;
        e->models[1]->scale.x += 0.006f;
        e->models[1]->scale.y -= 0.002f;
        if ((--e->timer) == 0) {
            e->timer = 40;
            ++e->phase;
        }
        break;
    case 6:
        e->models[0]->scale.x -= 0.005f;
        e->models[1]->scale.x -= 0.005f;
        if ((--e->timer) == 0) {
            e->timer = (e->variant * 10) + 1;
            e->timer = (e->index * 10) + 1;
            ++e->phase;
        }
        break;
    case 7:
        if ((--e->timer) == 0) {
            e->timer = 10;
            ++e->phase;
        }
        break;
    case 8:
        e->models[2]->scale.x += 0.1f;
        if ((--e->timer) == 0) {
            e->timer = 40;
            ++e->phase;
        }
        break;
    case 9:
        if ((--e->timer) == 0) {
            e->timer = 10;
            ++e->phase;
        }
        break;
    case 10:
        e->models[3]->scale.x += 0.1f;
        e->models[3]->scale.y += 0.1f;
        if ((--e->timer) == 0) {
            e->models[0]->flags = 1;
            e->models[1]->flags = 1;
            e->models[2]->flags = 1;
            e->models[3]->flags = 1;
            ++e->phase;
        }
        break;
    case 11:
        if (data_0c5325f8[e->variant].value > 0.0f) {
            e->models[4]->active = 0;
            e->models[4]->scale.x = 5.0f;
            e->models[4]->scale.y = 5.0f;
        } else {
            e->models[4]->active = 1;
            if (e->models[4]->scale.x > 1.0f) {
                e->models[4]->scale.x -= 0.1f;
                e->models[4]->scale.y -= 0.1f;
            }
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
