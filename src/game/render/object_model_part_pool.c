/* @unit 0c03f9fc-0c03faf8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render_model.h"
typedef PooledModelPart Part;
typedef struct PartOwner {
    char pad00[192];
    int count;
    struct {
        Part *slots[80];
    } parts;
} PartOwner;

extern Part *model_part_pool_free_list[80];
extern int model_part_pool_free_count;
extern const Vec3 part_pool_template_vector;
extern const float part_pool_template_scale;
extern const short part_pool_template_frames;
extern const signed char part_pool_template_kind;
extern void *memset(void *, int, unsigned int);

void model_part_pool_pop(Part **slot)
{
    if (model_part_pool_free_count != 0)
        *slot = model_part_pool_free_list[--model_part_pool_free_count];
    else
        *slot = 0;
}

int model_part_owner_append(PartOwner *owner, int count)
{
    int i;
    int end;
    int first = owner->count;
    i = first;
    end = first;
    end += count;

    for (; i < end; ++i) {
        model_part_pool_pop(&owner->parts.slots[i]);
        if (owner->parts.slots[i] == 0)
            return 0;
        owner->parts.slots[i]->pool = 3;
        owner->count++;
    }
    return 1;
}

void model_part_pool_init_entry(Part *part)
{
    memset(part, 0, sizeof(*part));
    model_part_pool_free_list[model_part_pool_free_count++] = part;
    part->kind = part_pool_template_kind;
    part->frames = part_pool_template_frames;
    part->scale = part_pool_template_scale;
    part->pos = part_pool_template_vector;
}
