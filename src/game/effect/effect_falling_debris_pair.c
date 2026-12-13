/* @unit 0c14a7c0-0c14a9d8 @fill EE -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;

extern Obj *object_create_with_initializer(int, int, int);
extern int rand(void), player_model_banks_b[][2];
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern float math_cos_angle16(int), math_sin_angle16(int);
extern int math_atan2_angle16(float, float);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
void effect_tick_falling_debris(Obj *);
void effect_spawn_falling_debris_pair(Obj *owner)
{
    Obj *e;
    int i, frame;
    for (i = 0; i < 2; i++) {
        if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
            frame = rand() % 2 + 2;
            model_bank_bind_single_part(e->models[0], frame, 9, player_model_banks_b[owner->id][0]);
            e->id = owner->id;
            e->variant = 13;
            e->flags = 15;
            e->kind = 33;
            e->head.callback = effect_tick_falling_debris;
            e->scale.x = e->scale.y = e->scale.z = 1.0f;
            e->position = owner->position;
            e->position.z += 50.0f;
        }
    }
}
void effect_tick_falling_debris(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->enabled = 1;
        e->rotation.y = (rand() % 64) * 1024;
        e->origin.x = ((float)(rand() % 32) / 32.0f + .5f) * 10.0f;
        e->velocity.y = 15.0f + 5.0f * ((float)(rand() % 32) / 32.0f);
        e->velocity.z = e->origin.x * math_cos_angle16(e->rotation.y);
        e->velocity.x = e->origin.x * math_sin_angle16(e->rotation.y);
        e->subphase = 0;
        e->phase++;
    case 1:
        e->velocity.y -= 2.0f;
        vector3_add_in_place(&e->position, &e->velocity);
        e->rotation.x = math_atan2_angle16(-e->velocity.y, e->origin.x);
        if (--e->position.y <= 750.0f)
            object_destroy_and_unlink(e);
        break;
    }
}
