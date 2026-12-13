/* @unit 0c03f4d4-0c03f608 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render_model.h"
typedef PooledModelPart Part;
typedef PartPoolOwner Object;

extern Part part_pool_d_parts[640];
extern Part *part_pool_d_free_list[640];
extern int part_pool_d_free_count;
extern const Vec3 part_pool_template_vector;
extern const float part_pool_template_scale;
extern const short part_pool_template_frames;
extern const signed char part_pool_template_kind;
extern void *memset(void *, int, unsigned int);

void part_pool_d_init(void)
{
    Part *p;
    int i;
    for (i = 0; i < 640; i++) {
        p = &part_pool_d_parts[i];
        memset(p, 0, sizeof(Part));
        p->kind = part_pool_template_kind;
        p->frames = part_pool_template_frames;
        p->scale = part_pool_template_scale;
        p->pos = part_pool_template_vector;
        part_pool_d_free_list[i] = p;
    }
    part_pool_d_free_count = 640;
}

void part_pool_d_alloc(Part **out)
{
    if (part_pool_d_free_count)
        *out = part_pool_d_free_list[--part_pool_d_free_count];
    else
        *out = 0;
}

int object_attach_pool_d_parts(Object *o, int n)
{
    int first = o->nchild;
    int i = first;
    int end = first;
    end += n;
    for (; i < end; i++) {
        part_pool_d_alloc(&o->tbl.child[i]);
        if (!o->tbl.child[i])
            return 0;
        o->tbl.child[i]->pool = 0;
        o->nchild++;
    }
    return 1;
}
