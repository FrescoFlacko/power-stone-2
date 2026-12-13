/* @unit 0c148990-0c1489f8 @fill 00 -extra=a=400 */
#include "ps2_object.h"

extern ObjectHead *object_create_with_initializer(int, int, int);
extern void effect_attachment_update(ObjectHead *);
ObjectHead *player_action_spawn_attachment_effect(register ObjectHead *owner)
{
    ObjectHead *effect;
    if ((effect = object_create_with_initializer(9, 0, 0)) != 0) {
        effect->update = effect_attachment_update;
        effect->player = owner->player;
        effect->index = owner->player;
        effect->flags = 15;
        effect->mode = 0;
        effect->owner = owner;
        effect->scale.x = effect->scale.y = effect->scale.z = 0.4f;
        return effect;
    }
    return 0;
}
