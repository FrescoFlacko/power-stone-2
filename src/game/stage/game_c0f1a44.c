/* @unit 0c0f1a44-0c0f1a68 */
#include "ps2_object.h"
void stage_box_prop_activate_idle(ObjectHead *object)
{
    switch (object->phase) {
    case 0:
        object->phase++;
        object->visible = 1;
        break;
    case 1:
        break;
    }
}
