/* @unit 0c0d87d8-0c0d8858 @fill 00 -extra=a=400 */
#include "ps2_object.h"

extern signed char stage_area;
extern signed char stage_control_subphase;
int object_destroy_and_unlink(ObjectHead *, int, int, int);

int actor_phase_countdown_visible(ObjectHead *effect, int a, int b, int c)
{
    if (stage_area > 1)
        return object_destroy_and_unlink(effect, a, b, c);
    switch (effect->phase) {
    case 0:
        if (effect->kind == 0) {
            int mode = stage_control_subphase;
            if (mode != 12 && mode != 13) {
                effect->visible = 0;
                {
                    int span = 1500;
                    effect->timer = span;
                    if (span != 0)
                        goto bump;
                }
            } else {
                effect->timer = 1;
            }
        } else {
            effect->timer = 1;
        }
    bump:
        ++effect->phase;
    case 1:
        if ((effect->timer -= 1) == 0) {
            effect->visible = 1;
            ++effect->phase;
            return 20;
        }
    }
}
