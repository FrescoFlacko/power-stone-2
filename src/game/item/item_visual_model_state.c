/* @unit 0c0ec3ac-0c0ec3fc @fill 00 */
#include "ps2_object.h"

extern const ObjectHead *stage_anchor_objects[];
extern void object_destroy_and_unlink(ObjectHead *);

/* b1b picks the stage anchor whose matrix the item's visual is attached to. */
void item_visual_model_state_update(ObjectHead *item)
{
    switch (item->phase) {
    case 0:
        item->phase++;
        item->visible = 1;
        item->flags = 1;
        if (item->b1b >= 0)
            item->attachment = (void *)stage_anchor_objects[item->b1b]->matrix;
        break;
    default:
        object_destroy_and_unlink(item);
        break;
    case 1:
        break;
    }
}
