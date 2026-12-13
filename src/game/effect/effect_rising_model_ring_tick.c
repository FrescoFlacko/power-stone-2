/* @unit 0c15df9c-0c15e078 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    signed char kind, player;
    char pad2[18];
    signed char state;
    char pad21[7];
    short timer;
    short step;
    char pad32[8];
    Vec3 position;
    char pad52[24];
    Vec3 velocity;
    char pad88[108];
    Model *model[8];
} Object;
extern int effect_model_bank;
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);

void effect_rising_model_ring_tick(Object *e)
{
    unsigned int off, limit;
    switch (e->state) {
    case 0:
        e->state++;
        e->timer = 5;
        e->step = 0;
    case 1:
        limit = 32u;
        if (!--e->timer) {
            e->timer = 4;
            e->step++;
            if (e->step > 3)
                e->state++;
            else {
                off = 0;
                for (;;) {
                    {
                        int bank = effect_model_bank;
                        model_bank_bind_part_origin(*(Model **)((char *)e->model + off), e->step,
                                                    33, bank);
                    }
                    off += 4;
                    if (off >= limit)
                        break;
                }
            }
        }
        off = 0;
        do {
            (*(Model **)((char *)e->model + off))->position.y += 5.0f;
            off += 4;
            if (off < limit)
                continue;
            break;
        } while (1);
        break;
    case 2:
        goto cleanup;
    case 3:
    cleanup:
        object_destroy_and_unlink(e);
        break;
    }
}
