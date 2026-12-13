/* @unit 0c0d96d8-0c0d9914 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Rising smoke column: six puffs stacked below the source, swelling and widening until the 900-frame lifetime ends. */
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object Object;
struct Object {
    signed char active, id;
    char pad2[2];
    void (*update)(Object *);
    char pad8[12];
    signed char phase;
    char pad15[7];
    short timer, growth;
    char pad20[8];
    Vec3 position;
    Int3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[22];
    union {
        Model *parts[6];
        unsigned char addresses[24];
    } models;
};
extern int common_model_bank;
extern signed char stage_area;
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);
extern int rand(void);
void effect_tick_rising_smoke_column(Object *e);

void effect_spawn_rising_smoke_column(Object *source)
{
    Object *e;
    int i;
    Model *part;
    if ((e = object_create_with_initializer(5, 0, 6)) == 0)
        return;
    e->update = effect_tick_rising_smoke_column;
    e->id = -1;
    e->flags = 15;
    e->mode = 33;
    for (i = 0; i < 6; i++) {
        part = e->models.parts[i];
        model_bank_bind_single_part(part, 0, 34, common_model_bank);
        part->active = 1;
        part->flags = 49;
        part->position.x = (float)(rand() % 133);
        part->position.y = 0.0f;
        part->position.z = (float)(rand() % 200) - (float)i * 400.0f;
    }
    e->position = source->position;
    e->position.z = 800.0f;
    e->rotation.x = e->rotation.z = e->rotation.y = 0;
    e->scale.x = e->scale.z = e->scale.y = 1.0f;
}

void effect_tick_rising_smoke_column(Object *e)
{
    Object *puff = e;
    unsigned offset;
    Model *part;
    if (stage_area > 1) {
        object_destroy_and_unlink(puff);
        return;
    }
    switch (puff->phase) {
    case 0:
        puff->visible = 1;
        puff->growth = 2000;
        puff->timer = 900;
        puff->phase++;
    }
    for (offset = 0; offset < sizeof(puff->models.parts); offset += sizeof(puff->models.parts[0])) {
        part = *(Model **)&puff->models.addresses[offset];
        part->scale.x = (float)(rand() % 50) / 100.0f + 5.0f;
        part->scale.y = (float)puff->growth / 10000.0f + (float)(rand() % 20) / 100.0f;
    }
    puff->growth += 100;
    if (puff->growth > 10000)
        puff->growth = 10000;
    if (--puff->timer == 0)
        object_destroy_and_unlink(puff);
}
