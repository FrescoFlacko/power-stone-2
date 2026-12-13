/* @unit 0c0d8ae4-0c0d8da4 @fill 00 */
#include "ps2_math.h"
typedef struct Node {
    char pad0[128];
    int angle;
} Node;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[6];
    short timer, count;
    char pad32[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 accel;
    char pad100[68];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[22];
    Node *models[2];
};
extern int common_model_bank;
extern signed char stage_area;
extern int rand(void);
extern void object_destroy_and_unlink(Obj *);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void *object_create_with_initializer(int, int, int);
extern int math_asin_angle16(float);
extern int math_atan_angle16(float);
void effect_tick_arcing_flash_hazard(Obj *e);

void effect_spawn_arcing_flash_hazard(int count)
{
    Obj *o;
    o = object_create_with_initializer(5, 0, model_bank_get_part_count(32, common_model_bank));
    if (o) {
        o->id = -1;
        o->callback = effect_tick_arcing_flash_hazard;
        o->rotation.x = o->rotation.z = o->rotation.y = 0;
        o->scale.x = o->scale.z = o->scale.y = 1.0f;
        o->count = count;
        model_bank_bind_object_parts(o, 32, common_model_bank);
        o->fade = 31;
        o->s169 = 33;
    }
}

void effect_tick_arcing_flash_hazard(Obj *e)
{
    float x, y, z;
    int angle;
    if (stage_area > 1) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        y = 0.0f;
        e->position.x = y;
        e->position.y = y;
        e->position.z = y;
        e->position.x += -3000.0f + 50.0f * (float)e->count;
        e->position.z += -0.0f + 10.0f * ((float)(rand() % 200) - 100.0f);
        e->velocity.x = 15.0f;
        e->velocity.y = 25.0f;
        e->accel.y = -0.25f;
        e->models[1]->angle = 14563;
        e->timer = 200;
    case 1:
        if (--e->timer != 0) {
            e->position.x += e->velocity.x;
            e->position.y += e->velocity.y;
            e->velocity.y += e->accel.y;
            e->models[0]->angle = math_asin_angle16(e->velocity.y / e->velocity.x);
            angle = math_atan_angle16(e->velocity.y / e->velocity.x);
            if (e->velocity.x < 0.0f)
                angle += 0x8000;
            e->models[0]->angle = (unsigned short)angle;
        } else {
            *(signed char *)e->models[1] = 0;
            e->timer = 300;
            e->phase++;
        }
        break;
    case 2:
        e->scale.x = e->scale.z = e->scale.y = (float)(rand() % 10) / 50.0f + 1.0f;
        if (e->timer & 1) {
            x = e->position.x;
            y = e->position.y;
            z = e->position.z;
            model_bank_bind_object_parts(e, 34, common_model_bank);
        } else {
            x = e->position.x;
            y = e->position.y;
            z = e->position.z;
            model_bank_bind_object_parts(e, 35, common_model_bank);
        }
        e->position.x = x;
        e->position.y = y;
        e->position.z = z;
        if (--e->timer == 0) {
            e->timer = 20;
            e->phase++;
        }
        break;
    case 3:
        if (--e->timer == 0)
            object_destroy_and_unlink(e);
        break;
    }
}
