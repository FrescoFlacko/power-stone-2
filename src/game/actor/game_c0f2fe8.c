/* @unit 0c0f2fe8-0c0f2ff4 */
#include "ps2_object.h"

int actor_reset_state_and_substate(ObjectHead *o)
{
    o->subphase = 0;
    o->step = 0;
    return 22;
}
