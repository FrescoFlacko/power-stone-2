/* @unit 0c143814-0c143a30 @fill 00 */
#include "ps2_math.h"
typedef struct {
    int model;
    float scale;
    float height;
} RingPart;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad88[80];
    signed char visible, s169;
    char pad170[2];
    short fade;
};
extern int player_model_banks[][2];
extern RingPart *const effect_spark_ring_part_sets[];
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void effect_puff_sequence_spawn_raised(Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);
void effect_spark_ring_update(Obj *);

void effect_spark_ring_spawn(Obj *owner, Vec3 *pos, int set)
{
    RingPart *part = effect_spark_ring_part_sets[set];
    Obj *e;
    int i, angle;
    short step;
    rand();
    angle = -(int)((float)(rand() % 30) * 65536.0f / (step = 0x1555, 360.0f));
    for (i = 0; i < 6; i++) {
        if ((e = object_create_with_initializer(
                 5, 0,
                 model_bank_get_part_count(part[i].model, player_model_banks[owner->id][1]))) !=
            0) {
            model_bank_bind_object_parts(e, part[i].model, player_model_banks[owner->id][1]);
            e->callback = effect_spark_ring_update;
            e->id = -1;
            e->fade = 31;
            e->s169 = 33;
            e->scale.x = e->scale.y = e->scale.z = part[i].scale;
            e->position = *pos;
            e->position.y += part[i].height;
            e->velocity.x = math_cos_angle16(angle) * 3.0f;
            e->velocity.z = math_sin_angle16(angle) * 3.0f;
            e->velocity.y = 16.0f;
            effect_puff_sequence_spawn_raised(&e->position);
            e->rotation.y = angle;
        }
        angle += step;
    }
    if (0U) {
        e->rotation.y = step;
        e->rotation.x = step;
    }
}

void effect_spark_ring_update(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->visible = 1;
        e->timer = 20;
    case 1:
        e->velocity.y += -1.0f;
        vector3_add(&e->position, &e->position, &e->velocity);
        switch (e->subphase) {
        case 0:
            e->timer--;
            if (e->timer <= 0) {
                e->subphase++;
                e->timer = 40;
            }
            break;
        case 1:
            e->rotation.x += 728;
            e->rotation.y += 546;
            e->rotation.z += 910;
            e->timer--;
            if (e->timer <= 0)
                object_destroy_and_unlink(e);
            break;
        }
        break;
    }
}
