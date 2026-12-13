/* @unit 0c0d0488-0c0d052c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_stage.h"
typedef struct {
    signed char busy;
    char rest[11];
} Slot;
typedef struct {
    char prefix[1580];
    Slot slots[16];
} SlotState;
typedef Vec3i Vector;
typedef struct {
    char pad[6];
    short flags;
} Part;
typedef struct {
    char pad[172];
    short flags;
    char rest[18];
    int count;
    Part *parts[16];
} Actor;
extern StageControl stage_control;
#define stage_control (*(SlotState *)&stage_control) /* this unit's view */
extern ScreenRenderState screen_render_state;
int stage_find_free_slot(void)
{
    SlotState *state = &stage_control;
    int i;
    for (i = 0; i < 16; i++) {
        if (!state->slots[i].busy)
            return i;
    }
    return -1;
}
void stage_store_world_position(Vector *position)
{
    ScreenRenderState *state = &screen_render_state;
    state->color[0] = position->x;
    state->color[1] = position->y;
    state->color[2] = position->z;
}
void actor_build_axis_flags(short *flags, Vector *angles)
{
    *flags = 1;
    if (angles->x)
        *flags |= 2;
    if (angles->y)
        *flags |= 4;
    if (angles->z)
        *flags |= 8;
}
void actor_reset_part_flags(Actor *actor)
{
    int i;
    actor->flags = 15;
    for (i = 0; i < actor->count; i++) {
        actor->parts[i]->flags = 15;
    }
}
