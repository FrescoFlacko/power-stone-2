/* @unit 0c147fd0-0c1480bc @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Vec3i Vector;
typedef struct {
    float scale;
    int count, duration;
} Parameters;
typedef struct {
    char pad00[108];
    Vector first;
    char pad78[12];
    Vector second;
} VectorPart;
typedef struct {
    char pad00;
    signed char player, part;
    char pad03;
    void (*update)(void);
    char pad08[188];
    VectorPart *model;
    char padc8[852];
    Parameters params;
} VectorEffect;
extern int object_create_with_initializer(int, int, int);
extern void effect_part_staged_burst_tick(void);

void effect_delayed_beam_spawn_attack4(signed char player, signed char part, Vector *first,
                                       Vector *second, float scale)
{
    int actor;
    if ((actor = object_create_with_initializer(5, 0, 1)) != 0) {
        VectorEffect *p = (VectorEffect *)actor;
        Parameters *params = &p->params;
        params->scale = scale;
        params->count = 4;
        params->duration = 28;
        p->player = player;
        p->part = part;
        p->update = effect_part_staged_burst_tick;
        p->model->first = *first;
        p->model->second = *second;
    }
}

void effect_delayed_beam_spawn_attack8(signed char player, signed char part, Vector *first,
                                       Vector *second, float scale)
{
    int actor;
    if ((actor = object_create_with_initializer(5, 0, 1)) != 0) {
        VectorEffect *p = (VectorEffect *)actor;
        Parameters *params = &p->params;
        params->scale = scale;
        params->count = 8;
        params->duration = 28;
        p->player = player;
        p->part = part;
        p->update = effect_part_staged_burst_tick;
        p->model->first = *first;
        p->model->second = *second;
    }
}
