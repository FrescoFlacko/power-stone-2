/* @unit 0c0d4558-0c0d45cc @fill 00 */
#include "ps2_object.h"
#include "ps2_effect.h"
extern void actor_build_axis_flags(int, int);
void effect_initialize_part_axes(ObjectHead *p)
{
    int i;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 1;
        actor_build_axis_flags((int)&p->flags, (int)&p->rotation);
        for (i = 0; i < p->model_count; i++) {
            EffectPart *part = p->models[i];
            actor_build_axis_flags((int)&part->flags, (int)&part->angle_x);
        }
        break;
    case 1:
    default:
        break;
    }
}
