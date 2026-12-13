/* @unit 0c03fc28-0c03fd58 @fill EE */
#include "ps2_math.h"
#include "ps2_render_model.h"
typedef PooledSubpart Part;
typedef SubpartPoolOwner ModelPartList;

extern Part subpart_pool_b_parts[8];
extern Part *subpart_pool_b_free_list[8];
extern int subpart_pool_b_free_count;
extern const Vec3 subpart_pool_template_vector;
extern const unsigned short subpart_pool_template_flags;
extern void *memset(void *buffer, int value, unsigned int size);

void model_subpart_pool_b_init(void)
{
    Part *p;
    int i;
    for (i = 0; i < 8; i++) {
        p = &subpart_pool_b_parts[i];
        memset(p, 0, sizeof(Part));
        p->defaults = subpart_pool_template_vector;
        p->flags = subpart_pool_template_flags;
        subpart_pool_b_free_list[i] = p;
    }
    subpart_pool_b_free_count = 8;
}

void model_subpart_pool_b_alloc(Part **out)
{
    if (subpart_pool_b_free_count)
        *out = subpart_pool_b_free_list[--subpart_pool_b_free_count];
    else
        *out = 0;
}

int model_attach_subpart_pool_b(ModelPartList *list, int amount)
{
    int first = list->count;
    int i = first;
    int end = first;
    end += amount;
    for (; i < end; i++) {
        model_subpart_pool_b_alloc(&list->parts.slots[i]);
        if (!list->parts.slots[i])
            return 0;
        list->count = list->count + 1;
    }
    return 1;
}

void model_subpart_pool_b_release(Part *part)
{
    memset(part, 0, sizeof(Part));
    subpart_pool_b_free_list[subpart_pool_b_free_count++] = part;
    part->defaults = subpart_pool_template_vector;
    part->flags = subpart_pool_template_flags;
}
