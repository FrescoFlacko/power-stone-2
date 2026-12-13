/* @unit 0c1512a0-0c151310 @fill 00 */
#include "ps2_math.h"
typedef Ang3 Point;
typedef struct {
    signed char state, player, kind, pad;
    int callback;
    char reserved[32];
    Point position;
    char gap[117];
    signed char priority;
    char gap2[2];
    short flags;
    char gap3[22];
    int model;
} Effect;
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(int, int, int, int);
extern int effect_model_bank;
extern int effect_debris_burst_tick(int);
int effect_spawn_at_position(signed char kind, Point *position)
{
    Effect *p;
    if ((p = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_part_origin(p->model, 0, 26, effect_model_bank);
        p->player = -1;
        p->callback = (int)effect_debris_burst_tick;
        p->flags = 31;
        p->priority = 33;
        p->position = *position;
        p->kind = kind;
    }
}
