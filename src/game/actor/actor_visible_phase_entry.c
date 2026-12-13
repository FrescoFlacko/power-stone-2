/* @unit 0c0f599c-0c0f59c6 @fill 00 */
#include "ps2_object.h"
typedef ObjectHead Actor;
void actor_enter_visible_phase(Actor *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->subphase = 0;
        p->visible = 1;
        break;
    case 1:
        break;
    }
}
