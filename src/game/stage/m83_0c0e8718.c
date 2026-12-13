/* @unit 0c0e8718-0c0e8790 @fill 00 */
#include "ps2_object.h"
extern int stage_three_drifting_prop_models[];
int rand(void);
int model_bank_get_part_count(int, int);
ObjectHead *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(ObjectHead *, int, int);
void stage_three_drifting_prop_tick(ObjectHead *);
extern int common_model_bank;
int stage_three_drifting_prop_spawn(void)
{
    int resource = stage_three_drifting_prop_models[rand() & 3];
    ObjectHead *effect = object_create_with_initializer(
        5, 0, model_bank_get_part_count(resource, common_model_bank));
    if (effect) {
        model_bank_bind_object_parts(effect, resource, common_model_bank);
        effect->flags = 15;
        effect->mode = 33;
        effect->player = -1;
        effect->update = stage_three_drifting_prop_tick;
    }
}
